#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"

extern int g_chainblade_story_active __attribute__((sda));
extern int g_boss_damage_totals[];
extern float g_camera_l02_position[4];
extern int FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern void *moby_get_hit(char *, int, int);
extern int moby_apply_damage_to_object(char *, void *, int);
extern void anim_start_blended(char *, int, int, int);
extern void brawler_advance_damage_stage(char *);
extern void arena_set_current_boss(void *, void *);
extern void chainblade_reset_to_idle(char *);
extern int weapon_select_aim_target(char *, int, int, int, float, float);

/* Sets up the Chainblade's starting values on its first frame, then handles the hits it takes and the hurt animations. */
void chainblade_handle_hits(Moby *self) {
    ChainbladeVars *state = self->pvars;
    char *damage;

    if (self->state == 0) {
        g_chainblade_story_active = 1;
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(24.0f);
        state->unk_D7 = 1;
        state->unk_29 = 1;
        state->unk_1F9 = 1;
        state->unk_32E = 0;
        *(int *)&state->boss = 0;
        state->unk_318 = 0;
        state->unk_31A = 0;
        *(int *)&state->child = 0;
        state->unk_8C = 0.004166667f;
        state->unk_94 = 5.0f;
        state->unk_9C = 0.15f;
        state->unk_BC = 0.25f;
        state->unk_B8 = 0.1f;
        state->unk_28 = 3;
        state->unk_110 = state->unk_90 = 3.0f;
        state->unk_114 = 2.0f;
        state->unk_11C = state->unk_118 = state->unk_1E4 = 0.5f;
        state->unk_120 = 1.1344641f;
        state->unk_140 = 0.52359885f;
        state->unk_144 = 0.01f;
        state->unk_13C = 0.0055555557f;
        chainblade_reset_to_idle(self);
    }
    if (self->in_view) {
        if (fast_vec_dist(self->position, g_camera_l02_position) < 60.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x38;
        }
    }
    if (state->hit_cooldown == 0) {
        damage = moby_get_hit(self, 0x10000, 0);
        if (damage) {
            if (self->state < 5 ||
                (self->state == 10 && state->unk_324 < 5))
                *(int *)(damage + 0x2C) = 0;
            {
                Moby *source = *(char **)(damage + 0x20);
                if (source) {
                    if (source->oclass == 0xC89 /* moby class 3209 */ || source->oclass == 0xBFE /* moby class 3070 */)
                        *(float *)(damage + 0x2C) *= 0.3f;
                }
            }
            g_boss_damage_totals[state->unk_37] += (int)(*(float *)(damage + 0x2C) * 32.0f);
        }
        if (moby_apply_damage_to_object(self, &state->unk_60, 0)) {
            if (self->collision == 0)
                self->collision = self->pclass->collision;
            {
                Moby *source = state->unk_38;
                if (source && source->oclass != 0x47 /* moby class 71 */ && source->oclass != 0)
                    g_chainblade_story_active = 0;
            }
            if (self->behavior == 4) {
                if (self->next_seq != 16)
                    anim_start_blended(self, 16, 0, 3);
            }
            if (self->behavior == 3 && state->unk_20 <= 0.0f) {
                if (self->next_seq != 4)
                    anim_start_blended(self, 4, 0, 3);
            }
        }
        if (self->state != 0 && state->unk_2E == 2) {
            Moby *source = state->boss;
            if (source && source->state != MOBY_FREE &&
                source->state != MOBY_DELETED && source->state >= 3) {
                brawler_advance_damage_stage(source);
                arena_set_current_boss(self->parent, state->boss);
            }
            chainblade_reset_to_idle(self);
        }
    }
    state->unk_322 = weapon_select_aim_target(self, state->unk_314, 0, 0, 100.0f, 100.0f);
    *(int *)&state->unk_30C = state->unk_210;
}
