#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileL10FallingUpdateVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ProjectileL10FallingUpdateVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileL10BouncingUpdateVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ProjectileL10BouncingUpdateVars;

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
extern u8 g_item_slot_to_record[];
extern int g_projectile_model_ref __attribute__((sda));
extern int g_ripple_object __attribute__((sda)), g_ripple_param __attribute__((sda));
extern Collision g_collision_result;
extern WeaponRow g_weapon_l00_table[];
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern void part_emit_sparkle_pal(void *);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern void vec_clear_128(void *);
extern char *moby_spawn_scaled_effect(void *, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern void *part_spawn_water_drop_pal(void *, void *, int, int);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int fast_dec_word_timer(void *);
extern void table_clear_entry_flag(int);
extern void part_spawn_big_explosion_pal(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* Falling projectile: moves it each frame, splashes into water or bounces off what it hits, and hands it to the impact code (PAL copy of projectile_falling_update). */
void projectile_l10_falling_update_pal(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    ProjectileL10FallingUpdateVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.040000003f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx, position);
    part_steer_effect_direction(ctx->unk_1C, ctx, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx, ctx);
    vec_add_object_direction_scaled(position, ctx, 0.0044f);
    part_emit_sparkle_pal(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0xF2)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_l00_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && ctx->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_object, g_ripple_param, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->unk_14 = 1;
            vec_clear_128(ctx);
            ctx->unk_08 = -0.030000001f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_result.point.f[2];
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
                frame.spread.f[2] = math_random_float_range(0.060000002f, 0.13000001f);
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop_pal(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the collision record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Collision *collision = &g_collision_result;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit != g_hero.moby && *(short *)(hit + 0xAA) != 0xC0) || ctx->timer <= 0xF1) {
                    reread = &g_collision_result;
                    model = reread->hit;
                    if (*(int *)(model + 0x64) != g_projectile_model_ref || *(short *)(model + 0xAA) == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &reread->point);
                        reflect_vector(&frame.velocity, ctx, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.040000003f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->count >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &collision->point);
                    reflect_vector(&frame.velocity, ctx, &collision->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.040000003f);
                    vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        table_clear_entry_flag(ctx->unk_1C);
        part_spawn_big_explosion_pal(obj, &frame.velocity, &frame.normal);
    }
}

extern unsigned char g_bouncing_weapon_index;
extern void FastVecScale(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_l00_spawn_impact_burst_pal(void *, void *, void *);
extern void part_spawn_random_bubble_pal(void *);

/* Bouncing projectile: moves it each frame, bounces it off what it hits and hands it to the impact code, with a limit on bounces (PAL copy of projectile_bouncing_update). */
void projectile_l10_bouncing_update_pal(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    ProjectileL10BouncingUpdateVars *ctx = obj->pvars;
    char *position = obj->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.040000003f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.00044f);
    part_spawn_random_bubble_pal(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0xF2)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_l00_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = &g_collision_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit != g_hero.moby && *(short *)(hit + 0xAA) != MOBY_CLASS_BOMB_GLOVE) || ctx->timer < 0xF2) {
                reread = &g_collision_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) != g_projectile_model_ref || *(short *)(model + 0xAA) == 0x336) {
                    obj->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.040000003f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            collision = &g_collision_result;
            if (collision->count > 0) {
                obj->command = 1;
                qcopy(position, &collision->point);
                reflect_vector(&frame.velocity, ctx, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.040000003f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        table_clear_entry_flag(ctx->unk_1C);
        if (ctx->unk_14 < 17)
            part_spawn_big_explosion_pal(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst_pal(obj, &frame.velocity, &frame.normal);
    }
}
