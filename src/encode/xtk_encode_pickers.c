#include "xtk_encode.h"
#include "../xtk_internal.h"

#include <string.h>

typedef struct PickerField {
	XtkPropertyId id;
	XtkValueKind  kind;
	bool          changed;
	XtkValue      value;
} PickerField;

static bool        picker_streq(char const *a, char const *b) { return strcmp(a ? a : "", b ? b : "") == 0; }

static PickerField picker_i32(XtkPropertyId id, bool changed, int32_t v) {
	return (PickerField) {
	  id, XTK_VALUE_I32, changed, {.kind = XTK_VALUE_I32, .u.i32 = v}
    };
}

static PickerField picker_bool(XtkPropertyId id, bool changed, bool v) {
	return (PickerField) {
	  id, XTK_VALUE_BOOL, changed, {.kind = XTK_VALUE_BOOL, .u.b = v}
    };
}

static PickerField picker_enum(XtkPropertyId id, bool changed, uint32_t v) {
	return (PickerField) {
	  id, XTK_VALUE_ENUM, changed, {.kind = XTK_VALUE_ENUM, .u.u32 = v}
    };
}

static PickerField picker_string(XtkPropertyId id, bool changed, char const *text) {
	XtkValue value      = {.kind = XTK_VALUE_STRING};
	value.u.string.data = ( char * ) (text ? text : "");
	value.u.string.len  = ( uint32_t ) strlen(value.u.string.data);
	return (PickerField) {id, XTK_VALUE_STRING, changed, value};
}

static PickerField picker_color(XtkPropertyId id, bool changed, XtkColor c) {
	return (PickerField) {
	  id, XTK_VALUE_COLOR, changed, {.kind = XTK_VALUE_COLOR, .u.color = c}
    };
}

static PickerField picker_bytes(XtkPropertyId id, bool changed, void const *data, uint32_t len) {
	XtkValue value     = {.kind = XTK_VALUE_BYTES};
	value.u.bytes.data = ( uint8_t * ) ( uintptr_t ) data;
	value.u.bytes.len  = data ? len : 0u;
	return (PickerField) {id, XTK_VALUE_BYTES, changed, value};
}

static bool picker_bytes_eq(void const *a, int32_t na, void const *b, int32_t nb, size_t elem) {
	if (na != nb) return false;
	if (na <= 0) return true;
	return a && b && memcmp(a, b, ( size_t ) na * elem) == 0;
}

static int32_t picker_max_or(int min_v, int max_v, int fallback) { return min_v == 0 && max_v == 0 ? fallback : max_v; }

static bool    picker_emit(XtkBatch *batch, XtkNodeRef target, PickerField const *fields, uint32_t count) {
	for (uint32_t i = 0; i < count; i++) {
		if (!fields [i].changed) continue;
		if (!xtk_batch_set(batch, target, fields [i].id, fields [i].value, (XtkChangeStamp) {0})) return false;
	}
	return true;
}

#define PICKER_EMIT(batch_, target_, fields_)                                      \
	picker_emit(batch_, target_, fields_, sizeof(fields_) / sizeof((fields_) [0]))

bool xtk_encode_datepicker(XtkBatch *batch, XtkNodeRef target, XtkEl const *prev, XtkEl const *el) {
	XtkDatePickerDesc const *d         = XTK_EL_DETAIL(el, XtkDatePickerDesc);
	XtkDatePickerDesc const *o         = prev ? XTK_EL_DETAIL(prev, XtkDatePickerDesc) : NULL;
	PickerField              fields [] = {
	  picker_string(XTK_PROP_HEADER, !o || !picker_streq(o->header, d->header), d->header),
	  picker_i32(XTK_PROP_MIN_YEAR, !o || o->minyear != d->minyear, d->minyear),
	  picker_i32(XTK_PROP_MAX_YEAR, !o || o->maxyear != d->maxyear, d->maxyear),
	  picker_bool(XTK_PROP_DAY_VISIBLE, !o || o->hide_day != d->hide_day, !d->hide_day),
	  picker_bool(XTK_PROP_MONTH_VISIBLE, !o || o->hide_month != d->hide_month, !d->hide_month),
	  picker_bool(XTK_PROP_YEAR_VISIBLE, !o || o->hide_year != d->hide_year, !d->hide_year),
	  picker_string(XTK_PROP_DAY_FORMAT, !o || !picker_streq(o->day_format, d->day_format), d->day_format),
	  picker_string(XTK_PROP_MONTH_FORMAT, !o || !picker_streq(o->month_format, d->month_format), d->month_format),
	  picker_string(XTK_PROP_YEAR_FORMAT, !o || !picker_streq(o->year_format, d->year_format), d->year_format),
	  picker_string(XTK_PROP_CALENDAR_ID, !o || !picker_streq(o->calendar_id, d->calendar_id), d->calendar_id),
	  picker_i32(XTK_PROP_DATE, !o || o->date != d->date, d->date),
	  picker_bool(XTK_PROP_ENABLED, !o || o->disabled != d->disabled, !d->disabled),
	};
	return PICKER_EMIT(batch, target, fields);
}

