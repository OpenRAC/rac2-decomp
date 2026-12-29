#include "common.h"
#include "moby_classes.h"
#include "structs/moby_blocks.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/hero.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_flying_model_id __attribute__((sda));
extern int g_ripple_surfaces_l03 __attribute__((sda)), g_ripple_surface_count_l03 __attribute__((sda));
extern CollisionHit g_collision_hit_l03;
extern WeaponRow g_weapon_table_l03[];
extern char *moby_spawn_scaled_effect(void *, float);

extern ScenePlaybackState g_scene_playback_state_l03;
extern s32 g_current_map_index __attribute__((sda));
extern f32 g_object_scale SDATA(D_L03_001A9420);
extern s32 g_object_timer SDATA(D_L03_001A9424);
/* Four rows of three quadwords, filled from twelve joints of one object. */
extern VecQuad g_joint_world_matrices[][3];

/* Solve the forward collision time for each of the resident movement modes. */
float hero_find_collision_time_l03(float time, float acceleration, float height)
{
    float end[4], direction[4], curve[4], start[4];
    float root0a, root0b, root1a, root1b, root2a, root2b;
    float speed, position;
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN: {
        float half;
        if (height < 0.0f) {
            HeroMotion *pos = &g_hero.motion;
            FastVecScale(end, g_hero.motion.velocity, time);
            end[2] -= (time * time + time) * (acceleration * 0.5f);
            FastVecAdd(end, end, pos);
            vec_copy(direction, &g_hero.motion);
            coll_push_vector_from_negative_axes(direction, end);
            qcopy(direction, pos);
            if (CollLine(direction, end, 0xD22, 0, 0)) {
                if (cam_get_view_space_angle(g_collision_hit_l03.normal.i) <= DEG(50))
                    height = g_collision_hit_l03.point.f[2];
            }
        }
        if (height > 0.0f) {
            half = acceleration * -0.5f;
            if (math_solve_quadratic(&root0a, &root0b, half,
                    g_hero.motion.velocity[2] - half,
                    g_hero.motion.pos[2] - height) > 0
                    && root0a > 0.0f)
                return root0a;
        }
        break;
    } case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL: {
        float half;
        char *velocity;
        char *pos;
        qcopy(direction, g_hero.ground_normal);
        velocity = g_hero.motion.velocity;
        vec_scale_to_length(direction, direction, acceleration);
        pos = &g_hero.motion;
        FastVecScale(direction, direction, -1.0f);
        FastVecScale(end, velocity, time);
        FastVecScale(curve, direction, (time * time + time) * (acceleration * 0.5f));
        FastVecAdd(end, curve, end);
        FastVecAdd(end, pos, end);
        vec_copy(start, (pos));
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0xD22, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height(g_collision_hit_l03.point.i);
            if (math_solve_quadratic(&root1a, &root1b, half, speed, position) > 0
                    && root1a > 0.0f)
                return root1a;
        }
        break;
    } case HERO_GRAVITY_TOWARD_REFERENCE_POINT: {
        float half;
        char *velocity = g_hero.motion.velocity;
        char *pos = &g_hero.motion;
        curve[2] = 100.0f;
        curve[1] = 100.0f;
        curve[0] = 100.0f;
        FastVecSub(direction, pos, curve);
        vec_scale_to_length(direction, direction, acceleration);
        FastVecScale(direction, direction, -1.0f);
        FastVecScale(end, velocity, time);
        FastVecScale(curve, direction, (time * time + time) * (acceleration * 0.5f));
        FastVecAdd(end, curve, end);
        FastVecAdd(end, pos, end);
        vec_copy(start, (pos));
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0xD22, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height(g_collision_hit_l03.point.i);
            if (math_solve_quadratic(&root2a, &root2b, half, speed, position) > 0
                    && root2a > 0.0f)
                return root2a;
        }
        break;
    } }
    return time;
}

