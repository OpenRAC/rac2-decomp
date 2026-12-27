#include "common.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/collision.h"
/* UpdateMobyLinks_pal, the PAL copy of UpdateMobyLinks: the same C, where rename part_spawn_sparks_between_mobys becomes part_spawn_sparks_between_mobys_pal; rename anim_start_blended becomes anim_start_blended_pal; lit 7 becomes 6; swap locals i n. */
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/pad.h"
#include "game/moby.h"
#include "pvars/linked_moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4A];
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 pad_4C[0x30];
    /* 0x7C */ s32 g_moby_link_frame;
} MobyLinksVars;

/* Small-data sibling of spawn_projectile.c: the body below reaches the level's
   globals through $gp (the file gets -G8 by its name, see config/cflags.txt). */

/* Moby index list: entry 0 is the count, entries 1..count index the 256-byte moby array. */
extern short g_moby_link_index_list[];
/* Base of the moby array. */
extern Moby *g_moby_link_moby_array MACRO_ADDR;
/* Frame counter: an absolute macro load in ordinary flow, a $gp load in a delay slot. */
extern int g_moby_link_frame MACRO_ADDR;
/* Per-row links drawn by DrawMobyLinkQuads: up to eight mobys and a null terminator. */
extern char *g_moby_link_table[10][9];
extern CollisionHit g_moby_link_line_hit;
extern void part_spawn_sparks_between_mobys_pal(void *, void *);
extern void anim_start_blended_pal(void *, int, int, int);

/* Once per frame, links each listed active moby to every other active moby of class 0x81F within
   12 units and in line of sight (up to eight, in the moby's row of g_moby_link_table), registers
   DrawMobyLinkQuads to draw the links, and when a flagged moby of another class (not the hero's)
   blocks a link, marks whichever end of it is nearer to that moby and records the blocker. */
void UpdateMobyLinks_pal(void)
{
    int n, j, i, row;
    Moby *moby;
    Moby *other;
    LinkedMobyVars *vars;
    Moby *hit;

    for (i = 1; i <= g_moby_link_index_list[0]; i++) {
        moby = &g_moby_link_moby_array[g_moby_link_index_list[i]];
        {
            MobyLinksVars *first = moby->pvars;

            if (first->g_moby_link_frame == g_moby_link_frame)
                return;
            first->g_moby_link_frame = g_moby_link_frame;
            first->unk_4A = i - 1;
        }
        if (i >= 11)
            raise_kernel_trap();
        row = i - 1;
        if (moby->state != 6)
            continue;
        n = 0;
        for (j = 1; j <= g_moby_link_index_list[0]; j++) {
            other = &g_moby_link_moby_array[g_moby_link_index_list[j]];
            if (other->state != 6 || other == moby || other->oclass != MOBY_CLASS_HELD_BOT)
                continue;
            if (!(fast_vec_dist(moby->position, other->position) < 12.0f))
                continue;
            if (*(int *)(other->pvars + 0x7C) == g_moby_link_frame)
                continue;
            if (CollLine(other->position, moby->position, 2, 0, 0))
                continue;
            part_spawn_sparks_between_mobys_pal(moby, other);
            if (n >= 8)
                raise_kernel_trap();
            g_moby_link_table[row][n++] = other;
            g_moby_link_table[row][n] = 0;
            if (!CollLine(moby->position, other->position, 0, moby, 0))
                continue;
            hit = g_moby_link_line_hit.moby;
            if (!hit || hit->oclass == moby->oclass || hit == g_hero.moby
                || !(hit->flags & MOBY_IS_TARGET))
                continue;
            if (fast_vec_dist(hit->position, moby->position) < fast_vec_dist(hit->position, other->position))
                other = moby;
            other->state |= 8;
            vars = other->pvars;
            anim_start_blended_pal(other, 1, 0, 2);
            PlayMobySound(0, 0, other);
            *(char **)(&vars->linked) = hit;
            vars->frames = 500;
            vars->is_linked = 1;
            vars->count = 6;
            vars->progress = 0;
        }
        if (n)
            gfx_add_draw_callback_first(DrawMobyLinkQuads, moby);
    }
}
