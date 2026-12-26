#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingL17ObjectUpdateVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x4];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
} FallingL17ObjectUpdateVars;

typedef unsigned int UpdateQuad __attribute__((mode(TI)));
typedef union { UpdateQuad q; float f[4]; } UpdateVec;
extern int g_flash_frame_counter MACRO_ADDR;
extern int g_aim_hit_result NOT_SDA;
extern float g_falling_object_rate __attribute__((sda));
extern UpdateVec g_falling_object_vec __attribute__((sda));
extern char g_effect_color_params[] __attribute__((sda));
extern float coll_probe_ground_height_below(void *, int, float);
extern int platform_is_player_inside_footprint(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void part_spawn_effect_burst(void *, int, int, int, int, int, int, void *);
extern int PlayMobySound(int, int, void *);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Falling object (PAL): drops to the ground while the player is under it and hurts the player if
   it lands on them, then breaks apart with a burst of effects and a sound. */
void falling_l17_object_update_pal(Moby *self) {
    UpdateVec old_position, delta;
    char collision[0x30];
    char *position;
    FallingL17ObjectUpdateVars *data = self->pvars;
    float ground;
    if (data->unk_AC == 1) return;
    position = self->position;
    old_position.q = *(UpdateQuad *)self->position;
    if (self->state == 0) {
        if (data->unk_90 != -1) {
            ground = coll_probe_ground_height_below(position, 0, 0.5f);
            data->unk_9C = g_aim_hit_result;
            if (ground < self->position[2]) {
                data->unk_98 += g_falling_object_rate * 0.00040000002f;
                self->position[2] -= data->unk_98;
            } else {
                data->unk_98 = 0;
                self->position[2] = ground;
            }
            if (platform_is_player_inside_footprint(self)) {
                matrix_mul_vec3(&delta, &g_falling_object_vec, self->rot_rows);
                make_hit_descriptor(collision, self, 0x10001, &delta, 2.0f);
                QueueMobyImpact(g_hero.moby, collision);
            }
        }
    }
    if (g_flash_frame_counter >= 31) {
        if (data->unk_A4 == 0 && data->unk_A8 >= 43 &&
            fast_vec_dist(position, g_hero.motion.pos) < 15.0f && self->state == 0) {
            part_spawn_effect_burst(self, 0x931, 0, 0x931, 4, 6, 0, g_effect_color_params);
            PlayMobySound(0, 0, self);
            self->state = 1;
            self->collision = 0;
            self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            return;
        } else if (data->unk_A4) {
            data->unk_A4 = 0;
            data->unk_A8 = 0;
        } else {
            data->unk_A8 += 1;
        }
    }
    FastVecSub(&delta, position, &old_position);
    mat_combine_and_store((char *)data + 0x50, &delta, self->rot, self->rot);
}
