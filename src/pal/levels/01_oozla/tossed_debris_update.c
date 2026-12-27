#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TossedDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} TossedDebrisVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingDebrisVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingDebrisVars;

extern int g_projectile_model_ref __attribute__((sda));
extern int g_ripple_surfaces_l00 __attribute__((sda)), g_ripple_surface_count_l00 __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern void part_emit_sparkle_pal(void *);
extern void *part_spawn_water_drop_pal(void *, void *, int, int);
extern void part_spawn_big_explosion_pal(void *, void *, void *);

/* Moves a tossed bit of debris through the air, bounces it off the ground or walls, and makes a splash and sparks when it lands in water (PAL copy). */
void tossed_debris_update_pal(Moby *object) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    TossedDebrisVars *vars = object->pvars;
    char *position = object->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PAL_SPEED(PER_SEC(2));
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars, position);
    part_steer_effect_direction(vars->unk_1C, vars, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars, vars);
    vec_add_object_direction_scaled(position, vars, 0.0044f);
    part_emit_sparkle_pal(object);
    frame.packet.source = object;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0xF2)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l00[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)object->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, object, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l00, g_ripple_surface_count_l00, 1,
                object->position[0], object->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.030000001f;
            frame.position.f[0] = object->position[0];
            frame.position.f[1] = object->position[1];
            frame.position.f[2] = g_collision_hit_l00.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, 0.060000002f);
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(6.5f)));
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop_pal(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the &g_collision_hit_l00 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l00.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer <= 0xF1) {
                    model = g_collision_hit_l00.moby;
                    if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                        object->command = 1;
                        qcopy(object->position, &g_collision_hit_l00.point);
                        reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l00.surface >= 1) {
                    object->command = 1;
                    qcopy(object->position, &g_collision_hit_l00.point);
                    reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        object->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars);
    }
    if (object->command) {
        effect_slot_free(vars->unk_1C);
        part_spawn_big_explosion_pal(object, &frame.velocity, &frame.normal);
    }
}


extern unsigned char g_bouncing_weapon_index;
extern void part_spawn_impact_burst_l00_pal(void *, void *, void *);
extern void part_spawn_random_bubble_pal(void *);

/* Moves a bouncing piece of debris through the air. It bounces off surfaces and counts its bounces, then breaks up in a bigger way after 16 (PAL copy). */
void bouncing_debris_update_l01_pal(Moby *object) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BouncingDebrisVars *vars = object->pvars;
    char *position = object->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PAL_SPEED(PER_SEC(2));
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.00044f);
    part_spawn_random_bubble_pal(object);
    frame.packet.source = object;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0xF2)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l00[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)object->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->unk_14++;
    if (CollLine(&frame.old, position, 0x10, object, &frame.packet)) {
        hit = g_collision_hit_l00.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer < 0xF2) {
                model = g_collision_hit_l00.moby;
                if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                    object->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l00.point;
                        void *dest = object->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l00.surface > 0) {
                object->command = 1;
                qcopy(position, &g_collision_hit_l00.point);
                reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        object->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars);
    }
    if (object->command) {
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 17)
            part_spawn_big_explosion_pal(object, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00_pal(object, &frame.velocity, &frame.normal);
    }
}
