#ifndef XTK_BATCH_INTERNAL_H
#define XTK_BATCH_INTERNAL_H

#include <xtk/xtk_batch.h>

bool            xtk_batch_valueok(XtkValue const *value);
bool            xtk_batch_propok(XtkPropPatch const *prop);
bool            xtk_batch_propsok(XtkPropPatch const *props, uint32_t count);
XtkPropertyKind xtk_batch_propkind(XtkValueKind kind);
bool            xtk_batch_stdpropok(XtkCtrlId control, XtkPropPatch const *patch);
bool            xtk_batch_phasesok(XtkEventId event, uint32_t phases);

void            xtk_batch_reset(XtkBatch *batch, uint64_t revision);
bool            xtk_batch_replaceprop(XtkBatch *batch, uint32_t op_index, XtkValue const *value, XtkChangeStamp change);
bool            xtk_batch_capturebegin(XtkBatch *batch, XtkBatchOp *ops, uint32_t capacity);
void            xtk_batch_captureend(XtkBatch *batch);

#endif
