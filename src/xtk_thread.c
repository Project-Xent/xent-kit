#include "xtk_thread_internal.h"

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
  #endif
  #include <stdint.h>
  #include <windows.h>

void const *xtk_thread_token(void) { return ( void const * ) ( uintptr_t ) GetCurrentThreadId(); }
#else
void const *xtk_thread_token(void) {
	static _Thread_local unsigned char token;
	return &token;
}
#endif
