#include "xtk_prop_state.h"

#include "../batch/xtk_batch_internal.h"
#include "../xtk_internal.h"
#include "xtk_encode.h"
#include <float.h>
#include <xtk/xtk_alloc.h>
#include <xtk/xtk_catalog.h>

#include <math.h>
#include <string.h>

static void prop_view_items_destroy(XtkPropPatch *items, uint32_t count) {
	for (uint32_t i = 0; i < count; i++) {
		if (items [i].value.kind != XTK_VALUE_BYTES) continue;
		xtk_alloc_free(items [i].value.u.bytes.data);
		items [i].value.u.bytes.data = NULL;
		items [i].value.u.bytes.len  = 0u;
	}
}

static void prop_view_sort(XtkPropPatch *items, uint32_t count) {
	for (uint32_t i = 1; i < count; i++) {
		XtkPropPatch key = items [i];
		uint32_t     j   = i;
		while (j > 0 && items [j - 1].id > key.id) {
			items [j] = items [j - 1];
			j--;
		}
		items [j] = key;
	}
}

static uint32_t prop_view_dedup(XtkPropPatch *items, uint32_t count) {
	if (count <= 1u) return count;
	uint32_t out = 0u;
	for (uint32_t i = 0; i < count; i++) {
		if (i + 1u < count && items [i].id == items [i + 1u].id) {
			if (items [i].value.kind == XTK_VALUE_BYTES) xtk_alloc_free(items [i].value.u.bytes.data);
			continue;
		}
		items [out++] = items [i];
	}
	return out;
}

bool xtk_prop_viewbuild(XtkEl const *el, XtkPropPatch *items, uint32_t capacity, bool skip_model, XtkPropView *out) {
	if (!el || !items || !capacity || !out) return false;
	*out = (XtkPropView) {0};
	XtkBatchOp ops [XTK_PROP_STANDARD_COUNT + 1u];
	if (capacity > XTK_PROP_STANDARD_COUNT + 1u) capacity = XTK_PROP_STANDARD_COUNT + 1u;
	XtkBatch capture;
	if (!xtk_batch_capturebegin(&capture, ops, capacity)) return false;
	bool ok = xtk_encode_propsview(&capture, xtk_ref_existing(( XtkCtrl ) 1u), el, skip_model);
	xtk_batch_captureend(&capture);
	for (uint32_t i = 0; i < capture.count; i++) items [i] = capture.ops [i].u.set_prop.patch;
	if (!ok) {
		prop_view_items_destroy(items, capture.count);
		return false;
	}
	prop_view_sort(items, capture.count);
	out->items = items;
	out->count = prop_view_dedup(items, capture.count);
	return true;
}

void xtk_prop_viewdestroy(XtkPropView *view) {
	if (!view) return;
	prop_view_items_destroy(view->items, view->count);
	*view = (XtkPropView) {0};
}

static XtkPropBlob *blob_create(void const *data, uint32_t len, bool nul_term) {
	size_t extra = ( size_t ) len + (nul_term ? 1u : 0u);
	if (extra > SIZE_MAX - sizeof(XtkPropBlob)) return NULL;
	XtkPropBlob *blob = ( XtkPropBlob * ) xtk_alloc(sizeof(XtkPropBlob) + extra);
	if (!blob) return NULL;
	blob->refcount = 1u;
	blob->len      = len;
	if (len) memcpy(blob->data, data, len);
	if (nul_term) blob->data [len] = '\0';
	return blob;
}

static XtkPropBlob *blob_retain(XtkPropBlob *blob) {
	if (blob) blob->refcount++;
	return blob;
}

static void blob_release(XtkPropBlob *blob) {
	if (blob && --blob->refcount == 0u) xtk_alloc_free(blob);
}

void xtk_prop_slotsrelease(XtkPropSlot *slots, uint32_t count) {
	if (!slots) return;
	for (uint32_t i = 0; i < count; i++) blob_release(slots [i].blob);
}

