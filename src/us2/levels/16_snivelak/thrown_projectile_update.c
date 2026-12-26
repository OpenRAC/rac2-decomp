#include "common.h"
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

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
extern int g_thrown_l08_ignored_update_func __attribute__((sda));
extern int g_thrown_l08_ripple_patches __attribute__((sda)), g_thrown_l08_ripple_patch_count __attribute__((sda));
extern Collision g_thrown_l08_coll_result;
extern WeaponRow g_thrown_l08_weapon_table[];
extern void ref_L08_0039DBE8_06(void *);
extern int CollLine(void *, void *, int, void *, void *);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern void ref_L08_0039DBE8_05(void *, void *, void *);
extern u8 g_font_print_data[];
extern u8 g_screen_update_index;
extern u8 *g_moby_array __attribute__((sda));
extern u8 *g_moby_array_end __attribute__((sda));
extern u8 *g_moby_array __attribute__((sda));
extern u32 g_moby_l08_group_lists[];
extern WeaponRow g_bouncing_l08_weapon_table[];
extern Collision g_bouncing_l08_coll_result;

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
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars, position);
    part_steer_effect_direction(vars->unk_1C, vars, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars, vars);
    vec_add_object_direction_scaled(position, vars, 0.0030555557f);
    ref_L08_0039DBE8_06(moby);
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_thrown_l08_weapon_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_thrown_l08_ripple_patches, g_thrown_l08_ripple_patch_count, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_thrown_l08_coll_result.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, 0.050000004f);
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(0.050000004f, 0.10833334f);
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the collision record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Collision *collision = &g_thrown_l08_coll_result;
            Moby *model;
            Moby *hit;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit != g_hero.moby && hit->oclass != 0xC0) || vars->timer <= 0x121) {
                    reread = &g_thrown_l08_coll_result;
                    model = reread->hit;
                    if (((int)model->update) != g_thrown_l08_ignored_update_func || model->oclass == 0x336) {
                        moby->command = 1;
                        qcopy(moby->position, &reread->point);
                        reflect_vector(&frame.velocity, vars, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->count >= 1) {
                    moby->command = 1;
                    qcopy(moby->position, &collision->point);
                    reflect_vector(&frame.velocity, vars, &collision->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (moby->command) {
        effect_slot_free(vars->unk_1C);
        ref_L08_0039DBE8_05(moby, &frame.velocity, &frame.normal);
    }
}


extern unsigned char g_bouncing_weapon_index;
extern int g_bouncing_l08_ignored_update_func __attribute__((sda));
extern void ref_L08_0039E000_03(void *);
extern void ref_L08_0039E000_04(void *, void *, void *);
extern void ref_L08_0039E000_05(void *, void *, void *);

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
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    ref_L08_0039E000_03(moby);
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_bouncing_l08_weapon_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        collision = &g_bouncing_l08_coll_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != 0xC0) || vars->timer < 0x122) {
                reread = &g_bouncing_l08_coll_result;
                model = reread->hit;
                if (((int)model->update) != g_bouncing_l08_ignored_update_func || model->oclass == 0x336) {
                    moby->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = moby->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            collision = &g_bouncing_l08_coll_result;
            if (collision->count > 0) {
                moby->command = 1;
                qcopy(position, &collision->point);
                reflect_vector(&frame.velocity, vars, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (moby->command) {
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 20)
            ref_L08_0039E000_04(moby, &frame.velocity, &frame.normal);
        else
            ref_L08_0039E000_05(moby, &frame.velocity, &frame.normal);
    }
}


