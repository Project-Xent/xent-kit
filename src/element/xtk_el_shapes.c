#include "xtk_internal.h"

#include <string.h>

static void *arena_copy(XtkUi *ui, void const *src, size_t size) {
	if (!src || size == 0u) return NULL;
	void *dst = xtk_arena_alloc(xtk_ui_arena(ui), size);
	if (dst) memcpy(dst, src, size);
	return dst;
}

static bool copy_grad(XtkUi *ui, XentLinearGrad const **g) {
	if (!*g) return true;
	*g = ( XentLinearGrad const * ) arena_copy(ui, *g, sizeof(**g));
	return *g != NULL;
}

static bool copy_dashes(XtkUi *ui, XtkShapeStyle *s) {
	if (s->ndash == 0u || !s->dashes) {
		s->dashes = NULL;
		s->ndash  = 0u;
		return true;
	}
	if (( size_t ) s->ndash > SIZE_MAX / sizeof(float)) return false;
	s->dashes = ( float const * ) arena_copy(ui, s->dashes, sizeof(float) * ( size_t ) s->ndash);
	return s->dashes != NULL;
}

static bool style_normalize(XtkUi *ui, XtkShapeStyle *s, XtkStretch default_stretch) {
	if (!s->stretch_none && s->stretch == XTK_STRETCH_NONE) s->stretch = default_stretch;
	if (s->stroke_width == 0.0f) s->stroke_width = 1.0f;
	if (s->stroke_miter_limit == 0.0f) s->stroke_miter_limit = 10.0f;
	return copy_grad(ui, &s->fill_grad) && copy_grad(ui, &s->stroke_grad) && copy_dashes(ui, s);
}

static XtkEl *poly_build(XtkUi *ui, XtkCtrlType type, XtkPolyDesc desc) {
	XtkEl *el = xtk_el_new(ui, type, NULL);
	if (!el || !style_normalize(ui, &desc.style, XTK_STRETCH_NONE)) return NULL;
	if (desc.npoint > 0u && desc.points) {
		if (( size_t ) desc.npoint > SIZE_MAX / sizeof(XentPoint)) return NULL;
		desc.points = ( XentPoint const * ) arena_copy(ui, desc.points, sizeof(XentPoint) * ( size_t ) desc.npoint);
		if (!desc.points) return NULL;
	}
	else {
		desc.points = NULL;
		desc.npoint = 0u;
	}
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

static bool canvas_copy_dl(XtkUi *ui, XtkCanvasDesc *desc) {
	size_t need = xent_dl_encode(desc->dl, NULL, 0u);
	if (need == 0u || need > UINT32_MAX) {
		desc->dl = NULL;
		return true;
	}
	uint8_t *buf = ( uint8_t * ) xtk_arena_alloc(xtk_ui_arena(ui), need);
	if (!buf || xent_dl_encode(desc->dl, buf, need) != need) return false;
	desc->bytes = buf;
	desc->len   = ( uint32_t ) need;
	desc->dl    = NULL;
	return true;
}

static bool canvas_stage_dl(XtkUi *ui, XtkCanvasDesc *desc) {
	if (xtk_model_vervalid(desc->version)) return true;
	if (desc->dl) return canvas_copy_dl(ui, desc);
	if (desc->len == 0u || !desc->bytes) return true;
	uint8_t const *copy = ( uint8_t const * ) arena_copy(ui, desc->bytes, desc->len);
	if (!copy) return false;
	desc->bytes = copy;
	return true;
}

XtkEl *xtk_canvas(XtkUi *ui, XtkCanvasDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_CANVAS, NULL);
	if (!el || !canvas_stage_dl(ui, &desc) || !XTK_EL_STORE(el, desc)) return NULL;
	if (children) xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_rectangle(XtkUi *ui, XtkRectDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_RECTANGLE, NULL);
	if (!el || !style_normalize(ui, &desc.style, XTK_STRETCH_FILL)) return NULL;
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_ellipse(XtkUi *ui, XtkEllipseDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_ELLIPSE, NULL);
	if (!el || !style_normalize(ui, &desc.style, XTK_STRETCH_FILL)) return NULL;
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_line(XtkUi *ui, XtkLineDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_LINE, NULL);
	if (!el || !style_normalize(ui, &desc.style, XTK_STRETCH_NONE)) return NULL;
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_polyline(XtkUi *ui, XtkPolyDesc desc) { return poly_build(ui, XTK_CTRL_POLYLINE, desc); }

XtkEl *xtk_polygon(XtkUi *ui, XtkPolyDesc desc) { return poly_build(ui, XTK_CTRL_POLYGON, desc); }

XtkEl *xtk_path(XtkUi *ui, char const *data, XtkPathDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_PATH, data);
	if (!el || !style_normalize(ui, &desc.style, XTK_STRETCH_NONE)) return NULL;
	return XTK_EL_STORE(el, desc) ? el : NULL;
}
