#include "names.h"
/* func_PAL_L00_003B16B8, the PAL copy of func_L00_003ADEA0: the same C, where rename func_L00_003ADCD8 becomes func_PAL_L00_003B14C8; rename func_002A7470 becomes func_PAL_002A7E68; lit 7 becomes 6; swap locals i n. */
#include "common.h"

/* Small-data sibling of L00_003A8E28.c: the body below reaches the level's
   globals through $gp (the file gets -G8 by its name, see config/cflags.txt). */

/* Builds the local vector {scale, 0, 0, 1}, transforms its copy, then adds the object position. */
/* Resets the two slot cursors, then releases the 256-entry slot table. */
extern int g_frame_l00_counter MACRO_ADDR;
/* One 28-byte entry of the slot table (layout as in L00_003B0CE8-g8.c): used holds the frame it was taken. */
/* The hero record: its position at 0x80, the pad buttons word at 0x1230 and the hero moby at 0x2290. */
typedef struct {
    char pad0[0x80];
    float position[4];
    char pad90[0x11A0];
    int buttons;
    char pad1234[0x105C];
    char *moby;
} HeroL00;
extern HeroL00 g_hero_state;
/* Releases slot-table entries taken 480 or more frames ago, steps the moby's state 0, 1, 2, and in
   state 2 spawns a particle at the hero when the hero's button word has a bit of D_00138320 set
   (recording it in a new slot when func_L00_003B0DA0 gives one); then hands both slot cursors to
   ref_L00_003B1270_0. */
/* Moby index list: entry 0 is the count, entries 1..count index the 256-byte moby array. */
extern short g_moby_link_index_list[];
/* Base of the moby array. */
extern char *g_moby_link_moby_array MACRO_ADDR;
/* Frame counter: an absolute macro load in ordinary flow, a $gp load in a delay slot. */
extern int g_moby_link_frame MACRO_ADDR;
/* Per-row links drawn by func_L00_003ADA30: up to eight mobys and a null terminator. */
extern char *g_moby_link_table[10][9];
typedef struct { char pad[0x18]; char *hit; int count; float point[4]; } CollisionADEA0;
extern CollisionADEA0 g_moby_link_line_hit;
extern void raise_kernel_trap(void);
extern float fast_vec_dist(void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void part_spawn_sparks_between_mobys_pal(void *, void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int PlayMobySound(int, int, void *);
extern void gfx_add_draw_callback_first(void *, void *);
extern void DrawMobyLinkQuads(char *);

/* Once per frame, links each listed active moby to every other active moby of class 0x81F within
   12 units and in line of sight (up to eight, in the moby's row of ref_L00_003ADEA0_3), registers
   func_L00_003ADA30 to draw the links, and when a flagged moby of another class (not the hero's)
   blocks a link, marks whichever end of it is nearer to that moby and records the blocker. */
void UpdateMobyLinks_pal(void)
{
    int n, j, i, row;
    char *moby, *other, *vars, *hit;

    for (i = 1; i <= g_moby_link_index_list[0]; i++) {
        moby = g_moby_link_moby_array + (g_moby_link_index_list[i] << 8);
        {
            char *first = *(char **)(moby + 0x68);

            if (*(int *)(first + 0x7C) == g_moby_link_frame)
                return;
            *(int *)(first + 0x7C) = g_moby_link_frame;
            *(short *)(first + 0x4A) = i - 1;
        }
        if (i >= 11)
            raise_kernel_trap();
        row = i - 1;
        if (*(unsigned char *)(moby + 0x20) != 6)
            continue;
        n = 0;
        for (j = 1; j <= g_moby_link_index_list[0]; j++) {
            other = g_moby_link_moby_array + (g_moby_link_index_list[j] << 8);
            if (*(unsigned char *)(other + 0x20) != 6 || other == moby || *(short *)(other + 0xAA) != 0x81F)
                continue;
            if (!(fast_vec_dist(moby + 0x10, other + 0x10) < 12.0f))
                continue;
            if (*(int *)(*(char **)(other + 0x68) + 0x7C) == g_moby_link_frame)
                continue;
            if (CollLine(other + 0x10, moby + 0x10, 2, 0, 0))
                continue;
            part_spawn_sparks_between_mobys_pal(moby, other);
            if (n >= 8)
                raise_kernel_trap();
            g_moby_link_table[row][n++] = other;
            g_moby_link_table[row][n] = 0;
            if (!CollLine(moby + 0x10, other + 0x10, 0, moby, 0))
                continue;
            hit = g_moby_link_line_hit.hit;
            if (!hit || *(short *)(hit + 0xAA) == *(short *)(moby + 0xAA) || hit == g_hero_state.moby
                || !(*(unsigned short *)(hit + 0x34) & 0x1000))
                continue;
            if (fast_vec_dist(hit + 0x10, moby + 0x10) < fast_vec_dist(hit + 0x10, other + 0x10))
                other = moby;
            *(unsigned char *)(other + 0x20) |= 8;
            vars = *(char **)(other + 0x68);
            anim_start_blended_pal(other, 1, 0, 2);
            PlayMobySound(0, 0, other);
            *(char **)(vars + 0x54) = hit;
            *(int *)(vars + 0x58) = 500;
            *(short *)(vars + 0x52) = 1;
            *(short *)(vars + 0x48) = 6;
            *(int *)(vars + 0x40) = 0;
        }
        if (n)
            gfx_add_draw_callback_first(DrawMobyLinkQuads, moby);
    }
}
