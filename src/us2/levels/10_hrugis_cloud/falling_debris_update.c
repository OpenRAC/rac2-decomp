#include "common.h"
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

extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern unsigned char g_contact_hit_flag MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern u32 FastDecTimer(u8 *);
extern int CollLine(void *, void *, int, void *, void *);
extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern f32 math_approach_with_velocity(f32 *position, f32 target, f32 *velocity,
                         f32 acceleration, f32 damping, f32 limit, s32 direction);
#define NOT_SDA __attribute__((section(".data")))
extern int r1_D_0012FCF0 NOT_SDA;
extern u32 g_part_tex_sparkle;
extern u32 g_part_tex_streak;
extern s32 func_001163B0(void);
extern u8 *g_part_tex_joint_follow[];
extern f32 g_water_texture_coords[];
extern f32 g_water_base_texture_coords[];
extern s32 g_water_scroll_flags[];
extern f32 func_30F3A0(f32 x);
extern f32 func_30F3B8(f32 x);
extern f32 func_30FE40(f32 a, f32 b);
extern u32 FastDecTimer(u8 *ptr);
extern unsigned char g_bouncing_weapon_index;
typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
extern int g_debris_l04_model_id __attribute__((sda));
extern Collision g_probe_hit;
extern WeaponRow g_weapon_l04_table[];
extern int CollLine(void *, void *, int, void *, void *);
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
extern u32 g_running_total __attribute__((sda));

/* Moves a falling object, bounces it off what it hits and spawns the hit effect. (USA v2.00) */
void falling_l04_debris_update_us2(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    FallingL04DebrisUpdateVars *ctx = obj->pvars;
    char *position = obj->position;
    Moby *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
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
    frame.packet.damage = (&g_weapon_l04_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = &g_probe_hit;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != 0xC0) || ctx->timer < 0x122) {
                reread = &g_probe_hit;
                model = reread->hit;
                if (((int)model->update) != g_debris_l04_model_id || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            collision = &g_probe_hit;
            if (collision->count > 0) {
                obj->command = 1;
                qcopy(position, &collision->point);
                reflect_vector(&frame.velocity, ctx, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}
