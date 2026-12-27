#include "common.h"
#include "globals/scene_playback_state.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"
#include "globals/cutscene_state_data.h"

#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "globals/screen_width.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SplashProjectileVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} SplashProjectileVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AgingProjectileVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} AgingProjectileVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgGfxDrawVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
} SmolgGfxDrawVars;

extern int g_projectile_model_ref __attribute__((sda));
extern int g_ripple_surfaces_l00 __attribute__((sda)), g_ripple_surface_count_l00 __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern void part_emit_sparkle_pal(void *);
extern void *part_spawn_water_drop_pal(void *, void *, int, int);
extern void part_spawn_big_explosion_pal(void *, void *, void *);

/* cutscene_update_spark_effects_pal, the PAL copy of cutscene_update_spark_effects: the same C, where the sparks' life of
   16 frames becomes 13 and the second spark's spin stays a literal 16. */
/* Read once as a GP macro load in a delay slot and otherwise as lui/lw, as at -G0 in retail. */
extern int g_current_game_mode_l17 __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l17;
extern Moby *g_moby_list_head_l17 __attribute__((sda));
typedef struct { char pad0[4]; int state; char pad1[2]; unsigned char opacity, age; } EffectTail;
typedef struct { char pad0[8]; unsigned char color, size; short life; char pad1[0x14]; EffectTail tail; } CutsceneParticle;
/* Each register bank keeps the callee's order (a0-t0: position, spin, axis, colour, count;
   f12-f15: jitter, lo, hi, size); the interleaving gives retail's argument setup order. */
extern CutsceneParticle *part_spawn_spinning_spark_pal(void *, int, float, float, void *, float, unsigned int, float, int);

/* Activates the scene's effect mobys during phase 6 and emits paired sparks from the
   scene actor during two frame windows of phases 4 and 5. */
void cutscene_update_spark_effects_pal(Moby *self) {
    Vec4 velocity, point;
    Moby *obj;
    CutsceneParticle *first, *second;
    EffectTail *detail;
    int amount, state;

    switch (self->state) {
    case 0:
        self->update_dist = 255;
        self->state = 1;
        break;
    case 1:
        if (g_current_game_mode_l17 != 2)
            break;
        if (g_scene_playback_state_l17.selected == 6) {
            Moby *effect_moby;
            for (effect_moby = g_moby_list_head_l17; effect_moby; effect_moby = effect_moby->next) {
                if (effect_moby->oclass == MOBY_CLASS_GRULCH || effect_moby->oclass == MOBY_CLASS_PROXIMITY_PICKUP) {
                    effect_moby->collision = 0;
                    effect_moby->flags = (effect_moby->flags | 0x43) & 0xEFFF;
                }
            }
        }
        state = g_current_game_mode_l17;
        if (state != 2)
            break;
        if (g_scene_playback_state_l17.selected == 4 && (unsigned)(g_scene_playback_state_l17.frame - 301) < 59) {
            obj = g_scene_playback_state_l17.objects[2];
            if (obj->oclass == 0x125E) {
                moby_transform_joint_to_world(obj, 0, &point);
                vec_scale_to_length(&velocity, obj->rot_rows[2], -0.05f);
                amount = math_random_int_below(16);
                if (math_random_int_below(2))
                    amount = -amount;
                first = part_spawn_spinning_spark_pal(&point, amount, 0.1f, 1.0f, &velocity, 0.9f, 0x7F204080, 100000.0f, 0);
                if (first) {
                    first->life = 13;
                    first->size = FloatToInt(4.0f) + 64;
                    detail = &first->tail;
                    detail->opacity = 127;
                    detail->state = state;
                    detail->age = (unsigned char)first->life;
                }
                second = part_spawn_spinning_spark_pal(&point, 16, 0.05f, 1.0f, &velocity, 0.97f, 0x7FFFFFFF, 60000.0f, 0);
                /* Retail tests the first spark again before writing the second. */
                if (first) {
                    detail = &second->tail;
                    second->size = FloatToInt(4.0f) + 64;
                    second->life = 13;
                    second->color = math_random_int_below(255);
                    detail->state = state;
                    detail->opacity = 127;
                    detail->age = (unsigned char)first->life;
                }
                state = g_current_game_mode_l17;
            }
        }
        if (state != 2)
            break;
        if (g_scene_playback_state_l17.selected == 5 && g_scene_playback_state_l17.frame >= 531) {
            obj = g_scene_playback_state_l17.objects[2];
            if (obj->oclass == 0x125E) {
                moby_transform_joint_to_world(obj, 0, &point);
                vec_scale_to_length(&velocity, obj->rot_rows[2], -0.05f);
                amount = math_random_int_below(16);
                if (math_random_int_below(2))
                    amount = -amount;
                first = part_spawn_spinning_spark_pal(&point, amount, 0.1f, 1.0f, &velocity, 0.9f, 0x7F204080, 100000.0f, 0);
                if (first) {
                    first->life = 13;
                    first->size = FloatToInt(4.0f) + 64;
                    detail = &first->tail;
                    detail->opacity = 127;
                    detail->state = state;
                    detail->age = (unsigned char)first->life;
                }
                second = part_spawn_spinning_spark_pal(&point, 16, 0.05f, 1.0f, &velocity, 0.97f, 0x7FFFFFFF, 60000.0f, 0);
                if (first) {
                    detail = &second->tail;
                    second->size = FloatToInt(4.0f) + 64;
                    second->life = 13;
                    second->color = math_random_int_below(255);
                    detail->state = state;
                    detail->opacity = 127;
                    detail->age = (unsigned char)first->life;
                }
            }
        }
        break;
    }
}

