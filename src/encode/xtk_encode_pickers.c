#include "xtk_encode.h"
#include "xtk_field.h"
#include "../xtk_internal.h"

bool xtk_encode_datepicker(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkDatePickerDesc const *d         = XTK_EL_DETAIL(el, XtkDatePickerDesc);
	XtkField const           fields [] = {
	  f_string(XTK_PROP_HEADER, d->header),
	  f_i32(XTK_PROP_MIN_YEAR, d->minyear),
	  f_i32(XTK_PROP_MAX_YEAR, d->maxyear),
	  f_bool(XTK_PROP_DAY_VISIBLE, !d->hide_day),
	  f_bool(XTK_PROP_MONTH_VISIBLE, !d->hide_month),
	  f_bool(XTK_PROP_YEAR_VISIBLE, !d->hide_year),
	  f_string(XTK_PROP_DAY_FORMAT, d->day_format),
	  f_string(XTK_PROP_MONTH_FORMAT, d->month_format),
	  f_string(XTK_PROP_YEAR_FORMAT, d->year_format),
	  f_string(XTK_PROP_CALENDAR_ID, d->calendar_id),
	  f_i32(XTK_PROP_DATE, d->date),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

bool xtk_encode_timepicker(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTimePickerDesc const *d         = XTK_EL_DETAIL(el, XtkTimePickerDesc);
	XtkField const           fields [] = {
	  f_string(XTK_PROP_HEADER, d->header),
	  f_enum(XTK_PROP_CLOCK, d->clock),
	  f_i32(XTK_PROP_MINUTE_INCREMENT, d->step > 0 || d->has_step ? d->step : 1),
	  f_i32(XTK_PROP_TIME, d->has_time ? d->minutes : -1),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

bool xtk_encode_calendar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkCalendarDesc const *d = XTK_EL_DETAIL(el, XtkCalendarDesc);
	bool                   shows_mode
	  = d->has_display_mode || d->display_changed.tag != 0 || d->display_mode != XTK_CALENDAR_DISPLAY_MONTH;
	bool           has_dates = d->dates || d->ndate > 0;
	XtkField const fields [] = {
	  f_enum(XTK_PROP_SELECTION_MODE, d->mode),
	  f_if(shows_mode, f_enum(XTK_PROP_DISPLAY_MODE, d->display_mode)),
	  f_i32(XTK_PROP_MIN_DATE, d->mindate),
	  f_i32(XTK_PROP_MAX_DATE, d->maxdate),
	  f_i32(XTK_PROP_FIRST_DAY, d->firstday),
	  f_i32(XTK_PROP_WEEKS_IN_VIEW, d->weeks_in_view),
	  f_bool(XTK_PROP_OUT_OF_SCOPE_ENABLED, !d->no_out_of_scope),
	  f_bool(XTK_PROP_TODAY_HIGHLIGHTED, !d->no_today_highlighted),
	  f_bool(XTK_PROP_GROUP_LABEL_VISIBLE, d->group_label),
	  f_string(XTK_PROP_DAY_OF_WEEK_FORMAT, d->day_of_week_format),
	  f_if(
		d->nblackout > 0, f_bytes(
							XTK_PROP_BLACKOUT_DATES, d->blackout_dates,
							d->blackout_dates ? sizeof(*d->blackout_dates) * ( size_t ) d->nblackout : 0u
						  )
	  ),
	  f_if(
		d->ndensity > 0,
		f_bytes(XTK_PROP_DENSITY_BARS, d->densities, d->densities ? sizeof(*d->densities) * ( size_t ) d->ndensity : 0u)
	  ),
	  f_if(
		has_dates, f_bytes(XTK_PROP_SELECTED_DATES, d->dates, d->dates ? sizeof(*d->dates) * ( size_t ) d->ndate : 0u)
	  ),
	  f_if(!has_dates, f_i32(XTK_PROP_DATE, d->date)),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static int32_t channel_max(int32_t min, int32_t max, int32_t fallback) { return min == 0 && max == 0 ? fallback : max; }

bool           xtk_encode_colorpicker(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkColorPickerDesc const *d         = XTK_EL_DETAIL(el, XtkColorPickerDesc);
	XtkField const            fields [] = {
	  f_enum(XTK_PROP_SPECTRUM, d->spectrum),
	  f_enum(XTK_PROP_SPECTRUM_SHAPE, d->shape),
	  f_i32(XTK_PROP_MIN_HUE, d->min_hue),
	  f_i32(XTK_PROP_MAX_HUE, channel_max(d->min_hue, d->max_hue, 359)),
	  f_i32(XTK_PROP_MIN_SATURATION, d->min_saturation),
	  f_i32(XTK_PROP_MAX_SATURATION, channel_max(d->min_saturation, d->max_saturation, 100)),
	  f_i32(XTK_PROP_MIN_VALUE, d->min_value),
	  f_i32(XTK_PROP_MAX_VALUE, channel_max(d->min_value, d->max_value, 100)),
	  f_bool(XTK_PROP_ALPHA_ENABLED, d->alpha),
	  f_bool(XTK_PROP_MORE_BUTTON_VISIBLE, d->morebutton),
	  f_bool(XTK_PROP_SPECTRUM_VISIBLE, !d->hide_spectrum),
	  f_bool(XTK_PROP_COLOR_PREVIEW_VISIBLE, !d->hide_preview),
	  f_bool(XTK_PROP_COLOR_SLIDER_VISIBLE, !d->hide_slider),
	  f_bool(XTK_PROP_ALPHA_SLIDER_VISIBLE, !d->hide_alpha_slider),
	  f_bool(XTK_PROP_CHANNEL_INPUT_VISIBLE, !d->hide_channel_input),
	  f_bool(XTK_PROP_ALPHA_INPUT_VISIBLE, !d->hide_alpha_input),
	  f_bool(XTK_PROP_HEX_INPUT_VISIBLE, !d->hide_hex_input),
	  f_bool(XTK_PROP_HAS_PREV_COLOR, d->has_previous_color),
	  f_color(XTK_PROP_PREV_COLOR, d->previous_color),
	  f_color(XTK_PROP_COLOR, d->color),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}