static bool slot_own(XtkPropSlot *dst, XtkPropertyId id, XtkValue const *value) {
	*dst = (XtkPropSlot) {.id = id, .value = *value};
	if (value->kind == XTK_VALUE_STRING) {
		uint32_t len             = value->u.string.len;
		dst->blob                = len ? blob_create(value->u.string.data, len, true) : NULL;
		dst->value.u.string.data = dst->blob ? ( char * ) dst->blob->data : "";
		return !len || dst->blob;
	}
	if (value->kind == XTK_VALUE_BYTES) {
		uint32_t len            = value->u.bytes.len;
		dst->blob               = len ? blob_create(value->u.bytes.data, len, false) : NULL;
		dst->value.u.bytes.data = dst->blob ? dst->blob->data : NULL;
		return !len || dst->blob;
	}
	return true;
}

static void copy_inline_value(XtkValue *value, unsigned char **cursor) {
	if (value->kind == XTK_VALUE_STRING) {
		uint32_t len = value->u.string.len;
		if (!len) {
			value->u.string.data = "";
			return;
		}
		memcpy(*cursor, value->u.string.data, len);
		(*cursor) [len]       = '\0';
		value->u.string.data  = ( char * ) *cursor;
		*cursor              += ( size_t ) len + 1u;
	}
	else if (value->kind == XTK_VALUE_BYTES) {
		uint32_t len = value->u.bytes.len;
		if (len) memcpy(*cursor, value->u.bytes.data, len);
		value->u.bytes.data  = len ? *cursor : NULL;
		*cursor             += len;
	}
}

static size_t inline_payload_bytes(XtkPropView view) {
	size_t extra = 0u;
	for (uint32_t i = 0; i < view.count; i++) {
		XtkValue const *v = &view.items [i].value;
		if (v->kind == XTK_VALUE_STRING && v->u.string.len) extra += ( size_t ) v->u.string.len + 1u;
		else if (v->kind == XTK_VALUE_BYTES) extra += v->u.bytes.len;
	}
	return extra;
}

XtkPropState *xtk_propstate_copy(XtkPropView view, XtkModelVer model_ver) {
	if (( size_t ) view.count > (SIZE_MAX - sizeof(XtkPropState)) / sizeof(XtkPropSlot)) return NULL;
	size_t head  = sizeof(XtkPropState) + ( size_t ) view.count * sizeof(XtkPropSlot);
	size_t extra = inline_payload_bytes(view);
	if (extra > SIZE_MAX - head) return NULL;
	XtkPropState *state = ( XtkPropState * ) xtk_alloc(head + extra);
	if (!state) return NULL;
	*state = (XtkPropState) {
	  .refcount  = 1u,
	  .count     = view.count,
	  .capacity  = view.count,
	  .revision  = 1u,
	  .model_ver = model_ver,
	  .items     = ( XtkPropSlot * ) (state + 1),
	};
	unsigned char *cursor = ( unsigned char * ) state + head;
	for (uint32_t i = 0; i < view.count; i++) {
		state->items [i] = (XtkPropSlot) {.id = view.items [i].id, .value = view.items [i].value, .blob = NULL};
		copy_inline_value(&state->items [i].value, &cursor);
	}
	return state;
}

XtkPropState *xtk_propstate_retain(XtkPropState *state) {
	if (state) state->refcount++;
	return state;
}

void xtk_propstate_destroy(XtkPropState *state) {
	if (!state || --state->refcount > 0u) return;
	xtk_prop_slotsrelease(state->items, state->count);
	xtk_alloc_free(state);
}

XtkPropSlot const *xtk_propstate_find(XtkPropState const *state, XtkPropertyId id) {
	if (!state || !state->count) return NULL;
	uint32_t lo = 0u, hi = state->count;
	while (lo < hi) {
		uint32_t      mid    = lo + (hi - lo) / 2u;
		XtkPropertyId mid_id = state->items [mid].id;
		if (mid_id == id) return &state->items [mid];
		if (mid_id < id) lo = mid + 1u;
		else hi = mid;
	}
	return NULL;
}

