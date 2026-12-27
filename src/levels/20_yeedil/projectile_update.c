#include "common.h"
#include "structs/hit_info.h"
#include "structs/collision.h"
#include "pvars/projectile4850.h"
#include "pvars/rotating_object.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/collision.h"

/* The grouped quadword copy: the R5900 lq/sq pair with both addresses in registers,
   and the copy as the scheduling barrier the retail's inline-asm macro was. */


extern void EmitJitteredParticleTrail(char *);

extern void part_spawn_spark_burst_l20(char *, int, int);

extern void gfx_draw_projectile_trail(void);


extern CollisionHit g_collision_hit_l20;

/* Flies a shot forward each frame, checks what it hits, and on a hit makes sparks and removes the shot. */
void projectile_update_l20(Moby *moby) {
    char *position = moby->position;
    Projectile4850Vars *vars = moby->pvars;
    char *velocity;
    HitInfo hit_info;

    vec_copy(vars->last_position, position);
    velocity = ((char *)vars->velocity);
    FastVecAdd(position, position, velocity);
    make_hit_descriptor(&hit_info, (int)moby, 0x10001, velocity, vars->radius);
    if (CollLine(vars, position, 0, (int)moby->parent, &hit_info) != 0
        || fast_dec_word_timer(&vars->life) != 0) {
        part_spawn_spark_burst_l20((char *)g_collision_hit_l20.point.i, 0x14, 1);
        snd_play_from_class_bank(2, 0, moby, 0x12EF);
        DeleteMoby((int)moby);
    } else {
        EmitJitteredParticleTrail(moby);
        gfx_add_draw_callback_third(gfx_draw_projectile_trail, (int)moby);
    }
}

/* Fills in the settings block of this object and copies one position vector into it. */
void object_fill_settings_block(Moby *moby) {
    RotatingObjectVars *state = moby->pvars;

    *(f32 *)((state->camera) + 0x0) = 8.0f;
    *(f32 *)((state->camera) + 0x4) = 2.5f;
    *(u8 *)((state->camera) + 0x18) = 1;
    *(u16 *)((state->camera) + 0x1A) = 0;
    *(u8 *)((state->camera) + 0x1E) = 1;
    *(u8 *)((state->camera) + 0x1F) = 0;
    vec_copy(((state->camera) + 0x20), &state->camera_rotation);
}
