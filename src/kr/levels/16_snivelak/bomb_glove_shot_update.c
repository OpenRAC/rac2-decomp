#include "common.h"
#include "structs/path.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "pvars/beam_link_emitter.h"
#include "pvars/patrol_drone.h"
#include "pvars/record.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/audio.h"
#include "pvars/bomb_glove_shot.h"
#include "structs/dobbo_link.h"

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_model_ptr_l09 __attribute__((sda));
extern int g_ripple_surfaces_l09 __attribute__((sda)), g_ripple_surface_count_l09 __attribute__((sda));
extern CollisionHit g_collision_hit_l09;
extern WeaponRow g_weapon_table_l09[];

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l16_kr(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    BombGloveShotVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx->velocity, position);
    part_steer_effect_direction(ctx->effect_slot, ctx->velocity, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx->velocity, ctx->velocity);
    vec_add_object_direction_scaled(position, ctx->velocity, PER_SEC_SQ(11));
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l09[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, ctx->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && ctx->velocity[2] < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l09, g_ripple_surface_count_l09, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->flight = 1;
            vec_clear_128(ctx->velocity);
            ctx->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l09.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, PER_SEC(3));
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the &g_collision_hit_l09 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l09.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left <= 0x121) {
                    model = g_collision_hit_l09.moby;
                    if (((int)model->update) != g_debris_model_ptr_l09 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l09.point);
                        reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l09.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l09.point);
                    reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->time_left)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, ctx->velocity);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect_slot);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l16_kr(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BombGloveShotVars *ctx = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx->velocity);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l09[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->flight++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l09.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left < 0x122) {
                model = g_collision_hit_l09.moby;
                if (((int)model->update) != g_debris_model_ptr_l09 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l09.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l09.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l09.point);
                reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->time_left)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, ctx->velocity);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect_slot);
        if (ctx->flight < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}

Moby;
