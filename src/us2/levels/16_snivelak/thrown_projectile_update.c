#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/gameplay.h"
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
typedef struct ThrownL08ProjectileUpdateVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ThrownL08ProjectileUpdateVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingL08ProjectileUpdateVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingL08ProjectileUpdateVars;

extern int g_thrown_ignored_update_func_l08 __attribute__((sda));
extern int g_thrown_ripple_patches_l08 __attribute__((sda)), g_thrown_ripple_patch_count_l08 __attribute__((sda));
extern CollisionHit g_thrown_coll_result_l08;
extern WeaponRow g_thrown_weapon_table_l08[];
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern WeaponRow g_bouncing_weapon_table_l08[];
extern CollisionHit g_bouncing_coll_result_l08;

/* Thrown projectile (USA v2.00): flies along its arc, collides with the world and the hero, and
   explodes at the end of its lifetime. */
void thrown_l08_projectile_update_us2(Moby *moby) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    ThrownL08ProjectileUpdateVars *vars = moby->pvars;
    char *position = moby->position;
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
    part_emit_sparkle(moby);
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_thrown_weapon_table_l08[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_thrown_ripple_patches_l08, g_thrown_ripple_patch_count_l08, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -PER_SEC(1.5f);
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_thrown_coll_result_l08.point.f[2];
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
            /* The hit branch re-reads the &g_thrown_coll_result_l08 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_thrown_coll_result_l08.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer <= 0x121) {
                    model = g_thrown_coll_result_l08.moby;
                    if (((int)model->update) != g_thrown_ignored_update_func_l08 || model->oclass == 0x336) {
                        moby->command = 1;
                        qcopy(moby->position, &g_thrown_coll_result_l08.point);
                        reflect_vector(&frame.velocity, vars, &g_thrown_coll_result_l08.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_thrown_coll_result_l08.normal, 1.0f);
                    }
                }
            } else {
                if (g_thrown_coll_result_l08.surface >= 1) {
                    moby->command = 1;
                    qcopy(moby->position, &g_thrown_coll_result_l08.point);
                    reflect_vector(&frame.velocity, vars, &g_thrown_coll_result_l08.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_thrown_coll_result_l08.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars);
    }
    if (moby->command) {
        effect_slot_free(vars->unk_1C);
        part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
    }
}

extern unsigned char g_bouncing_weapon_index;
extern int g_bouncing_ignored_update_func_l08 __attribute__((sda));

/* Bouncing projectile (USA v2.00): bounces off surfaces, losing speed each time, and explodes
   when it hits the hero or runs out of lifetime. */
void bouncing_l08_projectile_update_us2(Moby *moby) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BouncingL08ProjectileUpdateVars *vars = moby->pvars;
    char *position = moby->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(moby);
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_bouncing_weapon_table_l08[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->unk_14++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        hit = g_bouncing_coll_result_l08.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer < 0x122) {
                model = g_bouncing_coll_result_l08.moby;
                if (((int)model->update) != g_bouncing_ignored_update_func_l08 || model->oclass == 0x336) {
                    moby->command = 1;
                    {
                        Vec4 *source = &g_bouncing_coll_result_l08.point;
                        void *dest = moby->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &g_bouncing_coll_result_l08.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_bouncing_coll_result_l08.normal, 1.0f);
                }
            }
        } else {
            if (g_bouncing_coll_result_l08.surface > 0) {
                moby->command = 1;
                qcopy(position, &g_bouncing_coll_result_l08.point);
                reflect_vector(&frame.velocity, vars, &g_bouncing_coll_result_l08.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_bouncing_coll_result_l08.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars);
    }
    if (moby->command) {
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 20)
            part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(moby, &frame.velocity, &frame.normal);
    }
}