static bool bytes_equal(void const *a, uint32_t an, void const *b, uint32_t bn) {
	return an == bn && (an == 0u || memcmp(a, b, an) == 0);
}

static bool real_equal(double a, double b) { return a == b || (isnan(a) && isnan(b)); }

static bool value_equal(XtkValue const *a, XtkValue const *b) {
	if (a->kind != b->kind) return false;
	switch (a->kind) {
	case XTK_VALUE_NONE     : return true;
	case XTK_VALUE_BOOL     : return a->u.b == b->u.b;
	case XTK_VALUE_I32      : return a->u.i32 == b->u.i32;
	case XTK_VALUE_F32      : return real_equal(a->u.f32, b->u.f32);
	case XTK_VALUE_F64      : return real_equal(a->u.f64, b->u.f64);
	case XTK_VALUE_ENUM     : return a->u.u32 == b->u.u32;
	case XTK_VALUE_COLOR    : return a->u.color.rgba == b->u.color.rgba;
	case XTK_VALUE_RESOURCE : return a->u.resource == b->u.resource;
	case XTK_VALUE_STRING   : return bytes_equal(a->u.string.data, a->u.string.len, b->u.string.data, b->u.string.len);
	case XTK_VALUE_BYTES    : return bytes_equal(a->u.bytes.data, a->u.bytes.len, b->u.bytes.data, b->u.bytes.len);
	default                 : return false;
	}
}

static bool is_model_prop(XtkPropertyId id) {
	return id == XTK_PROP_ITEMS || id == XTK_PROP_NAV_MODEL || id == XTK_PROP_GROUPS || id == XTK_PROP_CANVAS_DL;
}

static bool default_bool(XtkCtrlId type, XtkPropertyId id) {
	switch (id) {
	case XTK_PROP_ENABLED            :
	case XTK_PROP_SETTINGS_VISIBLE   :
	case XTK_PROP_ALWAYS_SHOW_HEADER :
	case XTK_PROP_ICON_VISIBLE       :
	case XTK_PROP_OPEN_CLOSE_ANIM    :
	case XTK_PROP_PRIMARY_ENABLED    :
	case XTK_PROP_SECONDARY_ENABLED  :
	case XTK_PROP_CONSTRAIN_TO_ROOT  :
	case XTK_PROP_CAN_REORDER        :
	case XTK_PROP_THUMB_TOOLTIP      :
	case XTK_PROP_A11Y_DATA_VALID    : return true;
	case XTK_PROP_CLOSABLE           : return type == XTK_CTRL_DIALOG;
	case XTK_PROP_SHOW_PANE_TOGGLE   : return type == XTK_CTRL_NAV;
	case XTK_PROP_TEXT_WRAP          : return type == XTK_CTRL_TEXT;
	case XTK_PROP_TAB_STOP           : return xtk_catalog_tabstop(type);
	default                          : return false;
	}
}

static int32_t default_i32(XtkCtrlId type, XtkPropertyId id) {
	switch (id) {
	case XTK_PROP_REPEAT_DELAY    : return XTK_REPEAT_DELAY_DEFAULT;
	case XTK_PROP_REPEAT_INTERVAL : return XTK_REPEAT_INTERVAL_DEFAULT;
	case XTK_PROP_TAB_INDEX       : return INT32_MAX;
	case XTK_PROP_SELECTED_INDEX  : return type == XTK_CTRL_TREE ? -1 : 0;
	default                       : return 0;
	}
}

static float default_f32(XtkCtrlId type, XtkPropertyId id) {
	switch (id) {
	case XTK_PROP_WIDTH              :
	case XTK_PROP_HEIGHT             :
	case XTK_PROP_CACHE_LENGTH       : return NAN;
	case XTK_PROP_STROKE_WIDTH       :
	case XTK_PROP_STYLE_OPACITY      :
	case XTK_PROP_STYLE_SX           :
	case XTK_PROP_STYLE_SY           : return 1.0f;
	case XTK_PROP_STROKE_MITER_LIMIT : return 10.0f;
	case XTK_PROP_PADDING_LEFT       :
	case XTK_PROP_PADDING_RIGHT      : return type == XTK_CTRL_COLITEM ? 8.0f : 0.0f;
	default                          : return 0.0f;
	}
}