/* Runs every frame in the Endako level. It marks and updates certain objects in the level list and moves the end-of-level scene along step by step. */
void level_update_objects(void)
{
    Moby *object;
    s32 i;
    VecQuad a, b;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l03.count; i++) {
        object = g_scene_playback_state_l03.objects[i];
        if (object != 0 && object->oclass == MOBY_CLASS_SCENE_ACTOR)
            object->flags |= 0x800;
        if (object->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(object);
        if (object != 0 && object->oclass == MOBY_CLASS_TV_SCREENS) {
            u8 *vars = object->pvars;
            if (vars != 0)
                moby_pulse_glow(object, vars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
        }
    }
    if (g_current_map_index != LEVEL_ENDAKO)
        return;
    if ((u32)g_scene_playback_state_l03.selected < 3) {
        Moby *main_object = g_scene_playback_state_l03.objects[1];
        main_object->scale = main_object->pclass->scale * g_object_scale;
    }
    if ((u32)g_scene_playback_state_l03.selected == 6)
        EmitScaledObjectParticles(g_scene_playback_state_l03.objects[1]);
    if ((u32)g_scene_playback_state_l03.selected == 8)
        EmitScaledObjectParticles(g_scene_playback_state_l03.objects[3]);
    if ((u32)g_scene_playback_state_l03.selected == 7 && g_scene_playback_state_l03.frame == 0x424) {
        u8 *target;
        s32 row, col, k;

        g_object_timer = g_scene_playback_state_l03.frame;
        target = g_scene_playback_state_l03.objects[2];
        for (row = 0; row < 4; row++)
            for (col = 0; col < 3; col++)
                moby_transform_joint_to_world(target, row * 3 + col, &g_joint_world_matrices[row][col]);
        for (k = 0; k < 4; k++) {
            VecQuad (*rows)[3] = g_joint_world_matrices;
            qcopy(&a, rows[k]);
            qcopy(&b, &rows[k][1]);
            qcopy(&a, rows[k]);
            qcopy(&b, &rows[k][2]);
        }
    }
}

extern u8 *g_menu_active_entries_l03;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u8 pad_12[0x12];
    /* 0x24 */ s16 unk_24;
} LevelCountActiveEntriesEntry;

/* Counts the entries in the level list that are type 1 and not yet switched off. Returns 1 when there is no list. */
s32 level_count_active_entries(void)
{
    u8 *list = g_menu_active_entries_l03;
    u8 *entry;
    s32 count = 0;

    if (list == 0)
        return 1;
    entry = list;
    while (*(s16 *)entry != 0) {
        if (((LevelCountActiveEntriesEntry *)entry)->unk_24 == 1) {
            if ((((LevelCountActiveEntriesEntry *)entry)->unk_10 & 2) == 0)
                count++;
        }
        entry += 0x28;
    }
    return count;
}

extern MoveController *moby_get_move_controller(char *a0);
/* The callee's parameters are listed in the order the retail code sets the
   registers up in: int, int, float, int, float, float. */
extern int moby_move_to_target_temp_limits(char *a0, char *a1, float f12, char *a2, float f13, float f14);

/* Works out which way an enemy should turn toward its target, adding a sideways sway that flips direction every so often. */
int enemy_aim_toward_target(Moby *self, float *target, char *third, float amount, float max_speed, float acceleration)
{
    MoveController *data = moby_get_move_controller(self);
    float angle;

    if (data == 0)
        return 8;
    angle = fast_arc_tan(target[0] - self->position[0],
                         target[1] - self->position[1]);
    angle = FastAddRotations(angle, amount);
    if (data->weave_angle != 0.0f) {
        angle = FastAddRotations(angle, data->weave_angle);
        if (FastDecTimer(&data->weave_timer)) {
            data->weave_angle = -data->weave_angle;
            data->weave_timer = math_random_int_range(data->weave_min_frames, data->weave_max_frames);
        }
    }
    return moby_move_to_target_temp_limits(self, target, angle, third, max_speed, acceleration);
}

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l03(Moby *obj) {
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
        (&g_weapon_table_l03[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_surfaces_l03, g_ripple_surface_count_l03, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->flight = 1;
            vec_clear_128(ctx->velocity);
            ctx->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l03.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l03 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l03.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left <= 0x121) {
                    model = g_collision_hit_l03.moby;
                    if (((int)model->update) != g_flying_model_id || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        obj->command = 1;
                        qcopy(obj->position, g_collision_hit_l03.point.i);
                        reflect_vector(&frame.velocity, ctx->velocity, g_collision_hit_l03.normal.i);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, g_collision_hit_l03.normal.i, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l03.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, g_collision_hit_l03.point.i);
                    reflect_vector(&frame.velocity, ctx->velocity, g_collision_hit_l03.normal.i);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, g_collision_hit_l03.normal.i, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->time_left)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, ctx->velocity);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect_slot);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l03(Moby *obj) {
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
    frame.packet.damage = (&g_weapon_table_l03[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->flight++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l03.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left < 0x122) {
                model = g_collision_hit_l03.moby;
                if (((int)model->update) != g_flying_model_id || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    obj->command = 1;
                    {
                        void *source = g_collision_hit_l03.point.i;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx->velocity, g_collision_hit_l03.normal.i);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, g_collision_hit_l03.normal.i, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l03.surface > 0) {
                obj->command = 1;
                qcopy(position, g_collision_hit_l03.point.i);
                reflect_vector(&frame.velocity, ctx->velocity, g_collision_hit_l03.normal.i);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, g_collision_hit_l03.normal.i, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->time_left)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, ctx->velocity);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect_slot);
        if (ctx->flight < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}
