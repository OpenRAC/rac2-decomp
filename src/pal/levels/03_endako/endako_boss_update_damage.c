#include "common.h"
#include "moby_classes.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/impact.h"
#include "pvars/endako_boss.h"
extern void anim_start_blended_pal(void *, int, int, int);
extern void endako_boss_process_group(void *);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern Moby *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
extern void moby_fade_out_update_pal(void);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void endako_boss_play_voice_lines_pal(void *);
extern Moby *g_moby_pool_start_l03[] __attribute__((sda));
extern u8 g_saved_mission_flags[] NOT_SDA;
extern int g_current_map_index[] __attribute__((sda));
extern LevelPath *g_paths_l03[] NOT_SDA;
extern float g_endako_boss_damage_scale __attribute__((sda));

/* Endako boss damage update: sets the boss up on its first frame (health by difficulty, path
   points), then takes hits, sheds armour pieces as health drops and dies at zero. */
void endako_boss_update_damage_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    Impact *hit;
    Moby *effect;
    LevelPath *path;
    int index, count, part, i, bit;
    float amount;
    union { VecQuad q; float f[4]; } local;

    if (entity->state == 0) {
        state->info.look_range = FloatToInt(30);
        state->info.look_height = FloatToInt(32);
        state->info.morph = 1;
        moby_switch(&g_moby_pool_start_l03[0][state->linked_moby_2], 1);
        if (g_saved_mission_flags[(entity->mission & 0x7F) + (g_current_map_index[0] << 4)] & 0x80) {
            DeleteMoby(entity);
            return;
        }
        state->difficulty = level_get_difficulty_scaled(entity->mission);
        switch (state->difficulty) {
        case 2:
            state->info.max_health = FloatToInt(state->info.max_health * 0.9f);
            break;
        case 1:
            state->info.max_health = FloatToInt(state->info.max_health * 0.7f);
            break;
        }
        state->sound = -1;
        state->info.health = state->info.max_health;
        entity->parts_left = 0x3F;
        entity->update_dist = 255;
        (u16)entity->draw_dist += 0x40;
        state->info.weight = 3;
        state->threshold = state->info.health * 0.75f;
        qcopy(state->base_position, entity->position);
        qcopy(state->start_position, entity->position);
        entity->collision = 0;
        entity->flags = (entity->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(entity, 1, 0);
        if (entity->next_seq) {
            anim_start_blended_pal(entity, 0, 0, 0);
        }
        state->attack_skips_3 = 1;
        state->side = 1;
        path = g_paths_l03[state->entry_path];
        for (index = 0, count = 0; index < path->count; index++) {
            if (path->points[index].w >= 0) {
                state->path_stops[count] = index;
                count++;
                if (count >= 7) {
                    break;
                }
            }
        }
        moby_switch(&g_moby_pool_start_l03[0][state->linked_moby], 1);
        endako_boss_process_group(entity);
    }
    entity->scale = entity->pclass->scale * g_endako_boss_damage_scale;

    hit = moby_get_hit(entity, 0x10000, 0);
    if (hit && *(u8 **)(&hit->source) && hit->source->oclass == MOBY_CLASS_INTERPOLATED_PARTICLE_EMITTER) {
        hit = 0;
    }
    amount = moby_update_aim_target_strength_pal(entity, hit);
    if (amount != 0 || state->info.morph == 2) {
        state->fade.color[0] = 150;
        PlayMobySound(1, 0, entity);
        gfx_start_color_fade_pal(entity, &state->fade);
        if (entity->behavior) {
            if (state->info.morph == 2) {
                state->info.health = 0;
            } else {
                ApproachValue(&state->info.health, 0, amount);
            }
            if (state->info.health == 0 && entity->state != 14 && entity->state != 15) {
                moby_set_state(entity, 14, 1);
            } else if (state->threshold > 0 && state->info.health < state->threshold) {
                for (part = 0; part < 2; part++) {
                    i = state->attack_choices * 2 + part;
                    bit = 1 << i;
                    local.q = 0;
                    local.f[1] = PAL_SPEED(PER_SEC(7));
                    local.f[2] = PAL_SPEED(PER_SEC(5));
                    if (part) {
                        local.f[1] = -PAL_SPEED(PER_SEC(7));
                    }
                    matrix_mul_vec3(&local, &local, entity->rot_rows);
                    effect = cam_moby_create_pal(entity, 1, entity->oclass, i, entity->position,
                                           entity->rot, &local, 255, 30, 15);
                    effect->update = moby_fade_out_update_pal;
                    entity->parts_left &= ~bit;
                }
                state->attack_choices++;
                moby_set_state(entity, 13, 6);
                state->threshold = (FloatToInt(state->info.health * 4 / state->info.max_health) * state->info.max_health) * 0.25f;
            }
        } else if (entity->state == 2) {
            moby_set_state(entity, 3, -1);
            state->path_point = state->path->count - 1;
        }
    }
    if ((unsigned)(entity->state - 6) < 8) {
        weapon_select_aim_target(entity, -1, 0, 0, 16, 8);
    }
    state->info.morph = 1;
    endako_boss_play_voice_lines_pal(entity);
    entity->hit_slot = MOBY_NO_HIT;
}
