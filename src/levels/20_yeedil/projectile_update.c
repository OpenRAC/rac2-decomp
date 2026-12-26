#include "common.h"
#include "pvars/projectile4850.h"
#include "pvars/rotating_object.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The grouped quadword copy: the R5900 lq/sq pair with both addresses in registers,
   and the copy as the scheduling barrier the retail's inline-asm macro was. */

extern void FastVecAdd(char *, char *, char *);

extern void make_hit_descriptor(char *, int, int, void *, float);

extern int CollLine(void *, void *, int, int, void *);

extern int fast_dec_word_timer(void *);

extern int snd_play_from_class_bank(int, int, void *, int);

extern void gfx_add_draw_callback_third(void *, int);

extern void EmitJitteredParticleTrail(char *);

extern void part_l20_spawn_spark_burst(char *, int, int);

extern void gfx_draw_projectile_trail(void);

extern void DeleteMoby(int);

extern char g_spark_position[];

/* Flies a shot forward each frame, checks what it hits, and on a hit makes sparks and removes the shot. */
void projectile_l20_update(Moby *moby) {
    char *position = moby->position;
    Projectile4850Vars *vars = moby->pvars;
    char *velocity;
    char hit_info[0x30];

    *(VecQuad *)vars->last_position = *(VecQuad *)position;
    velocity = ((char *)vars->velocity);
    FastVecAdd(position, position, velocity);
    make_hit_descriptor(hit_info, (int)moby, 0x10001, velocity, vars->radius);
    if (CollLine(vars, position, 0, (int)moby->parent, hit_info) != 0
        || fast_dec_word_timer(&vars->life) != 0) {
        part_l20_spawn_spark_burst(g_spark_position, 0x14, 1);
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

    *(f32 *)(((char *)state->camera) + 0x0) = 8.0f;
    *(f32 *)(((char *)state->camera) + 0x4) = 2.5f;
    *(u8 *)(((char *)state->camera) + 0x18) = 1;
    *(u16 *)(((char *)state->camera) + 0x1A) = 0;
    *(u8 *)(((char *)state->camera) + 0x1E) = 1;
    *(u8 *)(((char *)state->camera) + 0x1F) = 0;
    *(VecQuad *)(((char *)state->camera) + 0x20) = *(VecQuad *)&state->camera_rotation;
}