typedef struct TypeDefault {
	XtkCtrlId     type;
	XtkPropertyId id;
	double        value;
} TypeDefault;

static TypeDefault const k_type_defaults [] = {
  {XTK_CTRL_TEXT,             XTK_PROP_FONT_SIZE,              14.0    },
  {XTK_CTRL_SLIDER,           XTK_PROP_ORIENTATION,            1.0     },
  {XTK_CTRL_PIPS,             XTK_PROP_ORIENTATION,            1.0     },
  {XTK_CTRL_FLIP,             XTK_PROP_ORIENTATION,            1.0     },
  {XTK_CTRL_SEGMENTED,        XTK_PROP_ORIENTATION,            1.0     },
  {XTK_CTRL_SLIDER,           XTK_PROP_MAX_F32,                100.0   },
  {XTK_CTRL_PROGRESS,         XTK_PROP_MAX_F32,                100.0   },
  {XTK_CTRL_PROGRESSRING,     XTK_PROP_MAX_F32,                100.0   },
  {XTK_CTRL_SCROLLBAR,        XTK_PROP_MAX_F64,                1.0     },
  {XTK_CTRL_NUMBER,           XTK_PROP_MIN_F64,                -DBL_MAX},
  {XTK_CTRL_NUMBER,           XTK_PROP_MAX_F64,                DBL_MAX },
  {XTK_CTRL_NUMBER,           XTK_PROP_STEP_F64,               1.0     },
  {XTK_CTRL_NUMBER,           XTK_PROP_LARGE_STEP_F64,         10.0    },
  {XTK_CTRL_RATING,           XTK_PROP_VALUE_F64,              -1.0    },
  {XTK_CTRL_RATING,           XTK_PROP_MAX_F64,                5.0     },
  {XTK_CTRL_RATING,           XTK_PROP_PLACEHOLDER_F64,        -1.0    },
  {XTK_CTRL_RATING,           XTK_PROP_INITIAL_VALUE,          1.0     },
  {XTK_CTRL_TIMEPICKER,       XTK_PROP_TIME,                   -1.0    },
  {XTK_CTRL_COMBO,            XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_LOOPING,          XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_TABS,             XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_RADIOGROUP,       XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_LIST,             XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_LISTBOX,          XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_GRIDVIEW,         XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_ITEMSVIEW,        XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_SEGMENTED,        XTK_PROP_SELECTED_INDEX,         -1.0    },
  {XTK_CTRL_PIPS,             XTK_PROP_MAX_VISIBLE,            5.0     },
  {XTK_CTRL_REFRESH,          XTK_PROP_VISUALIZER_SIZE,        100.0   },
  {XTK_CTRL_REFRESH,          XTK_PROP_THRESHOLD_RATIO,        0.8     },
  {XTK_CTRL_COLORPICKER,      XTK_PROP_MAX_HUE,                359.0   },
  {XTK_CTRL_COLORPICKER,      XTK_PROP_MAX_SATURATION,         100.0   },
  {XTK_CTRL_COLORPICKER,      XTK_PROP_MAX_VALUE,              100.0   },
  {XTK_CTRL_CARD,             XTK_PROP_PADDING_LEFT,           16.0    },
  {XTK_CTRL_CARD,             XTK_PROP_PADDING_TOP,            16.0    },
  {XTK_CTRL_CARD,             XTK_PROP_PADDING_RIGHT,          16.0    },
  {XTK_CTRL_CARD,             XTK_PROP_PADDING_BOTTOM,         16.0    },
  {XTK_CTRL_CARD,             XTK_PROP_GAP,                    8.0     },
  {XTK_CTRL_SETTINGSCARD,     XTK_PROP_WRAP_THRESHOLD,         476.0   },
  {XTK_CTRL_SETTINGSEXPANDER, XTK_PROP_WRAP_THRESHOLD,         476.0   },
  {XTK_CTRL_SETTINGSCARD,     XTK_PROP_WRAP_NO_ICON_THRESHOLD, 286.0   },
  {XTK_CTRL_SETTINGSEXPANDER, XTK_PROP_WRAP_NO_ICON_THRESHOLD, 286.0   },
};

