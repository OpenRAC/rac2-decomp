#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LiftL14ProjectionUpdateVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ u8 pad_64[0x8];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 original_height;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 sound;
    /* 0x7C */ s32 unk_7C;
} LiftL14ProjectionUpdateVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x38]; float height; char tail[0x44]; } Projection;
extern char g_sound_state[];
extern void moby_set_state();
extern void mat_combine_and_store(void *, void *, void *, void *);
extern float math_fabs(float);
extern int IsPointInCuboid(void *, int);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void DeleteMoby(void *);
extern void gfx_draw_moby_edge_lines(char *, int);
extern void lift_clamp_group_riders_pal(char *);
extern int group_is_linked_to_owner(char *), group_is_misaligned(char *);
extern int TryClaimNotice(int, int, int);
extern unsigned int g_pad_held_flags NOT_SDA;
extern Projection *g_platform_projection_table __attribute__((sda));
extern Projection *D_L14_001B268C_gp SDATA(D_L14_001B268C);
extern char g_identity_l14_matrix[] __attribute__((sda));
extern float vec_distance_xy(void *, void *);

/* Move between the initial height and the projection-table height, updating
 * the collision displacement and keeping the movement sound active. */
void lift_l14_projection_update_pal(Moby *self) {
    Vec delta, velocity;
    LiftL14ProjectionUpdateVars *state = self->pvars;
    float target, speed;
    int active, blocked;

    switch ((unsigned char)(s8)self->state) {
    case 0:
        if (!state || state->cuboid_index == -1) {
            DeleteMoby(self);
            return;
        }
        {
            float original_height = self->position[2];
            state->unk_7C = 0;
            state->original_height = original_height;
        }
        gfx_draw_moby_edge_lines(self, 0);
        moby_set_state(self, 1, -1);
        break;
    case 1:
        active = 0;
        if (g_hero.ground_moby == self && g_hero.grounded_frames) {
            lift_clamp_group_riders_pal(self);
            if (!state->unk_6C || group_is_linked_to_owner(self) || group_is_misaligned(self)) {
                TryClaimNotice(4, 0x12EC, 1);
                {
                    int flags = g_pad_held_flags & 0x10;
                    active = flags != 0;
                }
            }
        } else {
            /* Keeping the distance guard in each height case lets the
             * compiler share the floating-point branch, as retail does. */
            if (state->unk_7C) {
                if (g_hero.motion.pos[2] - state->original_height > -0.25f) {
                    if (vec_distance_xy((&g_hero.motion), self->position) < 24.0f)
                        active = 1;
                }
            } else {
                Hero *player = &g_hero;
                if (math_fabs(player->motion.pos[2] - g_platform_projection_table[state->cuboid_index].height) < 1.0f) {
                    if (vec_distance_xy((&player->motion), self->position) < 24.0f)
                        active = 1;
                }
            }
        }
        if (active) {
            moby_set_state(self, 2, -1);
            state->unk_7C = (state->unk_7C + 1) & 1;
            gfx_draw_moby_edge_lines(self, 1);
        }
        break;
    case 2:
        if (state->unk_7C)
            target = D_L14_001B268C_gp[state->cuboid_index].height;
        else
            target = state->original_height;
        speed = 0.0016000001f;
        blocked = 0;
        if (state->unk_7C && g_hero.motion.pos[2] < self->position[2] - 1.0f &&
            IsPointInCuboid((&g_hero.motion), state->cuboid_index)) {
            blocked = 1;
            target += 1.5f;
            speed = 0.0032000002f;
        }
        if (!blocked && math_fabs(self->position[2] - target) <= state->unk_74) {
            self->position[2] = target;
            state->unk_74 = 0.0f;
            moby_set_state(self, 1, -1);
            gfx_draw_moby_edge_lines(self, 0);
            {
                char *collision = (char *)state + 0x20;
                mat_combine_and_store(collision, g_identity_l14_matrix, self->rot, self->rot);
            }
        } else {
            math_step_value_toward_target(&self->position[2], &state->unk_74, target, 0.00080000004f, speed, 0.20000002f);
            velocity.q = 0;
            velocity.f[2] = state->unk_74;
            delta.q = velocity.q;
            mat_combine_and_store((char *)state + 0x20, &delta, self->rot, self->rot);
        }
        break;
    }
    if (math_fabs(state->unk_74) > 0.01f) {
        unsigned char *voice = (unsigned char *)g_sound_state + state->sound * 0x70;
        if (*(char **)(voice + 0x88) != self || !voice[0x74])
            state->sound = PlayMobySound(0, 4, self);
    } else {
        int voice_index = state->sound;
        if (voice_index != -1) {
            unsigned char *voice = (unsigned char *)g_sound_state + voice_index * 0x70;
            if (*(char **)(voice + 0x88) == self && voice[0x74])
                snd_stop_voice(voice_index);
        }
        state->sound = -1;
    }
}
