#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

typedef struct { char pad[0x10]; f32 f10; char pad14[0xA]; u16 flags; } Link;

typedef struct {
    f32 dir[3];
    f32 pad0C;
    s32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x10];
    f32 anchor_pos[4];
} Vars;


extern s32 g_clank_zapper_timer __attribute__((sda));
extern s16 g_strand_timers[3];
extern s16 g_strand_periods[3];
extern Moby *CreateMoby(int);
extern Link *moby_get_private_value_0(void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecScale(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern f32 func_002EF240(int);
extern f32 math_random_angle(void);
extern void func_002A0F48(void *);

/* Creates a Clank Zapper at a position, attached to a parent object, with random spin. */
Moby *clank_zapper_spawn(f32 *pos, int param, f32 *parent, int extra)
{
    f32 parent_pos[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    Moby *moby;
    Vars *vars;
    Link *link;
    int i;

    moby = CreateMoby(MOBY_CLASS_CLANK_ZAPPER);
    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        moby->flags = 0x100;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        *(s32 *)&moby->parent = param;
        moby->state = 0;
        qcopy(vars->anchor_pos, parent + 4);
        vars->anchor_pos[2] += moby_get_private_value_0(parent)->f10;
        if (parent != 0) {
            qcopy(parent_pos, parent + 4);
            link = moby_get_private_value_0(parent);
            if (link != 0) {
                gravity_get_up_direction(parent + 4, offset, 1);
                FastVecScale(offset, offset, link->f10);
                FastVecAdd(parent_pos, parent_pos, offset);
            }
        }
        qcopy(moby->position, pos);
        vars->f10 = g_clank_zapper_timer;
        vars->f14 = 1.0f / func_002EF240(g_clank_zapper_timer);
        vars->f1C = extra;
        *(f32 **)((char *)vars + 0xC) = parent;
        if (parent != 0) {
            link = moby_get_private_value_0(parent);
            if (link != 0)
                link->flags |= 0x80;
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
        func_002A0F48(moby);
    }
    return moby;
}