static bool type_default(XtkCtrlId type, XtkPropertyId id, XtkValue *value) {
	for (size_t i = 0; i < sizeof(k_type_defaults) / sizeof(k_type_defaults [0]); i++) {
		TypeDefault const *d = &k_type_defaults [i];
		if (d->type != type || d->id != id) continue;
		switch (value->kind) {
		case XTK_VALUE_I32  : value->u.i32 = ( int32_t ) d->value; return true;
		case XTK_VALUE_F32  : value->u.f32 = ( float ) d->value; return true;
		case XTK_VALUE_F64  : value->u.f64 = d->value; return true;
		case XTK_VALUE_ENUM : value->u.u32 = ( uint32_t ) d->value; return true;
		default             : return false;
		}
	}
	return false;
}

XtkValue xtk_prop_default(XtkCtrlId type, XtkPropertyId id, XtkValueKind kind) {
	XtkValue value = {.kind = kind};
	if (type_default(type, id, &value)) return value;
	switch (kind) {
	case XTK_VALUE_BOOL : value.u.b = default_bool(type, id); break;
	case XTK_VALUE_I32  : value.u.i32 = default_i32(type, id); break;
	case XTK_VALUE_F32  : value.u.f32 = default_f32(type, id); break;
	case XTK_VALUE_ENUM :
		if (type == XTK_CTRL_MENUFLY && id == XTK_PROP_PLACEMENT) value.u.u32 = ( uint32_t ) XTK_FLYOUT_PLACE_AUTO;
		break;
	case XTK_VALUE_STRING :
		value.u.string.data = id == XTK_PROP_ON_CONTENT ? "On" : id == XTK_PROP_OFF_CONTENT ? "Off" : "";
		value.u.string.len  = ( uint32_t ) strlen(value.u.string.data);
		break;
	default : break;
	}
	return value;
}

static bool forced(XtkEcho const *echo, XtkPropertyId id) {
	for (uint32_t i = 0; i < echo->nforce; i++)
		if (echo->force [i] == id) return true;
	return false;
}

bool xtk_propstate_diff(
  XtkBatch *batch, XtkNodeRef target, XtkCtrlId type, XtkPropState const *old, XtkPropView next, bool skip_model,
  XtkEcho const *echo, bool *changed
) {
	if (!batch || !changed) return false;
	*changed           = false;
	uint32_t old_count = old ? old->count : 0u;
	uint32_t i = 0u, j = 0u;
	while (i < old_count || j < next.count) {
		XtkPropSlot const  *was = i < old_count ? &old->items [i] : NULL;
		XtkPropPatch const *now = j < next.count ? &next.items [j] : NULL;
		if (was && (!now || was->id < now->id)) {
			i++;
			if (skip_model && is_model_prop(was->id)) continue;
			*changed       = true;
			XtkValue value = xtk_prop_default(type, was->id, was->value.kind);
			if (!xtk_batch_set(batch, target, was->id, value, (XtkChangeStamp) {0})) return false;
			continue;
		}
		j++;
		if (was && was->id == now->id) {
			i++;
			if (value_equal(&was->value, &now->value) && !forced(echo, now->id)) continue;
		}
		*changed = true;
		if (!xtk_batch_set(batch, target, now->id, now->value, echo->stamp)) return false;
	}
	return true;
}

