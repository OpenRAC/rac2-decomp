#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "pvars/receiver_bot.h"
#include "pvars/protopet.h"
#include "pvars/damosel_group_trigger.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/particles.h"
#include "game/render.h"
#include "pvars/damosel_robot.h"

extern int text_measure_width_small_2_kr(void *a0, void *a1, const char *a2);
extern char g_font_glyphs_large_l18[];

/* Returns the scaled width of the fixed string g_font_glyphs_large_l18, passing both arguments on to
   the measuring routine. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_draw_fixed_kr(unsigned char *text, int count) {
    return text_measure_width_small_2_kr(text, count, g_font_glyphs_large_l18);
}

/* Slot i of the object's eight group ids (the words at +0x60). Retail rebuilds the slot address
   at every test of the walk, which is what an inline helper expanded in place does. */
static __inline__ int L18_GroupId(DamoselGroupTriggerVars *pvars, int i) {
    int off = i << 2;
    int *ids = (int *)((unsigned char *)pvars + 0x60);
    return *(int *)((char *)ids + off);
}

/* The engine's walk over a group's terminated stream of 15-bit actor indices, written as in
   the other matched walks (FOR_EACH_ID in spark_burst_on_hit_update.c). Its repeated `entry != 0` adds a
   label to the exit test that jump.c cannot thread before cse, so the rolled test is not copied
   in front of the loop; the PRE copies then land behind NOTE_INSN_LOOP_BEG, last in the init. */
#define L18_FOR_EACH_ID(entry, i) \
    for (entry = D_L18_001FB320[*(int *)(state + 0x60 + (i) * 4)]; \
         (*(int *)(state + 0x60 + (i) * 4) & 0xFF) != 0xFF && *(int *)(state + 0x60 + (i) * 4) <= D_L18_001B2838[0] && entry != 0 && \
         ((entry != 0 && (short)entry[-1] >= 0) || entry == D_L18_001FB320[*(int *)(state + 0x60 + (i) * 4)]); \
         entry++)

/* Disables every actor of group i: clears flag bits 0, 1 and 6 and sets bit 12 at +0x34,
   copies the word at +0x10 of the actor's +0x24 block to +0x98 and, unless the owner is of
   kind 0xB69, also clears the byte at +0x31 and sets bit 0 again. */
#define L18_DISABLE_GROUP(i) \
    L18_FOR_EACH_ID(entry, i) { \
        member = &D_L18_001B281C[0][*entry & 0x7fff]; \
        if (member == 0) \
            break; \
        flags = member->flags & 0xffbc; \
        member->flags = flags | 0x1000; \
        member->collision = member->pclass->collision; \
        if (owner->oclass != MOBY_CLASS_PROTOPET) { \
            member->in_view = 0; \
            member->flags = flags | 0x1001; \
        } \
    }

#undef L18_DISABLE_GROUP
#undef L18_FOR_EACH_ID
#undef L18_GROUP_ID

/* Returns the group ID at index i in the array that starts at pvars + base. */
static __inline__ int L18_SelectionGroupId(char *pvars, int i, int base) {
    int off = i << 2;
    int *groups = (int *)(pvars + base);
    return *(int *)((char *)groups + off);
}
