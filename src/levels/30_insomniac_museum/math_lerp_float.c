#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "enums/level.h"
#include "structs/collision.h"
#include "pvars/museum_exhibit_selector.h"
#include "pvars/museum_trigger.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum_info.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/text.h"
#include "game/save.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shot_model_id_l30 __attribute__((sda));
extern int g_ripple_surfaces_l30 __attribute__((sda)), g_ripple_surface_count_l30 __attribute__((sda));
extern CollisionHit g_collision_hit_l30;
extern WeaponRow g_weapon_table_l30[];

extern char g_museum_water_grids[];
extern char g_museum_water_grid_points[];

extern char g_museum_entry_vec[];
extern Vec4 g_camera_eye_alt3;
extern char g_museum_exhibit_models[];

typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    float w;
} Vec6;

/* Blends smoothly between two numbers; the third number says how far along to go, from 0 to 1. */
float math_lerp_float_l30(float from, float to, float blend) {
    return from * (1.0f - blend) + to * blend;
}

/* Clears the 0x1B00-byte block and lays a 24-by-24 grid of two-float cells over the table at
   0x235560: every cell's first float comes from its row index and its second from its column,
   both on a one-sixth step starting at -2. */
/* Sets up the museum water surface: it clears the heights and lays out the 24 by 24 points of the water grid. */
void museum_water_init_grid(void) {
    int i;
    int j;

    memset(g_museum_water_grids, 0, 0x1B00);
    for (i = 0; i < 24; i++) {
        Vec2f *row = (Vec2f *)(g_museum_water_grid_points + i * 0xC0);

        for (j = 0; j < 24; j++) {
            row[j].x = i * (1.0f / 6.0f) + -2.0f;
            row[j].y = j * (1.0f / 6.0f) + -2.0f;
        }
    }
}

/* museum_water_step_shape needs the -g8 sibling: it reaches its globals through $gp.
   Its C is in nonmatching/levels/ for now. */

/* Updates a museum trigger object (moby class 4839). It starts up, then watches a value and switches between its two waiting states as the value turns on and off. */
void museum_trigger_update(Moby *obj) {
    MuseumTriggerVars *vars = obj->pvars;

    switch (obj->state) {
    case 0:
        if (vars->index == -1) {
            DeleteMoby(obj);
        } else {
            moby_set_state(obj, 1, -1);
        }
        break;
    case 1:
        if (coll_point_inside_region(&g_camera_eye_alt3, vars->index) != 0) {
            g_hero.item_use_locked = 1;
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (coll_point_inside_region(&g_camera_eye_alt3, vars->index) != 0) {
            g_hero.item_use_locked = 1;
        } else {
            g_hero.item_use_locked = 0;
            moby_set_state(obj, 1, -1);
        }
        break;
    }
}

/* Walks the context's 27-word handle table and adopts the first live one the shared probe
   accepts, stamping its index at +0x144 and the handle at +0x140; -1 when none is live. */
/* Looks through the object's list of entries for the first one that is still active and remembers it. */
int museum_find_active_exhibit_entry(Moby *obj) {
    MuseumExhibitSelectorVars *vars = obj->pvars;
    int i;

    for (i = 0; i < 27; i++) {
        int handle = *(int *)((char *)vars + i * 4);

        if (handle != -1 && IsPointInCuboid(g_hero.motion.pos, handle) != 0) {
            vars->cuboid_index = *(int *)((char *)vars + i * 4);
            vars->slot = i;
            return *(int *)((char *)vars + i * 4);
        }
    }
    return -1;
}

/* Draws the currently picked entry on the screen with a fixed color. */
void museum_draw_selected_exhibit_entry(Moby *obj) {
    MuseumExhibitSelectorVars *vars = obj->pvars;
    Vec6 buf;
    int model;

    g_hero.move_lock_timer = 5;
    g_hero.item_use_locked = 1;
    buf = *(Vec6 *)g_museum_entry_vec;
    model = GetLocalizedString(*(int *)(g_museum_exhibit_models + vars->slot * 4));
    level_forward_draw_args(&buf, 0x80F0F0F0, model, 1, 0, -1, 0, 0, 0, 0);
}

/* Starts the countdown for the picked entry if nothing else is running; returns 1 if it did, 0 if not. */
int museum_start_exhibit_entry_timer(Moby *obj) {
    MuseumExhibitSelectorVars *vars = obj->pvars;
    int idx;

    if (g_music_state.secondary.handle == 0 && g_music_state.queued_secondary_track == -1) {
        char *entry;

        idx = vars->slot;
        if (idx != -1) {
            entry = (char *)vars + idx * 4;
            g_music_state.queued_secondary_track = (*(int *)(entry + 0x70) & 0x3FFF) + 0xBB8;
            g_music_state.queued_volume = 0;
            return 1;
        }
    }
    return 0;
}

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l30(Moby *obj) {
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
        (&g_weapon_table_l30[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_surfaces_l30, g_ripple_surface_count_l30, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->flight = 1;
            vec_clear_128(ctx->velocity);
            ctx->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l30.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l30 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l30.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left <= 0x121) {
                    model = g_collision_hit_l30.moby;
                    if (((int)model->update) != g_shot_model_id_l30 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l30.point);
                        reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l30.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l30.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l30.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l30.point);
                    reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l30.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l30.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->time_left)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, ctx->velocity);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect_slot);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l30(Moby *obj) {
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
    frame.packet.damage = (&g_weapon_table_l30[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->flight++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l30.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left < 0x122) {
                model = g_collision_hit_l30.moby;
                if (((int)model->update) != g_shot_model_id_l30 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l30.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l30.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l30.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l30.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l30.point);
                reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l30.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l30.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->time_left)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, ctx->velocity);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect_slot);
        if (ctx->flight < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}