static bool retain_slot(XtkPropSlot *dst, XtkPropSlot const *src, bool detach_inline) {
	if (!src->blob && detach_inline) return slot_own(dst, src->id, &src->value);
	*dst = *src;
	blob_retain(dst->blob);
	return true;
}

static bool merge_slots(
  XtkPropState const *old, XtkPropView next, bool skip_model, bool detach_inline, XtkPropSlot *out, uint32_t *out_count
) {
	uint32_t old_count = old ? old->count : 0u;
	uint32_t i = 0u, j = 0u, k = 0u;
	while (i < old_count || j < next.count) {
		XtkPropSlot const  *was = i < old_count ? &old->items [i] : NULL;
		XtkPropPatch const *now = j < next.count ? &next.items [j] : NULL;
		bool                keep;
		if (was && (!now || was->id < now->id)) {
			i++;
			if (!skip_model || !is_model_prop(was->id)) continue;
			keep = true;
		}
		else {
			j++;
			bool paired = was && was->id == now->id;
			if (paired) i++;
			keep = paired && value_equal(&was->value, &now->value);
		}
		if (!(keep ? retain_slot(&out [k], was, detach_inline) : slot_own(&out [k], now->id, &now->value))) {
			xtk_prop_slotsrelease(out, k);
			return false;
		}
		k++;
	}
	*out_count = k;
	return true;
}

static XtkPropState *
state_alloc_slots(XtkPropSlot const *slots, uint32_t count, uint64_t revision, XtkModelVer model_ver) {
	if (( size_t ) count > (SIZE_MAX - sizeof(XtkPropState)) / sizeof(XtkPropSlot)) return NULL;
	XtkPropState *state = ( XtkPropState * ) xtk_alloc(sizeof(XtkPropState) + ( size_t ) count * sizeof(XtkPropSlot));
	if (!state) return NULL;
	*state = (XtkPropState) {
	  .refcount  = 1u,
	  .count     = count,
	  .capacity  = count,
	  .revision  = revision,
	  .model_ver = model_ver,
	  .items     = ( XtkPropSlot * ) (state + 1),
	};
	if (count) memcpy(state->items, slots, ( size_t ) count * sizeof(XtkPropSlot));
	return state;
}

bool xtk_propstate_prepare(
  XtkPropState *old, XtkPropView next, XtkModelVer model_ver, bool skip_model, XtkArena *patch_arena,
  XtkPropState **out_new, XtkPropSlot **out_patch, uint32_t *out_count
) {
	*out_new              = NULL;
	*out_patch            = NULL;
	*out_count            = 0u;
	uint32_t    max_count = next.count + (skip_model ? 2u : 0u);
	bool        in_place  = old && old->refcount == 1u && max_count <= old->capacity && patch_arena;
	XtkPropSlot merged [XTK_PROP_STANDARD_COUNT + 4u];
	uint32_t    count = 0u;
	if (!merge_slots(old, next, skip_model, !in_place, merged, &count)) return false;
	if (in_place) {
		if (!count) return true;
		XtkPropSlot *staged = ( XtkPropSlot * ) xtk_arena_alloc(patch_arena, ( size_t ) count * sizeof(*staged));
		if (!staged) {
			xtk_prop_slotsrelease(merged, count);
			return false;
		}
		memcpy(staged, merged, ( size_t ) count * sizeof(*staged));
		*out_patch = staged;
		*out_count = count;
		return true;
	}
	XtkPropState *state = state_alloc_slots(merged, count, old ? old->revision + 1u : 1u, model_ver);
	if (!state) {
		xtk_prop_slotsrelease(merged, count);
		return false;
	}
	*out_new = state;
	return true;
}

void xtk_propstate_applypatch(XtkPropState *state, XtkPropSlot const *slots, uint32_t count, XtkModelVer model_ver) {
	if (!state) return;
	xtk_prop_slotsrelease(state->items, state->count);
	if (count) memcpy(state->items, slots, ( size_t ) count * sizeof(XtkPropSlot));
	state->count     = count;
	state->model_ver = model_ver;
	state->revision++;
}
