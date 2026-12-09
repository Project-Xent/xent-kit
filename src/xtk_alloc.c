#include <xtk/xtk_alloc.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef union XtkAllocHeader
{
	struct {
		size_t size;
	} value;

	long double align_ld;
	long long   align_ll;
	void       *align_ptr;
} XtkAllocHeader;

typedef struct XtkAllocState {
	XtkAllocStats stats;
	uint64_t      fail_at;
	size_t        current_bytes;
	size_t        baseline_bytes;
} XtkAllocState;

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
  #endif
  #include <windows.h>

static INIT_ONCE     alloc_once = INIT_ONCE_STATIC_INIT;
static DWORD         alloc_fls  = FLS_OUT_OF_INDEXES;
static XtkAllocState alloc_fallback;

static void WINAPI   alloc_fls_free(void *ptr) { free(ptr); }

static BOOL CALLBACK init_alloc_fls(PINIT_ONCE once, PVOID param, PVOID *ctx) {
	( void ) once;
	( void ) param;
	( void ) ctx;
	alloc_fls = FlsAlloc(alloc_fls_free);
	return TRUE;
}

static XtkAllocState *alloc_state(void) {
	InitOnceExecuteOnce(&alloc_once, init_alloc_fls, NULL, NULL);
	if (alloc_fls == FLS_OUT_OF_INDEXES) return &alloc_fallback;
	XtkAllocState *s = ( XtkAllocState * ) FlsGetValue(alloc_fls);
	if (s) return s;
	s = ( XtkAllocState * ) calloc(1u, sizeof(*s));
	if (!s) return &alloc_fallback;
	if (!FlsSetValue(alloc_fls, s)) {
		free(s);
		return &alloc_fallback;
	}
	return s;
}
#else
static _Thread_local XtkAllocState xtk_alloc_state;

static XtkAllocState              *alloc_state(void) { return &xtk_alloc_state; }
#endif

static bool alloc_should_fail(XtkAllocState *s) {
	s->stats.attempts++;
	if (s->fail_at != s->stats.attempts) return false;
	s->stats.failures++;
	return true;
}

static void alloc_update_peak(XtkAllocState *s) {
	size_t live         = s->current_bytes > s->baseline_bytes ? s->current_bytes - s->baseline_bytes : 0u;
	s->stats.live_bytes = live;
	if (live > s->stats.peak_bytes) s->stats.peak_bytes = live;
}

static void *alloc_new(size_t size, bool zero) {
	XtkAllocState *s = alloc_state();
	if (size > SIZE_MAX - sizeof(XtkAllocHeader)) {
		s->stats.failures++;
		return NULL;
	}
	size_t          total  = sizeof(XtkAllocHeader) + size;
	XtkAllocHeader *header = zero ? calloc(1u, total) : malloc(total);
	if (!header) {
		s->stats.failures++;
		return NULL;
	}
	header->value.size = size;
	s->stats.successes++;
	s->current_bytes += size;
	alloc_update_peak(s);
	return header + 1;
}

void *xtk_alloc(size_t size) {
	if (alloc_should_fail(alloc_state())) return NULL;
	return alloc_new(size, false);
}

void *xtk_alloc_zero(size_t count, size_t size) {
	XtkAllocState *s = alloc_state();
	if (alloc_should_fail(s)) return NULL;
	if (count && size > SIZE_MAX / count) {
		s->stats.failures++;
		return NULL;
	}
	return alloc_new(count * size, true);
}

void *xtk_alloc_resize(void *ptr, size_t size) {
	XtkAllocState *s = alloc_state();
	if (alloc_should_fail(s)) return NULL;
	if (!ptr) return alloc_new(size, false);
	if (size > SIZE_MAX - sizeof(XtkAllocHeader)) {
		s->stats.failures++;
		return NULL;
	}
	XtkAllocHeader *old      = ( XtkAllocHeader * ) ptr - 1;
	size_t          old_size = old->value.size;
	XtkAllocHeader *header   = realloc(old, sizeof(XtkAllocHeader) + size);
	if (!header) {
		s->stats.failures++;
		return NULL;
	}
	header->value.size = size;
	s->stats.successes++;
	s->current_bytes -= old_size;
	s->current_bytes += size;
	alloc_update_peak(s);
	return header + 1;
}

void xtk_alloc_free(void *ptr) {
	if (!ptr) return;
	XtkAllocState  *s       = alloc_state();
	XtkAllocHeader *header  = ( XtkAllocHeader * ) ptr - 1;
	s->current_bytes       -= header->value.size;
	alloc_update_peak(s);
	s->stats.frees++;
	free(header);
}

void xtk_alloc_reset(void) {
	XtkAllocState *s   = alloc_state();
	size_t         cur = s->current_bytes;
	*s                 = (XtkAllocState) {0};
	s->current_bytes   = cur;
	s->baseline_bytes  = cur;
}

void          xtk_alloc_failat(uint64_t attempt) { alloc_state()->fail_at = attempt; }

XtkAllocStats xtk_alloc_stats(void) { return alloc_state()->stats; }
