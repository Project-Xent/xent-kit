#ifndef XTK_PLAN_H
#define XTK_PLAN_H

#include "xtk_identity.h"
#include "xtk_scratch.h"
#include <xtk/xtk.h>

typedef struct XtkNode XtkNode;

typedef struct XtkKeyedMatch {
	int  *old;
	bool *move;
	int  *retire;
	int   retire_count;
	int   moves_needed;
} XtkKeyedMatch;

bool xtk_plan_matchkeyed(XtkNode const *old_node, XtkEl const *next_el, XtkScratch *scratch, XtkKeyedMatch *match);

bool xtk_plan_sametype(XtkNode const *old_node, XtkEl const *next_el);

#endif
