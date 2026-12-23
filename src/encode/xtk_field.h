#ifndef XTK_FIELD_H
#define XTK_FIELD_H

#include <xtk/xtk_batch.h>

#include <string.h>

typedef struct XtkField {
	bool          emit;
	XtkPropertyId id;
	XtkValue      value;
} XtkField;

static XtkField inline f_bool(XtkPropertyId id, bool v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_BOOL, .u.b = v}
    };
}

static XtkField inline f_i32(XtkPropertyId id, int32_t v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_I32, .u.i32 = v}
    };
}

static XtkField inline f_f32(XtkPropertyId id, float v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_F32, .u.f32 = v}
    };
}

static XtkField inline f_f64(XtkPropertyId id, double v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_F64, .u.f64 = v}
    };
}

static XtkField inline f_enum(XtkPropertyId id, uint32_t v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_ENUM, .u.u32 = v}
    };
}

static XtkField inline f_color(XtkPropertyId id, XtkColor v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_COLOR, .u.color = v}
    };
}

static XtkField inline f_resource(XtkPropertyId id, XtkResource v) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_RESOURCE, .u.resource = v}
    };
}

static XtkField inline f_string(XtkPropertyId id, char const *v) {
	char *text = ( char * ) (v ? v : "");
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_STRING, .u.string = {text, ( uint32_t ) strlen(text)}}
    };
}

static XtkField inline f_bytes(XtkPropertyId id, void const *data, size_t len) {
	return ( XtkField ) {
	  true, id, {.kind = XTK_VALUE_BYTES, .u.bytes = {( uint8_t * ) ( uintptr_t ) data, ( uint32_t ) len}}
    };
}

static XtkField inline f_if(bool emit, XtkField field) {
	field.emit = emit;
	return field;
}

static XtkField inline f_text(XtkPropertyId id, char const *v) { return f_if(v && v [0], f_string(id, v)); }

static bool inline xtk_fields_emit(XtkBatch *batch, XtkNodeRef target, XtkField const *fields, size_t count) {
	for (size_t i = 0; i < count; i++)
		if (fields [i].emit && !xtk_batch_set(batch, target, fields [i].id, fields [i].value, ( XtkChangeStamp ) {0}))
			return false;
	return true;
}

#define EMIT_FIELDS(batch_, target_, fields_)                                          \
	xtk_fields_emit(batch_, target_, fields_, sizeof(fields_) / sizeof((fields_) [0]))

#endif
