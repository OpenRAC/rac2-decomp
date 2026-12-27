#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "pvars/water_wave.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/matrixgp.h"
#include "pvars/bomb_glove_shot.h"

extern Matrixgp g_water_wave_matrix __attribute__((sda));
/* The initialization uses GP addressing; updates use absolute field addresses. */
extern Matrixgp matrixGP SDATA(D_L12_001AEE40);
extern int g_height_plane_active_l12 __attribute__((sda));
extern int g_level_frame_count_l12[] __attribute__((sda));
extern float g_height_plane_l12[4] __attribute__((aligned(16), sda));
extern float g_water_wave_speed_min SDATA(D_L12_001AEF4C);
extern float g_water_wave_speed_max SDATA(D_L12_001AEF50);
extern void gfx_draw_water_wave_strips(void *);

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shard_model_id __attribute__((sda));
extern int g_ripple_surfaces_l12 __attribute__((sda)), g_ripple_surface_count_l12 __attribute__((sda));
extern CollisionHit g_collision_hit_l12;
extern WeaponRow g_weapon_table_l12[];

/* Moby class 4944 update. Slowly shifts four wave offsets back and forth so the water surface
   drawing ripples, and drops the drawing when the hero gets close. */
void water_wave_update(Moby *object)
{
    WaterWaveVars *state = object->pvars;
    float wave_a, wave_b, wave_c, wave_d;
    int rows_left, state_id = object->state;
    float *corner;
    switch (state_id) {
    case 0:
        state->phase_a = 0.0f;
        state->phase_b = 0.25f;
        state->phase_c = 0.5f;
        state->phase_d = 0.75f;
        state->unk_20 = 1.0f;
        state->unk_24 = 1.25f;
        state->unk_28 = 1.5f;
        state->unk_2C = 1.75f;
        object->state = 1;
        object->update_dist = 255;
        if (matrixGP.rows[0][0] > 1000.0f) {
            corner = matrixGP.rows[0];
            rows_left = 3;
            do {
                float x = corner[0] * 0.01f;
                float y = corner[1] * 0.01f;
                float z = corner[2] * 0.01f;
                corner[0] = x;
                corner[1] = y;
                corner[2] = z;
                corner += 4;
            } while (--rows_left >= 0);
        }
        break;
    case 1:
        gfx_add_draw_callback_first(gfx_draw_water_wave_strips, object);
        g_height_plane_active_l12 = state_id;
        qcopy(g_height_plane_l12, g_hero.motion.pos);
        g_hero.dive_lockout = 5;
        g_height_plane_l12[3] = 48.0f;
        g_height_plane_l12[2] = FastSin((float)(g_level_frame_count_l12[0] % 360) * 0.017444445f - 3.14f) * 0.25f + 59.5f;
        state->offset += state->step;
        if (state->offset >= 8.0f) state->offset -= 8.0f;
        wave_a = FastSin(state->phase_a * 3.14159f) * 0.01f;
        wave_b = FastSin(state->phase_b * 3.14159f) * 0.025f;
        wave_c = FastSin(state->phase_c * 3.14159f) * 0.01f;
        wave_d = FastSin(state->phase_d * 3.14159f) * 0.025f;
        g_water_wave_matrix.rows[0][2] += wave_a;
        g_water_wave_matrix.rows[1][2] += wave_b;
        g_water_wave_matrix.rows[2][2] += wave_c;
        g_water_wave_matrix.rows[3][2] += wave_d;
        state->phase_a += 0.01f;
        state->phase_b += 0.01f;
        state->phase_c += 0.01f;
        state->phase_d += 0.01f;
        if (state->phase_a > 2.0f) state->phase_a = 0.0f;
        if (state->phase_b > 2.0f) state->phase_b = 0.0f;
        if (state->phase_c > 2.0f) state->phase_c = 0.0f;
        if (state->phase_d > 2.0f) state->phase_d = 0.0f;
        state->step = math_random_float_range(g_water_wave_speed_min, g_water_wave_speed_max);
        break;
    case 2:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 64.0f)
            gfx_add_draw_callback_third(gfx_draw_water_wave_strips, object);
        break;
    }
}

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l12(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    BombGloveShotVars *vars = obj->pvars;
    char *position = obj->position;
    int i, life;
    float dir_angle, dir_speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars->velocity, position);
    part_steer_effect_direction(vars->effect_slot, vars->velocity, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars->velocity, vars->velocity);
    vec_add_object_direction_scaled(position, vars->velocity, PER_SEC_SQ(11));
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l12[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->velocity[2] < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l12, g_ripple_surface_count_l12, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            vars->flight = 1;
            vec_clear_128(vars->velocity);
            vars->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l12.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                dir_angle = math_random_angle();
                dir_speed = math_random_float_range(0.0f, PER_SEC(3));
                frame.spread.f[0] = FastCos(dir_angle) * dir_speed;
                frame.spread.f[1] = FastSin(dir_angle) * dir_speed;
                frame.spread.f[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
                life = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), life);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the &g_collision_hit_l12 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l12.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left <= 0x121) {
                    model = g_collision_hit_l12.moby;
                    if (((int)model->update) != g_shard_model_id || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l12.point);
                        reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l12.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l12.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l12.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l12.point);
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l12.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l12.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (obj->command) {
        effect_slot_free(vars->effect_slot);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l12(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BombGloveShotVars *vars = obj->pvars;
    char *position = obj->position;
    Moby *hit_moby;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars->velocity);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l12[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->flight++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit_moby = g_collision_hit_l12.moby;
        if (hit_moby) {
            Moby *model;
            if ((hit_moby != g_hero.moby && hit_moby->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left < 0x122) {
                model = g_collision_hit_l12.moby;
                if (((int)model->update) != g_shard_model_id || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l12.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l12.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l12.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l12.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l12.point);
                reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l12.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l12.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (obj->command) {
        effect_slot_free(vars->effect_slot);
        if (vars->flight < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}
