#include "common.h"
#include "units.h"
#include "structs/collision.h"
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
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TossedDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} TossedDebrisVars;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_model_id_l01 __attribute__((sda));
extern int g_ripple_surfaces_l01 __attribute__((sda)), g_ripple_surface_count_l01 __attribute__((sda));
extern CollisionHit g_collision_hit_l01;
extern WeaponRow g_weapon_table_l01[];

/* Moves a tossed bit of debris through the air, bounces it off the ground or walls, and makes a splash and sparks when it lands in water. */
void tossed_debris_update(Moby *object) {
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
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars, position);
    part_steer_effect_direction(vars->unk_1C, vars, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars, vars);
    vec_add_object_direction_scaled(position, vars, PER_SEC_SQ(11));
    part_emit_sparkle(object);
    frame.packet.source = object;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l01[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_surfaces_l01, g_ripple_surface_count_l01, 1,
                object->position[0], object->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -PER_SEC(1.5f);
            frame.position.f[0] = object->position[0];
            frame.position.f[1] = object->position[1];
            frame.position.f[2] = g_collision_hit_l01.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l01 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l01.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer <= 0x121) {
                    model = g_collision_hit_l01.moby;
                    if (((int)model->update) != g_debris_model_id_l01 || model->oclass == 0x336) {
                        object->command = 1;
                        qcopy(object->position, &g_collision_hit_l01.point);
                        reflect_vector(&frame.velocity, vars, &g_collision_hit_l01.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l01.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l01.surface >= 1) {
                    object->command = 1;
                    qcopy(object->position, &g_collision_hit_l01.point);
                    reflect_vector(&frame.velocity, vars, &g_collision_hit_l01.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l01.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        object->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (object->command) {
        effect_slot_free(vars->unk_1C);
        part_spawn_big_explosion(object, &frame.velocity, &frame.normal);
    }
}
