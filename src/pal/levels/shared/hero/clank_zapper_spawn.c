/* clank_zapper_spawn_pal, the PAL copy of clank_zapper_spawn: the same C, where g_clank_zapper_timer is scaled for 50 Hz. */
#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"


typedef struct { char pad[0x10]; f32 f10; char pad14[0xA]; u16 flags; } ClankZapperLink;

typedef struct {
    f32 dir[3];
    f32 pad0C;
    s32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x10];
    f32 vec[4];
} ClankZapperVars;


extern s32 g_clank_zapper_timer __attribute__((sda));
extern s16 g_strand_timers[3];
extern s16 g_strand_periods[3];
extern Moby *CreateMoby(int);
extern ClankZapperLink *moby_get_target_info(void *);
extern void refresh_moby_spatial_bounds(void *);

/* Creates a Clank Zapper at a position, attached to a parent object, with random spin. (PAL: 50 Hz timings) */
Moby *clank_zapper_spawn_pal(f32 *pos, int param, f32 *parent, int extra)
{
    f32 parent_pos[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    Moby *moby;
    ClankZapperVars *vars;
    TargetInfo *link;
    int i;

    moby = CreateMoby(MOBY_CLASS_CLANK_ZAPPER);
    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        moby->flags = MOBY_OWN_MATRIX;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        *(s32 *)&moby->parent = param;
        moby->state = 0;
        qcopy(vars->vec, parent + 4);
        vars->vec[2] += moby_get_target_info(parent)->f10;
        if (parent != 0) {
            qcopy(parent_pos, parent + 4);
            link = moby_get_target_info(parent);
            if (link != 0) {
                gravity_get_up_direction(parent + 4, offset, 1);
                FastVecScale(offset, offset, link->aim_height);
                FastVecAdd(parent_pos, parent_pos, offset);
            }
        }
        qcopy(moby->position, pos);
        {
            int scaled = PAL_FRAMES(g_clank_zapper_timer);
            vars->f10 = scaled;
            vars->f14 = 1.0f / IntToFloat(scaled);
        }
        vars->f1C = extra;
        *(f32 **)((char *)vars + 0xC) = parent;
        if (parent != 0) {
            link = moby_get_target_info(parent);
            if (link != 0)
                *(u16 *)&link->unk_1E |= 0x80;
        }
        moby->rot[0] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[2] = math_random_angle();
        vars->dir[0] = math_random_angle();
        vars->dir[1] = math_random_angle();
        vars->dir[2] = math_random_angle();
        for (i = 0; i < 3; i++) {
            g_strand_timers[i] = -1;
            g_strand_periods[i] = 0x18;
        }
        moby->state = 0;
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
