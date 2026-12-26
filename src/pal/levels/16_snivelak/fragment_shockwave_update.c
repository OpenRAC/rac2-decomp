#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FragmentShockwaveUpdateVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ f32 radius;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} FragmentShockwaveUpdateVars;

typedef int quad __attribute__((mode(TI)));
extern char g_aim_target_position[];
extern f32 g_shockwave_growth_rate __attribute__((sda));
extern f32 g_shockwave_radius_limit __attribute__((sda));
extern void FastVecAdd(char *, char *, char *);
extern void part_spawn_spinning_fragment_pal(char *);
extern s32 CollLine(char *, char *, s32, s32, s32);
extern void moby_set_state(char *, s32, s32);
extern char *SpawnExplosion_pal(char *, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern int coll_sweep_from_object(char *, char *, f32, f32, u32, s32, s32, s32, f32);
extern s32 flag_set_first_pending(char *);
extern f32 ApproachValue(f32 *, f32, f32);
extern void DeleteMoby(char *);
extern void SweepAndDrawRibbonRing(char *);
extern void gfx_add_draw_callback_first(void (*)(char *), char *);

/* Moves a fragment until impact and runs its fading shock-wave effect. */
void fragment_shockwave_update_pal(Moby *self) {
    quad previous;
    FragmentShockwaveUpdateVars *vars = self->pvars;

    switch (self->state) {
    case 0: {
        char *old = (char *)&previous;
        char *position = self->position;
        qcopy(old,position);
        FastVecAdd(position, position, vars);
        vars->unk_08 -= vars->unk_24;
        part_spawn_spinning_fragment_pal(self);
        if (CollLine(old, position, 0, (s32)self->parent, 0)) {
            qcopy(position ,g_aim_target_position);
            if (vars->unk_20) moby_set_state(self, 2, -1);
            else moby_set_state(self, 1, -1);
        }
        break;
    }
    case 1: {
        char *position = self->position;
        SpawnExplosion_pal(position, 1.0f, 20.0f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, 0);
        coll_sweep_from_object(self, position, 2.0f, 6.0f, 0x10001, 0, 1, 0, 1.0f);
        DeleteMoby(self);
        break;
    }
    case 2:
        if (flag_set_first_pending(self)) {
            SpawnExplosion_pal(self->position, 0.6660000085830688f, 20.0f, 0, 20, 15, 15, 15, 35, 1, 1, 0, 0, 0);
            self->collision = 0;
            self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            self->position[2] += 0.5f;
            vars->unk_30 = 1.0f;
        }
        vars->unk_34 += 0.080000006f;
        if (vars->unk_34 > 1.0f) vars->unk_34 -= 1.0f;
        { f32 radius = vars->radius;
          f32 growth = g_shockwave_growth_rate * 0.020000001f;
          f32 limit = g_shockwave_radius_limit;
          radius += growth;
          vars->radius = radius;
        if (radius >= limit) ApproachValue(&vars->unk_30, 0.0f, 0.080000006f);
        }
        if (vars->unk_30 <= 0.0f) DeleteMoby(self);
        else gfx_add_draw_callback_first(SweepAndDrawRibbonRing, self);
        break;
    }
}
