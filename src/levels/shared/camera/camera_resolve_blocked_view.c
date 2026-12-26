#include "common.h"
#include "structs/hero.h"

/* func_L01_002B5EA0 needs -G8 (it reads D_L01_001A9030 through $gp), so it has this unit of its own.
   Its counterpart in RAC1 is Camera_ResolveBlockedView (src/overlays/l02_aridia/hero_movement.c). */


typedef struct {
    char pad0[0x18];
    int moby;
    char pad1C[4];
    float point[4];
    float pos[4];
    float normal[4];
} CollideHit;

extern CollideHit g_collision_l01_hit;
extern int g_hero_input_lock MACRO_ADDR;

extern void func_002E3438(void *);
extern void func_002CA1C0(void);
extern float func_002E3560(void *, void *);
extern void func_002C8E60(void *, int, float, float, float);
extern void func_002C9020(void *, void *, float);
extern void func_002E3470(void *, void *, void *);
extern void func_002E34A0(void *, void *, void *);
extern float func_002E35A0(void *);
extern void func_002E3738(void *, void *, float);
extern int func_002D4CE0(float, void *, int, int);
extern int func_002D59D0(float, float, void *, int, int);
extern int func_002D71E0(float, void *);

/* Moves the hero by this frame's offset and resolves it against the collision up to eight
   times, taking each hit's position, normal and point. Returns 1 when the hero did not move
   much further than its radius, else -1; for mode 0xF the excess is clamped to 512 a side
   and put back along the offset. */
int Camera_ResolveBlockedView(int arg)
{
    float old[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int steep, i, hit;

    if (g_hero.collision_off_frames)
        return 1;
    qcopy(old, (&g_hero.motion));
    func_002E3438(offset);
    if (g_hero.path_constrain_pending) {
        func_002CA1C0();
        g_hero.path_constrain_pending = 0;
    }
    steep = 0;
    if (func_002E3560((&g_hero.rot_matrix[8]), (g_hero.gravity_dir)) > -0.92f)
        steep = 1;
    if (g_hero.state.control_mode != HERO_MODE_SWIM) {
        if (g_hero.gravity_mode || g_hero.ground_tilt_timer || steep) {
            if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK)
                func_002C9020(offset, offset, 5.0f);
            else if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL || g_hero.ground_tilt_timer)
                func_002C8E60(offset, 0, 0.0f, 0.0f, 0.6f);
            else if (g_hero_input_lock)
                func_002C9020(offset, offset, 0.77f);
            else
                func_002C8E60(offset, 0, 0.0f, 0.0f, g_hero.capsule_bottom);
        } else {
            offset[2] = g_hero.capsule_bottom;
        }
    }
    func_002E3470((&g_hero.motion), (&g_hero.motion), offset);
    for (i = 0; i < 8; i++) {
        Hero *p = &g_hero;
        float *pos;

        if (p->gravity_mode || steep) {
            pos = (&p->motion);
            hit = func_002D4CE0(p->capsule_radius, pos, 0x324, (int)p->moby);
            if (!p->unk_1E6)
                hit |= func_002D71E0(p->capsule_radius, pos);
        } else {
            float h = p->capsule_top - p->capsule_bottom;

            if (h < 0.05f)
                h = 0.05f;
            pos = (&p->motion);
            hit = func_002D59D0(p->capsule_radius, h, pos, 0x324, (int)p->moby);
            if (!p->unk_1E6)
                hit |= func_002D71E0(p->capsule_radius, pos);
        }
        if (!hit)
            break;
        qcopy((&g_hero.motion), g_collision_l01_hit.pos);
        qcopy((g_hero.wall_contact_normal), g_collision_l01_hit.normal);
        qcopy((g_hero.wall_contact_point), g_collision_l01_hit.point);
        p->wall_hit = 1;
        *(int *)&p->coll_hit_moby = g_collision_l01_hit.moby;
    }
    func_002E34A0((&g_hero.motion), (&g_hero.motion), offset);
    func_002E34A0(delta, (&g_hero.motion), old);
    {
        float length = func_002E35A0(delta);

        if (g_hero.capsule_radius * 1.5f < length) {
            if (arg == 0xF) {
                if (delta[0] > 512.0f)
                    delta[0] = 512.0f;
                else if (delta[0] < -512.0f)
                    delta[0] = -512.0f;
                if (delta[1] > 512.0f)
                    delta[1] = 512.0f;
                else if (delta[1] < -512.0f)
                    delta[1] = -512.0f;
                if (delta[2] > 512.0f)
                    delta[2] = 512.0f;
                else if (delta[2] < -512.0f)
                    delta[2] = -512.0f;
                func_002E3738(delta, delta, g_hero.capsule_radius);
                func_002E3470((&g_hero.motion), old, delta);
            }
            return -1;
        }
    }
    return 1;
}
