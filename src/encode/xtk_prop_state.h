#ifndef XTK_PROP_STATE_H
#define XTK_PROP_STATE_H

#include <xtk/xtk.h>
#include <xtk/xtk_batch.h>

typedef struct XtkEl    XtkEl;
typedef struct XtkArena XtkArena;

typedef struct XtkPropBlob {
	uint32_t refcount;
	uint32_t len;
	uint8_t  data [];
} XtkPropBlob;

typedef struct XtkPropSlot {
	XtkPropertyId id;
	XtkValue      value;
	XtkPropBlob  *blob;
} XtkPropSlot;

typedef struct XtkPropState {
	uint32_t     refcount;
	uint32_t     count;
	uint32_t     capacity;
	uint64_t     revision;
	XtkModelVer  model_ver;
	XtkPropSlot *items;
} XtkPropState;

typedef struct XtkPropView {
	XtkPropPatch *items;
	uint32_t      count;
} XtkPropView;

bool xtk_prop_viewbuild(XtkEl const *el, XtkPropPatch *items, uint32_t capacity, bool skip_model, XtkPropView *out);
void xtk_prop_viewdestroy(XtkPropView *view);
XtkPropState      *xtk_propstate_copy(XtkPropView view, XtkModelVer model_ver);
XtkPropState      *xtk_propstate_retain(XtkPropState *state);
void               xtk_propstate_destroy(XtkPropState *state);
XtkPropSlot const *xtk_propstate_find(XtkPropState const *state, XtkPropertyId id);
void               xtk_prop_slotsrelease(XtkPropSlot *slots, uint32_t count);
void xtk_propstate_applypatch(XtkPropState *state, XtkPropSlot const *slots, uint32_t count, XtkModelVer model_ver);

typedef struct XtkEcho {
	XtkChangeStamp stamp;
	XtkPropertyId  force [8];
	uint32_t       nforce;
} XtkEcho;

bool xtk_propstate_diff(
  XtkBatch *batch, XtkNodeRef target, XtkCtrlId type, XtkPropState const *old, XtkPropView next, bool skip_model,
  XtkEcho const *echo, bool *changed
);
bool xtk_propstate_prepare(
  XtkPropState *old, XtkPropView next, XtkModelVer model_ver, bool skip_model, XtkArena *patch_arena,
  XtkPropState **out_new, XtkPropSlot **out_patch, uint32_t *out_count
);

#endif