static int32_t time_step(XtkTimePickerDesc const *d) { return d->step > 0 || d->has_step ? d->step : 1; }

bool           xtk_encode_timepicker(XtkBatch *batch, XtkNodeRef target, XtkEl const *prev, XtkEl const *el) {
	XtkTimePickerDesc const *d         = XTK_EL_DETAIL(el, XtkTimePickerDesc);
	XtkTimePickerDesc const *o         = prev ? XTK_EL_DETAIL(prev, XtkTimePickerDesc) : NULL;
	int32_t                  now       = d->has_time ? d->minutes : -1;
	int32_t                  then      = o && o->has_time ? o->minutes : -1;
	PickerField              fields [] = {
	  picker_string(XTK_PROP_HEADER, !o || !picker_streq(o->header, d->header), d->header),
	  picker_enum(XTK_PROP_CLOCK, !o || o->clock != d->clock, ( uint32_t ) d->clock),
	  picker_i32(XTK_PROP_MINUTE_INCREMENT, !o || time_step(o) != time_step(d), time_step(d)),
	  picker_i32(XTK_PROP_TIME, !o || then != now, now),
	  picker_bool(XTK_PROP_ENABLED, !o || o->disabled != d->disabled, !d->disabled),
	};
	return PICKER_EMIT(batch, target, fields);
}

static bool cal_ctrl_display(XtkCalendarDesc const *d) {
	return d && (d->has_display_mode || d->display_changed.tag != 0 || d->display_mode != XTK_CALENDAR_DISPLAY_MONTH);
}

static bool cal_has_dates(XtkCalendarDesc const *d) { return d && (d->dates != NULL || d->ndate > 0); }

bool        xtk_encode_calendar(XtkBatch *batch, XtkNodeRef target, XtkEl const *prev, XtkEl const *el) {
	XtkCalendarDesc const *d         = XTK_EL_DETAIL(el, XtkCalendarDesc);
	XtkCalendarDesc const *o         = prev ? XTK_EL_DETAIL(prev, XtkCalendarDesc) : NULL;
	bool                   ctrl_disp = cal_ctrl_display(d);
	bool                   use_dates = cal_has_dates(d);
	bool                   had_dates = cal_has_dates(o);
	bool dates_diff                  = (use_dates || had_dates)
	                                && (!o || use_dates != had_dates || !picker_bytes_eq(o->dates, o->ndate, d->dates, d->ndate, 4u));
	bool blk_diff                    = (d->nblackout > 0 || (o && o->nblackout > 0))
	                                && (!o || !picker_bytes_eq(o->blackout_dates, o->nblackout, d->blackout_dates, d->nblackout, 4u));
	bool den_diff
	  = (d->ndensity > 0 || (o && o->ndensity > 0))
	 && (!o || !picker_bytes_eq(o->densities, o->ndensity, d->densities, d->ndensity, sizeof(*d->densities)));
	PickerField fields [] = {
	  picker_enum(XTK_PROP_SELECTION_MODE, !o || o->mode != d->mode, ( uint32_t ) d->mode),
	  picker_enum(
		XTK_PROP_DISPLAY_MODE, ctrl_disp && (!o || !cal_ctrl_display(o) || o->display_mode != d->display_mode),
		( uint32_t ) d->display_mode
	  ),
	  picker_i32(XTK_PROP_MIN_DATE, !o || o->mindate != d->mindate, d->mindate),
	  picker_i32(XTK_PROP_MAX_DATE, !o || o->maxdate != d->maxdate, d->maxdate),
	  picker_i32(XTK_PROP_FIRST_DAY, !o || o->firstday != d->firstday, d->firstday),
	  picker_i32(XTK_PROP_WEEKS_IN_VIEW, !o || o->weeks_in_view != d->weeks_in_view, d->weeks_in_view),
	  picker_bool(XTK_PROP_OUT_OF_SCOPE_ENABLED, !o || o->no_out_of_scope != d->no_out_of_scope, !d->no_out_of_scope),
	  picker_bool(
		XTK_PROP_TODAY_HIGHLIGHTED, !o || o->no_today_highlighted != d->no_today_highlighted, !d->no_today_highlighted
	  ),
	  picker_bool(XTK_PROP_GROUP_LABEL_VISIBLE, !o || o->group_label != d->group_label, d->group_label),
	  picker_string(
		XTK_PROP_DAY_OF_WEEK_FORMAT, !o || !picker_streq(o->day_of_week_format, d->day_of_week_format),
		d->day_of_week_format
	  ),
	  picker_bytes(XTK_PROP_BLACKOUT_DATES, blk_diff, d->blackout_dates, ( uint32_t ) d->nblackout * 4u),
	  picker_bytes(
		XTK_PROP_DENSITY_BARS, den_diff, d->densities, ( uint32_t ) d->ndensity * ( uint32_t ) sizeof(*d->densities)
	  ),
	  picker_bytes(XTK_PROP_SELECTED_DATES, dates_diff, d->dates, ( uint32_t ) d->ndate * 4u),
	  picker_i32(XTK_PROP_DATE, !use_dates && (!o || had_dates || o->date != d->date), d->date),
	  picker_bool(XTK_PROP_ENABLED, !o || o->disabled != d->disabled, !d->disabled),
	};
	return PICKER_EMIT(batch, target, fields);
}