/* Moves a flying projectile one step. When it hits something it either makes a splash of small
   drops or marks itself finished and sets off its hit effect (PAL). */
void splash_projectile_update_pal(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    SplashProjectileVars *vars = obj->pvars;
    char *position = obj->position;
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
    part_emit_sparkle_pal(obj);
    frame.packet.source = obj;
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
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l00, g_ripple_surface_count_l00, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.030000001f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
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
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l00.point);
                        reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l00.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l00.point);
                    reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars);
    }
    if (obj->command) {
        effect_slot_free(vars->unk_1C);
        part_spawn_big_explosion_pal(obj, &frame.velocity, &frame.normal);
    }
}

extern unsigned char g_bouncing_weapon_index;
extern void part_spawn_impact_burst_l00_pal(void *, void *, void *);
extern void part_spawn_random_bubble_pal(void *);

/* Moves a projectile one step and counts its age. When it hits something it sets off a small
   hit effect if it is young, or a bigger one if it is older (PAL). */
void aging_projectile_update_pal(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    AgingProjectileVars *vars = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PAL_SPEED(PER_SEC(2));
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.00044f);
    part_spawn_random_bubble_pal(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0xF2)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l00[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->unk_14++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l00.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer < 0xF2) {
                model = g_collision_hit_l00.moby;
                if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l00.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l00.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l00.point);
                reflect_vector(&frame.velocity, vars, &g_collision_hit_l00.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PAL_SPEED(PER_SEC(2)));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars);
    }
    if (obj->command) {
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 17)
            part_spawn_big_explosion_pal(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00_pal(obj, &frame.velocity, &frame.normal);
    }
}

/* gfx_draw_fading_tile_grid_pal, the PAL copy of gfx_draw_fading_tile_grid: the same C, where the 90-tick fade
 * becomes 75. */

extern ScreenWidth g_screen_width MACRO_ADDR;
extern int g_tile_grid_scroll[];

/* Draws a grid of small square tiles over the whole screen. Each tile fades according to the
   object's timer and shows a random part of the texture (PAL: 75-tick fade). */
void gfx_draw_fading_tile_grid_pal(Moby *moby) {
    SmolgGfxDrawVars *vars = moby->pvars;
    float screen_size[2];
    unsigned long packet;
    int columns, rows, i, j;
    float cell_pos[2];
    float scroll, alpha_num, alpha_den;
    int color;
    int tex_u, tex_v;

    screen_size[0] = IntToFloat(g_screen_width.half_width);
    screen_size[1] = IntToFloat(g_screen_width.half_height);
    packet = GetEffectTextureDescriptor(0x1E);
    columns = g_screen_width.width / 32 + 1;
    rows = g_screen_width.height / 32 + 1;

    for (i = 0; i < columns; i++) {
        int *scroll_ptr = g_tile_grid_scroll;
        for (j = 0; j < rows; j++) {
            cell_pos[0] = (float)(i * 32);
            cell_pos[1] = (float)(j * 32);
            scroll = (float)*scroll_ptr;
            alpha_num = IntToFloat(vars->unk_140);
            alpha_den = IntToFloat(0x4B);
            color = (FloatToInt(alpha_num * 127.5f / alpha_den) << 24) + 0xFF7F7F;
            tex_u = math_random_int_below(0x20);
            tex_v = math_random_int_below(0x20);
            DrawTexturedQuad(FloatToInt(cell_pos[0] - scroll), FloatToInt(cell_pos[1] - scroll), 0x20, 0x20, tex_u, tex_v, 0x20, 0x20, color, packet);
        }
    }
}