/* Reads the player's stick and button input into four numbers, keeping the stick values between -1 and 1. */
void hover_read_inputs_basic(float *stick_x, float *stick_y, float *stick_z, float *button) {
    *stick_x = -g_hero.stick_x;
    *stick_z = -g_hero.stick_y;
    *stick_y = math_ease_out_quad(g_pad_state.analog[10]) - math_ease_out_quad(g_pad_state.analog[9]);
    *button = g_pad_state.analog[11];
    if (*stick_x > 1.0f) {
        *stick_x = 1.0f;
    } else if (*stick_x < -1.0f) {
        *stick_x = -1.0f;
    }
    if (*stick_y > 1.0f) {
        *stick_y = 1.0f;
    } else if (*stick_y < -1.0f) {
        *stick_y = -1.0f;
    }
}

/* Moves a museum info stand to its next state and plays the matching animation and sound. */
void museum_info_stand_advance_state(Moby *obj) {
    MuseumInfoVars *vars = obj->pvars;

    if (obj->state == 1) {
        if (obj->next_seq != 1) {
            anim_start_blended(obj, 1, 0, 5);
        }
        obj->state = 2;
    } else {
        if (obj->next_seq != 2) {
            anim_start_blended(obj, 2, 0, 5);
        }
        obj->state = 5;
        if (vars->camera != -1) {
            cam_reset_entry(vars->camera);
        }
    }
}

/* gfx_draw_two_glow_sprites_l30 needs the -g8 sibling too; its C is in nonmatching/levels/. */

extern int g_current_map_index MACRO_ADDR;

/* Reads the player's controls for the hover vehicle into six numbers, keeping the stick values between -1 and 1. */
void hover_read_inputs_full(float *stick_x, float *stick_y, float *stick_z, float *button_a, float *strafe, float *button_b) {
    int mode;

    *stick_x = -g_hero.stick_x;
    *stick_z = -g_hero.stick_y;
    *stick_y = math_ease_out_quad(g_pad_state.analog[10]) - math_ease_out_quad(g_pad_state.analog[9]);
    mode = g_current_map_index;
    if (mode == LEVEL_TABORA || mode == LEVEL_SNIVELAK || mode == 0x15 || mode == LEVEL_INSOMNIAC_MUSEUM) {
        *button_a = g_pad_state.analog[11];
        *button_b = 0.0f;
    } else {
        *button_b = g_pad_state.analog[11];
        *button_a = 0.0f;
    }
    *strafe = math_ease_out_quad(g_pad_state.analog[14]) - math_ease_out_quad(g_pad_state.analog[15]);
    if (*stick_x > 1.0f) {
        *stick_x = 1.0f;
    } else if (*stick_x < -1.0f) {
        *stick_x = -1.0f;
    }
    if (*stick_y > 1.0f) {
        *stick_y = 1.0f;
    } else if (*stick_y < -1.0f) {
        *stick_y = -1.0f;
    }
    if (*strafe > 1.0f) {
        *strafe = 1.0f;
    } else if (*strafe < -1.0f) {
        *strafe = -1.0f;
    }
}
