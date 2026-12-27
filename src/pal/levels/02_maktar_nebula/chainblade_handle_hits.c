#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "pvars/chainblade.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

extern int g_chainblade_story_active __attribute__((sda));
extern int g_boss_damage_totals[];
extern CameraSystem g_camera_l02;
extern int moby_apply_damage_to_object_pal(char *, void *, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern void brawler_advance_damage_stage(char *);
extern void arena_set_current_boss(void *, void *);
extern void chainblade_reset_to_idle(char *);
extern int weapon_select_aim_target(char *, int, int, int, float, float);

/* Sets up the Chainblade's starting values on its first frame, then handles the hits it takes and the hurt animations. */
void chainblade_handle_hits_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;
    Impact *damage;

    if (self->state == 0) {
        g_chainblade_story_active = 1;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(24.0f);
        state->reaction.ignores_small = 1;
        state->info.is_living = 1;
        state->move.run_anim = 1;
        state->timer = 0;
        state->boss = 0;
        state->was_hit = 0;
        state->phase = 0;
        state->child = 0;
        state->reaction.drag = 0.006f;
        state->reaction.height = 5.0f;
        state->reaction.bounce = 0.15f;
        state->reaction.big_hit = 0.25f;
        state->reaction.small_hit = 0.1f;
        state->info.weight = 3;
        state->move.radius = state->reaction.radius = 3.0f;
        state->move.clearance = 2.0f;
        state->move.max_step_down = state->move.max_step_up = state->move.max_anim_speed = 0.5f;
        state->move.max_slope = DEG(65);
        state->move.walk_angle = DEG(30);
        state->move.arrive_distance = 0.01f;
        state->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        chainblade_reset_to_idle(self);
    }
    if (self->in_view) {
        if (fast_vec_dist(self->position, g_camera_l02.pos) < 60.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x38;
        }
    }
    if (*(s16 *)&state->hit_cooldown == 0) {
        damage = moby_get_hit(self, 0x10000, 0);
        if (damage) {
            if (self->state < 5 ||
                (self->state == CHAINBLADE_GESTURES && state->previous_state < 5))
                *(int *)(&damage->damage) = 0;
            {
                Moby *source = damage->source;
                if (source) {
                    if (source->oclass == MOBY_CLASS_HOMING_SHOT_2 || source->oclass == MOBY_CLASS_HOMING_MISSILE)
                        damage->damage *= 0.3f;
                }
            }
            g_boss_damage_totals[state->info.hit_kind] += (int)(damage->damage * 32.0f);
        }
        if (moby_apply_damage_to_object_pal(self, &state->reaction.fade.timer, 0)) {
            if (self->collision == 0)
                self->collision = self->pclass->collision;
            {
                Moby *source = (void *)state->info.attacker;
                if (source && source->oclass != MOBY_CLASS_WRENCH && source->oclass != MOBY_CLASS_RATCHET)
                    g_chainblade_story_active = 0;
            }
            if (self->behavior == 4) {
                if (self->next_seq != 16)
                    anim_start_blended_pal(self, 16, 0, 2);
            }
            if (self->behavior == CHAINBLADE_WAS_HIT && state->info.health <= 0.0f) {
                if (self->next_seq != 4)
                    anim_start_blended_pal(self, 4, 0, 2);
            }
        }
        if (self->state != 0 && state->info.morph == 2) {
            Moby *source = (void *)state->boss;
            if (source && source->state != MOBY_FREE &&
                source->state != MOBY_DELETED && source->state >= 3) {
                brawler_advance_damage_stage(source);
                arena_set_current_boss(self->parent, state->boss);
            }
            chainblade_reset_to_idle(self);
        }
    }
    state->sees_target = weapon_select_aim_target(self, state->aim_target, 0, 0, 100.0f, 100.0f);
    state->target = state->aim.moby;
}
