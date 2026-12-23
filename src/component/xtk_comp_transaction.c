#include "xtk_comp_rtinternal.h"

#include <string.h>

static void *dup_props(XtkCompType const *type, void const *src, uint32_t len) {
	if (type->props_size == 0u) return NULL;
	if (!src || len != ( uint32_t ) type->props_size) return NULL;
	void *dst = xtk_alloc(type->props_size);
	if (!dst) return NULL;
	if (type->copy_props) type->copy_props(NULL, dst, src);
	else memcpy(dst, src, type->props_size);
	return dst;
}

static bool pending_grow(XtkCompRt *rt) {
	if (rt->pending_count < rt->pending_cap) return true;
	uint32_t     cap = rt->pending_cap ? rt->pending_cap * 2u : XTK_COMP_PEND_CAP;
	CompPending *n   = ( CompPending * ) xtk_alloc_resize(rt->pending, sizeof(*n) * cap);
	if (!n) return false;
	rt->pending     = n;
	rt->pending_cap = cap;
	return true;
}

static void abort_one(CompPending *p) {
	if (p->prepare && p->type && p->type->ops.abort) p->type->ops.abort(p->prepare);
	p->prepare = NULL;
	xtk_alloc_free(p->props_next);
	p->props_next = NULL;
}

void xtk_comp_abort(XtkCompRt *rt) {
	if (!rt) return;
	for (uint32_t i = 0; i < rt->pending_count; i++) abort_one(&rt->pending [i]);
	rt->pending_count = 0u;
}

XtkCompErr xtk_comp_prepmount(
  XtkCompRt *rt, XtkHost *host, XentCtx *ctx, XtkCtrl control, XtkCtrl content_root, XtkCtrl impl_root,
  XtkCompType const *type, void const *props_bytes, uint32_t props_len
) {
	if (!rt || !host || !ctx || !type || control == XTK_CTRL_INVALID) return XTK_COMPONENT_ERR_FAILED;
	if (type->props_size && (!props_bytes || props_len != ( uint32_t ) type->props_size))
		return XTK_COMPONENT_ERR_INVALID_PROPS;
	if (!type->props_size && props_len != 0u) return XTK_COMPONENT_ERR_INVALID_PROPS;
	if (!pending_grow(rt)) return XTK_COMPONENT_ERR_OOM;

	void *props = dup_props(type, props_bytes, props_len);
	if (type->props_size && !props) return XTK_COMPONENT_ERR_OOM;

	XtkCompHost  ch   = xtk_comp_makehost(rt, host, ctx, control, content_root, impl_root);
	XtkCompPrep *prep = NULL;
	XtkCompErr   err  = type->ops.prepare_mount(&ch, control, props, &prep);
	if (err != XTK_COMPONENT_OK || !prep) {
		xtk_alloc_free(props);
		return err == XTK_COMPONENT_OK ? XTK_COMPONENT_ERR_FAILED : err;
	}

	rt->pending [rt->pending_count++] = (CompPending) {
	  .kind         = XTK_COMP_PENDING_MOUNT,
	  .control      = control,
	  .content_root = content_root,
	  .impl_root    = impl_root,
	  .type         = type,
	  .props_next   = props,
	  .props_size   = type->props_size,
	  .prepare      = prep,
	  .host         = host,
	  .ctx          = ctx,
	};
	return XTK_COMPONENT_OK;
}

XtkCompErr xtk_comp_prepupd(
  XtkCompRt *rt, XtkHost *host, XentCtx *ctx, XtkCtrl control, void const *props_bytes, uint32_t props_len
) {
	XtkCompInst *in = rt ? xtk_comp_findinstance(rt, control) : NULL;
	if (!in || !in->type || !in->type->ops.prepare_update) return XTK_COMPONENT_ERR_UNSUPPORTED;
	if (in->type->props_size && (!props_bytes || props_len != ( uint32_t ) in->type->props_size))
		return XTK_COMPONENT_ERR_INVALID_PROPS;
	if (!pending_grow(rt)) return XTK_COMPONENT_ERR_OOM;

	void *props = dup_props(in->type, props_bytes, props_len);
	if (in->type->props_size && !props) return XTK_COMPONENT_ERR_OOM;

	XtkCompHost  ch   = xtk_comp_makehost(rt, host, ctx, control, in->content_root, in->impl_root);
	XtkCompPrep *prep = NULL;
	XtkCompErr   err  = in->type->ops.prepare_update(&ch, control, in->state, in->props, props, &prep);
	if (err != XTK_COMPONENT_OK || !prep) {
		xtk_alloc_free(props);
		return err == XTK_COMPONENT_OK ? XTK_COMPONENT_ERR_FAILED : err;
	}

	rt->pending [rt->pending_count++] = (CompPending) {
	  .kind         = XTK_COMP_PENDING_UPDATE,
	  .control      = control,
	  .content_root = in->content_root,
	  .impl_root    = in->impl_root,
	  .type         = in->type,
	  .props_next   = props,
	  .props_size   = in->type->props_size,
	  .prepare      = prep,
	  .host         = host,
	  .ctx          = ctx,
	};
	return XTK_COMPONENT_OK;
}

static bool commit_pending(XtkCompRt *rt, CompPending *p) {
	if (p->kind == XTK_COMP_PENDING_MOUNT) {
		rt->inst [rt->inst_count++] = (XtkCompInst) {
		  .control      = p->control,
		  .content_root = p->content_root,
		  .impl_root    = p->impl_root,
		  .type         = p->type,
		  .state        = p->type->ops.commit_mount(p->prepare),
		  .props        = p->props_next,
		  .props_size   = p->props_size,
		  .live         = true,
		};
	}
	else {
		XtkCompInst *in = xtk_comp_findinstance(rt, p->control);
		if (!in) return false;
		p->type->ops.commit_update(p->prepare);
		xtk_alloc_free(in->props);
		in->props      = p->props_next;
		in->props_size = p->props_size;
	}
	p->prepare    = NULL;
	p->props_next = NULL;
	return true;
}

XtkCompErr xtk_comp_commit(XtkCompRt *rt) {
	if (!rt) return XTK_COMPONENT_OK;
	uint32_t mounts = 0u;
	for (uint32_t i = 0; i < rt->pending_count; i++) mounts += rt->pending [i].kind == XTK_COMP_PENDING_MOUNT;
	uint32_t cap = rt->inst_cap ? rt->inst_cap : XTK_COMP_INST_CAP;
	while (cap < rt->inst_count + mounts) cap *= 2u;
	if (mounts && cap > rt->inst_cap) {
		XtkCompInst *inst = ( XtkCompInst * ) xtk_alloc_resize(rt->inst, sizeof(*inst) * cap);
		if (!inst) {
			xtk_comp_abort(rt);
			return XTK_COMPONENT_ERR_OOM;
		}
		rt->inst     = inst;
		rt->inst_cap = cap;
	}
	for (uint32_t i = 0; i < rt->pending_count; i++)
		if (!commit_pending(rt, &rt->pending [i])) {
			xtk_comp_abort(rt);
			return XTK_COMPONENT_ERR_FAILED;
		}
	rt->pending_count = 0u;
	return XTK_COMPONENT_OK;
}