bool xtk_encode_colorpicker(XtkBatch *batch, XtkNodeRef target, XtkEl const *prev, XtkEl const *el) {
	XtkColorPickerDesc const *d         = XTK_EL_DETAIL(el, XtkColorPickerDesc);
	XtkColorPickerDesc const *o         = prev ? XTK_EL_DETAIL(prev, XtkColorPickerDesc) : NULL;
	int32_t                   mxh       = picker_max_or(d->min_hue, d->max_hue, 359);
	int32_t                   mxs       = picker_max_or(d->min_saturation, d->max_saturation, 100);
	int32_t                   mxv       = picker_max_or(d->min_value, d->max_value, 100);
	int32_t                   oh        = o ? picker_max_or(o->min_hue, o->max_hue, 359) : -1;
	int32_t                   os        = o ? picker_max_or(o->min_saturation, o->max_saturation, 100) : -1;
	int32_t                   ov        = o ? picker_max_or(o->min_value, o->max_value, 100) : -1;
	PickerField               fields [] = {
	  picker_enum(XTK_PROP_SPECTRUM, !o || o->spectrum != d->spectrum, ( uint32_t ) d->spectrum),
	  picker_enum(XTK_PROP_SPECTRUM_SHAPE, !o || o->shape != d->shape, ( uint32_t ) d->shape),
	  picker_i32(XTK_PROP_MIN_HUE, !o || o->min_hue != d->min_hue, d->min_hue),
	  picker_i32(XTK_PROP_MAX_HUE, !o || oh != mxh, mxh),
	  picker_i32(XTK_PROP_MIN_SATURATION, !o || o->min_saturation != d->min_saturation, d->min_saturation),
	  picker_i32(XTK_PROP_MAX_SATURATION, !o || os != mxs, mxs),
	  picker_i32(XTK_PROP_MIN_VALUE, !o || o->min_value != d->min_value, d->min_value),
	  picker_i32(XTK_PROP_MAX_VALUE, !o || ov != mxv, mxv),
	  picker_bool(XTK_PROP_ALPHA_ENABLED, !o || o->alpha != d->alpha, d->alpha),
	  picker_bool(XTK_PROP_MORE_BUTTON_VISIBLE, !o || o->morebutton != d->morebutton, d->morebutton),
	  picker_bool(XTK_PROP_SPECTRUM_VISIBLE, !o || o->hide_spectrum != d->hide_spectrum, !d->hide_spectrum),
	  picker_bool(XTK_PROP_COLOR_PREVIEW_VISIBLE, !o || o->hide_preview != d->hide_preview, !d->hide_preview),
	  picker_bool(XTK_PROP_COLOR_SLIDER_VISIBLE, !o || o->hide_slider != d->hide_slider, !d->hide_slider),
	  picker_bool(
		XTK_PROP_ALPHA_SLIDER_VISIBLE, !o || o->hide_alpha_slider != d->hide_alpha_slider, !d->hide_alpha_slider
	  ),
	  picker_bool(
		XTK_PROP_CHANNEL_INPUT_VISIBLE, !o || o->hide_channel_input != d->hide_channel_input, !d->hide_channel_input
	  ),
	  picker_bool(XTK_PROP_ALPHA_INPUT_VISIBLE, !o || o->hide_alpha_input != d->hide_alpha_input, !d->hide_alpha_input),
	  picker_bool(XTK_PROP_HEX_INPUT_VISIBLE, !o || o->hide_hex_input != d->hide_hex_input, !d->hide_hex_input),
	  picker_bool(XTK_PROP_HAS_PREV_COLOR, !o || o->has_previous_color != d->has_previous_color, d->has_previous_color),
	  picker_color(XTK_PROP_PREV_COLOR, !o || o->previous_color.rgba != d->previous_color.rgba, d->previous_color),
	  picker_color(XTK_PROP_COLOR, !o || o->color.rgba != d->color.rgba, d->color),
	  picker_bool(XTK_PROP_ENABLED, !o || o->disabled != d->disabled, !d->disabled),
	};
	return PICKER_EMIT(batch, target, fields);
}
