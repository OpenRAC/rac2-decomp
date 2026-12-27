#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/render.h"
#include "vector_math.h"

#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingL04DebrisUpdateVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} FallingL04DebrisUpdateVars;

extern float g_disturb_grid_params_l04 MACRO_ADDR, g_surface_box_origin_y_l04 MACRO_ADDR;
#define NOT_SDA __attribute__((section(".data")))
extern unsigned char g_bouncing_weapon_index;
extern int g_debris_model_id_l04 __attribute__((sda));
extern CollisionHit g_collision_hit_l04;
extern WeaponRow g_weapon_table_l04[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
#define MACRO_ADDR __attribute__((section(".sdata")))
extern s32 g_particle_life_step MACRO_ADDR;
extern u16 g_particle_life_reload MACRO_ADDR;
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
extern s32 g_particle_life_step;
extern u16 g_particle_life_reload;

/* Moves a falling object, bounces it off what it hits and spawns the hit effect. (USA v2.00) */
void falling_l04_debris_update_us2(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    FallingL04DebrisUpdateVars *ctx = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l04[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->unk_14++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l04.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->timer < 0x122) {
                model = g_collision_hit_l04.moby;
                if (((int)model->update) != g_debris_model_id_l04 || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l04.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &g_collision_hit_l04.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l04.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l04.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l04.point);
                reflect_vector(&frame.velocity, ctx, &g_collision_hit_l04.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l04.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}
