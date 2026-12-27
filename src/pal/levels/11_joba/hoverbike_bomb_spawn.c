#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
/* hoverbike_bomb_spawn_pal, the PAL copy of hoverbike_bomb_spawn: the same C, with the speed scaled to 50 Hz. */
#include "structs/moby.h"
#include "structs/vector.h"

/* Spawns class 0xA77, copies its position and initializes its travel vector. */


extern f32 g_bomb_velocity_scale __attribute__((sda));

extern f32 g_bomb_speed __attribute__((sda));


/* Spawns a hoverbike bomb thrown from a start point to a target (PAL: speed scaled to 50 Hz). */
u8 *hoverbike_bomb_spawn_pal(u8 *owner, u8 *start_pos, u8 *target_pos, f32 gravity_arg) {
    u8 *owner_or_vars = owner;
    u8 *start = start_pos;
    u8 *target = target_pos;
    f32 gravity = gravity_arg;
    Moby *bomb = CreateMoby(MOBY_CLASS_HOVERBIKE_RACE_BOMB);

    if (bomb != 0) {
        u8 *v1;
        VecQuad *dst;
        f32 travel_time;

        v1 = owner_or_vars;
        owner_or_vars = bomb->pvars;
        moby_init_child_from_parent(bomb, v1);
        v1 = bomb->pclass;
        dst = (VecQuad *)bomb->position;

        bomb->scale = *(f32 *)(v1 + 0x24) * g_bomb_velocity_scale;
        bomb->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
        *dst = *(VecQuad *)start;
        FastVecSub((f32 *)owner_or_vars, (f32 *)target, (f32 *)start);
        *(s32 *)(owner_or_vars + 0x8) = 0;
        travel_time = FastVecLength((f32 *)owner_or_vars) / ((g_bomb_speed * 5.0f + 2.0f) * 0.16666667f);
        vec_scale_to_length((f32 *)owner_or_vars, (f32 *)owner_or_vars, travel_time);
        *(f32 *)(owner_or_vars + 0x8) = weapon_compute_shot_launch_speed(start, target, 0, travel_time, -gravity);
        *(f32 *)(owner_or_vars + 0xC) = gravity;
    }
    return bomb;
}
