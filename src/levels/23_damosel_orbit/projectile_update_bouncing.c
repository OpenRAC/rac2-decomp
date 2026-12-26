#include "common.h"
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

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselProjectileVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} DamoselProjectileVars;

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shell_model_pointer __attribute__((sda));
extern int g_water_l23_ripple_surface __attribute__((sda)), g_water_ripple_data __attribute__((sda));
extern Collision g_last_ray_hit;
extern WeaponRow g_weapon_l23_table[];
extern int CollLine(void *, void *, int, void *, void *);
extern void RippleDisturb(int, int, int, float, float, float, float);

/* Moves a flying projectile one step, checks what it hits, and on impact bounces it or bursts it into sparks. Part of the effect debris is thrown out when the shot hits the ground. */
void projectile_l23_update_bouncing(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    DamoselProjectileVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx, position);
    part_steer_effect_direction(ctx->unk_1C, ctx, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx, ctx);
    vec_add_object_direction_scaled(position, ctx, 0.0030555557f);
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_l23_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_water_l23_ripple_surface, g_water_ripple_data, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->unk_14 = 1;
            vec_clear_128(ctx);
            ctx->unk_08 = -0.025000002f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_last_ray_hit.point.f[2];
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
            Collision *collision = &g_last_ray_hit;
            Moby *model;
            Moby *hit;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->timer <= 0x121) {
                    reread = &g_last_ray_hit;
                    model = reread->hit;
                    if (((int)model->update) != g_shell_model_pointer || model->oclass == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &reread->point);
                        reflect_vector(&frame.velocity, ctx, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->count >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &collision->point);
                    reflect_vector(&frame.velocity, ctx, &collision->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->unk_1C);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}
