#include "common.h"
#include "structs/collision.h"
#include "pvars/homing_helper.h"
#include "pvars/feltzin_enemy_a.h"
#include "pvars/feltzin_enemy_b.h"
#include "pvars/feltzin_enemy_c.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingShotVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingShotVars;

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_bouncing_shot_model_id __attribute__((sda));
extern int g_ripple_l05_x __attribute__((sda)), g_ripple_l05_y __attribute__((sda));
extern WeaponRow g_weapon_l05_table[];

typedef struct { float v[4]; } RibbonVector __attribute__((aligned(16)));

/* Quadword copies, the spelling that reaches lq/sq. */


extern void func_3066A0(char *dst, char *src, float value);

extern void func_306AD8(char *dst, char *src, char *object);


extern char *feltzin_helper_create(char *a0, int a1);


extern int func_32E728(char *object, int flag, int *mode, char *out);


extern void SpawnSpaceProjectile(char *object, int a1, int a2, float f0, int a3, float f1, float f2, float f3, int a8, int a9, int a10);


extern void donor_transform_copy(char *object);

extern int func_379860(char *object);


extern void blast_call_helper_no_args(void);

extern char g_beam_owned_records[];

/* sda: one absolute `lw` macro load at -G0, as in retail. */
extern char *g_feltzin_target_mobys __attribute__((sda));

extern void beam_fire_burst(char *object);

extern void beam_clear_record_owners(void);
extern void feltzin_enemy_init_with_helpers(Moby *obj);
extern void feltzin_enemy_fire_shot(Moby *object);
extern void tail_trail_spawn_marks_b(char *object);
extern void beam_update_records(char *obj);
extern void heavy_lancer_update(void);

/* The fields of the record moby_get_motion_data returns that feltzin_enemy_b_update uses; +0x120 is the
   target moby (its position is at +0x10), +0x11C says one is set. */
typedef struct {
    char pad0[0x104];
    int x104, x108, pad10C, mode, pad114, pad118;
    int has_target;
    char *target;
} Target05;

extern void tail_trail_spawn_burst(char *object);
extern void feltzin_enemy_init_position(Moby *obj);
extern void feltzin_enemy_fire_burst_shot(Moby *object);
extern void tail_trail_spawn_marks_a(char *obj);

extern void feltzin_enemy_init_position_fast(Moby *obj);


extern char g_collision_l05_result[];

extern char g_camera_l05_state[];

extern char g_beam_records[];

extern int g_feltzin_challenge_state[];

extern char *g_feltzin_enemy_table __attribute__((sda));


typedef struct {
    char pad[0x30];
    int mode, timer;
    char gap[0xC];
    short count;
    char gap2[0x146];
    char *objects[3];
} Scene05;
extern Scene05 g_scene_objects;
extern char g_scene_spawn_entries[];
extern int g_current_map_index __attribute__((sda));

/* Level setup pass: tweaks flags on a few scenery objects and, in the intro cutscene, spawns sparks around a target object. */
void feltzin_init_scene_objects(void)
{
    float pos[4] __attribute__((aligned(16)));
    union {
        float matrix[12];
        struct { float dest[4], delta[4]; } vectors;
    } scratch __attribute__((aligned(16)));
    int i;
    Moby *obj;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_objects.count; i++) {
        Moby *current = g_scene_objects.objects[i];
        if (current && current->oclass == 0xE29 /* moby class 3625 */)
            current->flags |= 0x800;
        if (current->oclass == 0xD54 /* moby class 3412 */) UpdateEquipmentPieces(current);
        if (current && current->oclass == MOBY_CLASS_TV_SCREENS) {
            char *state = current->pvars;
            if (state) math_store_angle_update_result(current, state + 0xC, 0x80AAAAD2, 0x80396464, 0.06108653545379639f);
        }
    }
    if (g_current_map_index != 5 || g_scene_objects.mode) return;
    obj = g_scene_objects.objects[2];
    if (g_scene_objects.timer == 0x62) {
        vec_fast_to_int_helper(obj->cur_frame_data + 0x10, (char *)scratch.matrix);
        quaternion_to_rotation_basis((char *)scratch.matrix, obj->rot_rows);
        moby_compute_local_point(obj, (char *)pos, 4.0f, 3.0f, 5.0f);
        part_spawn_shockwave_burst((char *)pos, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
        moby_compute_local_point(obj, (char *)pos, 9.0f, 4.0f, 4.0f);
        part_spawn_shockwave_burst((char *)pos, 35, 50, 30, 30, 30, 50, 1, 1, 1, 1, 1.0f);
    }
    if ((unsigned int)(g_scene_objects.timer - 0x29) < 0x72 && !math_random_int_below(4)) {
        float sign = 1.0f;
        float *entry;
        if (math_random_int_below(2)) sign = -1.0f;
        entry = (float *)(g_scene_spawn_entries + math_random_int_below(3) * 32);
        moby_compute_local_point(obj, (char *)pos, entry[0], entry[1], entry[2]);
        moby_compute_local_point(obj, (char *)scratch.vectors.dest, entry[4], entry[5], entry[6]);
        scratch.vectors.dest[0] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[1] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[2] += math_random_signed_float_range(0.5f, 1.5f);
        FastVecSub((char *)scratch.vectors.delta, (char *)scratch.vectors.dest, (char *)pos);
        vec_scale_to_length((char *)scratch.vectors.delta, (char *)scratch.vectors.delta, 1.1666667461395264f);
        moby_spawn_shot_effect(obj, (char *)pos, (char *)scratch.vectors.delta, 0x46BE20, 0x327814, 1, 0, 1, sign);
    }
}

/* Moves a bouncing shot, checks what it hits, and either pops with a spray of bits or bounces off the surface. */
void bouncing_l05_shot_update(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    BouncingShotVars *vars = obj->pvars;
    char *position = obj->position;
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
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_l05_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_l05_x, g_ripple_l05_y, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = ((CollisionHit *)g_collision_l05_result)->point.f[2];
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
            CollisionHit *collision = ((CollisionHit *)g_collision_l05_result);
            Moby *model;
            Moby *hit;
            hit = collision->moby;
            if (hit) {
                CollisionHit *reread;
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer <= 0x121) {
                    reread = ((CollisionHit *)g_collision_l05_result);
                    model = reread->moby;
                    if (((int)model->update) != g_bouncing_shot_model_id || model->oclass == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &reread->point);
                        reflect_vector(&frame.velocity, vars, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &collision->point);
                    reflect_vector(&frame.velocity, vars, &collision->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (obj->command) {
        effect_slot_free(vars->unk_1C);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* Moves a bouncing shot, checks what it hits, and bounces it off the surface or explodes it once it has bounced enough. */
void bouncing_shot_update_with_limit(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BouncingShotVars *vars = obj->pvars;
    char *position = obj->position;
    Moby *hit;
    CollisionHit *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_l05_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = ((CollisionHit *)g_collision_l05_result);
        hit = collision->moby;
        if (hit) {
            CollisionHit *reread;
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer < 0x122) {
                reread = ((CollisionHit *)g_collision_l05_result);
                model = reread->moby;
                if (((int)model->update) != g_bouncing_shot_model_id || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            collision = ((CollisionHit *)g_collision_l05_result);
            if (collision->surface > 0) {
                obj->command = 1;
                qcopy(position, &collision->point);
                reflect_vector(&frame.velocity, vars, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (obj->command) {
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}

/* Per-frame update. On the first frame it initializes the object; afterwards it points the record
   at moby state+0x260, renews the g_sound_state slot in state+0x270 near that target at random and the
   one in state+0x26C when the object no longer owns it. */
void feltzin_enemy_a_update(Moby *object)
{
    FeltzinEnemyAVars *state = object->pvars;
    Target05 *info;
    VoicePoolRow *rec;
    VoicePoolRow *rec2;
    char buf[0x10];

    if (object->state == 0) {
        object->update_dist = 0xFF;
        if (func_379860(object) == 0)
            return;
        feltzin_enemy_init_position(object);
        vec_clear_128(buf);
        if (state->is_leaving != 0)
            level_append_object(object, 0, 0, 0);
        return;
    }
    info = (Target05 *)moby_get_motion_data(object);
    if (info->mode == 0)
        return;
    {
        int one = 1;

        moby_update_movement_state(object);
        moby_process_collision_hit(object, 0, 0, 0);
        moby_check_player_in_view_and_range(object, one, 32.0f);
        if (info->mode == one) {
            if (state->target != -1) {
                info->has_target = 1;
                info->target = g_feltzin_target_mobys + state->target * 256;
                if (fast_vec_dist(info->target + 0x10, object->position) < 10.0f) {
                    rec2 = VOICE_ROW(state->sound_270);
                    if ((char *)rec2->voice.moby != object ||
                        rec2->voice.state == VOICE_FREE) {
                        if (math_random_int_below(0x190) == 0)
                            state->sound_270 =
                                snd_play_from_class_bank(0xE, 0, object, 0xFBF);
                    }
                }
            }
            if (info->x104 != 0)
                feltzin_enemy_fire_burst_shot(object);
            if (moby_can_take_next_step(object) != 0)
                moby_start_movement_state(object);
            fast_dec_word_timer(&state->delay);
            tail_trail_spawn_marks_a(object);
        }
    }
    rec = VOICE_ROW(state->sound_26C);
    if ((char *)rec->voice.moby != object || rec->voice.state == VOICE_FREE)
        state->sound_26C = snd_play_from_class_bank(0, 6, object, 0xF73);
}

/* Sets up a new enemy: starts it at a random spot around its spawn point and resets its timers. */
void feltzin_enemy_init_position(Moby *obj)
{
    FeltzinEnemyAVars *state = obj->pvars;
    char *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | 0x100;
    *(int *)(moby_get_motion_data(obj) + 0x148) = 0x14;
    moby_init_spawned_sub_object(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    state->sound_26C = -1;
    state->sound_270 = -1;
    state->info.health = 20.0f;
    state->delay = 0;
    obj->scale = 0.02f;
    radius = math_random_float_range(0.0f, *(float *)table);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table + 0x30, obj->position);
}

/* Runs the object's pending effect when three guards clear, then marks the run. */
void feltzin_enemy_fire_burst_shot(Moby *object)
{
    FeltzinEnemyAVars *state = object->pvars;
    char *info;

    info = moby_get_motion_data(object);
    if (info == 0)
        return;
    if (*(int *)(info + 0x120) == 0)
        return;
    if (state->delay != 0)
        return;
    if (object->state == 1)
        SpawnSpaceProjectile(object, 0x60800000, 1, 0.75f, 0, 5.0f, 1.0f, 1.0f, 0, -1, 0);
    state->delay = 0x14;
}

/* Per-frame update. On the first frame it initializes the object and, if state+0x264 is set,
   clears the owners of the 128 interpolation records; afterwards it creates the two
   feltzin_helper_create children once, points the record at moby state+0x260, and renews the
   g_sound_state slot in state+0x274 when the object no longer owns it. */
void feltzin_enemy_b_update(Moby *object)
{
    FeltzinEnemyBVars *state = object->pvars;
    Target05 *r;
    VoicePoolRow *rec;
    char buf[0x10];

    if (object->state == 0) {
        object->update_dist = 0xFF;
        if (func_379860(object) == 0)
            return;
        feltzin_enemy_init_with_helpers(object);
        vec_clear_128(buf);
        if (state->is_leaving != 0) {
            char *base;
            int *p;
            int i;

            level_append_object(object, (int)beam_clear_record_owners, 0, 0);
            base = g_beam_records;
            p = (int *)(base + 0x27F0);
            i = 0x7F;
            do {
                *p = 0;
                p -= 0x14;
                i--;
            } while (i >= 0);
        }
        return;
    }
    r = (Target05 *)moby_get_motion_data(object);
    if (r->mode == 0)
        return;
    if (state->left_engine == 0 && state->right_engine == 0) {
        state->left_engine = (int)feltzin_helper_create(object, 0);
        state->right_engine = (int)feltzin_helper_create(object, 1);
        *(float *)(state->left_engine + 0x2C) = object->scale;
        *(float *)(state->right_engine + 0x2C) = object->scale;
    }
    {
        int one = 1;

        moby_update_movement_state(object);
        moby_process_collision_hit(object, 0, 0, 0);
        moby_check_player_in_view_and_range(object, one, 32.0f);
        if (r->mode == one) {
            if (state->target != -1) {
                r->has_target = 1;
                r->target = g_feltzin_target_mobys + state->target * 256;
            }
            if (r->x108 != 0 && r->x104 != 0)
                feltzin_enemy_fire_shot(object);
            if (moby_can_take_next_step(object) != 0)
                moby_start_movement_state(object);
            fast_dec_word_timer(&state->delay);
            tail_trail_spawn_marks_b(object);
        }
    }
    rec = VOICE_ROW(state->sound);
    if ((char *)rec->voice.moby != object || rec->voice.state == VOICE_FREE)
        state->sound = snd_play_from_class_bank(1, 6, object, 0xF76);
    beam_update_records(object);
    gfx_add_draw_callback_third(heavy_lancer_update, object);
}

/* Clears one int field of each of 128 strided records. */
void beam_clear_record_owners(void)
{
    char *base = g_beam_records;
    int *p = (int *)(base + 0x27F0);
    int i = 0x7F;

    do {
        *p = 0;
        p -= 0x14;
        i--;
    } while (i >= 0);
}

/* Sets up a new enemy: starts it at a random spot around its spawn point and creates its two helper objects when needed. */
void feltzin_enemy_init_with_helpers(Moby *obj)
{
    FeltzinEnemyBVars *state = obj->pvars;
    char *info;
    char *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | 0x100;
    info = moby_get_motion_data(obj);
    *(int *)(info + 0x148) = 5;
    moby_init_spawned_sub_object(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    state->sound = -1;
    state->info.health = 5.0f;
    state->delay = 0;
    radius = math_random_float_range(0.0f, *(float *)table);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table + 0x30, obj->position);
    if (*(int *)(info + 0x110) == 1) {
        state->left_engine = feltzin_helper_create(obj, 0);
        state->right_engine = feltzin_helper_create(obj, 1);
    } else {
        state->left_engine = 0;
        state->right_engine = 0;
    }
    obj->scale = 0.02f;
}

/* Clears one of two state words on the object's sub-record, by mode. */
void feltzin_helper_clear_slot(Moby *object, int mode)
{
    int state = (int)object->pvars;

    switch (mode) {
    case 0:
        *(int *)(state + 0x26C) = 0;
        break;
    case 1:
        *(int *)(state + 0x270) = 0;
        break;
    }
}

/* Spawns the object's effect after three guards, then runs the follow-up by kind. */
void feltzin_enemy_fire_shot(Moby *object)
{
    FeltzinEnemyBVars *state = object->pvars;
    char *info;

    info = moby_get_motion_data(object);
    if (info == 0)
        return;
    if (*(int *)(info + 0x120) == 0)
        return;
    if (state->delay != 0)
        return;
    SpawnSpaceProjectile(object, 0x60408020, 1, 0.75f, 0, 5.0f, 1.0f, 1.0f, 0, -1, 0);
    if (math_random_int_below(3) != 0)
        snd_play_from_class_bank(0, 0, object, 0xF76);
    state->delay = 0xF;
}

/* beam_update_records lives in its own compiler-profile unit. */

/* Creates a helper object attached to an owner, on the left or right side, and returns it. */
char *feltzin_helper_create(char *owner, int side)
{
    Moby *child = CreateMoby(0xF81 /* moby class 3969 */);

    if (child != 0) {
        HomingHelperVars *child_vars = child->pvars;

        child->update_dist = 0xFF;
        child->draw_dist = 0x1FF;
        child->flags = child->flags | MOBY_OWN_MATRIX;
        child->state = 0;
        child_vars->target_slot = owner;
        child_vars->mode = side;
        vec_clear_128(child_vars->drift);
        vec_clear_128(child_vars->velocity);
        donor_transform_copy(child);
        refresh_moby_spatial_bounds(child);
    }
    return child;
}

/* Builds the sub-record's three planes and blends them onto the object's transform. */

/* Blends the sub-record into the object's transform once three guards clear. */
void feltzin_helper_check_hit_attach(Moby *object, char *arg1)
{
    HomingHelperVars *sub = object->pvars;
    char buf[16];
    char buf2[16];
    char *r;
    char *base;
    int value;

    r = moby_get_motion_data(sub->target_slot);
    moby_transform_joint_to_world(object, 0, buf);
    FastVecSub(buf2, buf, object->position);
    if (CollLine(arg1, buf, 0, object, 0) == 0)
        return;
    base = g_collision_l05_result;
    value = *(int *)(base + 0x18);
    if (value == 0)
        return;
    if (value != *(int *)(r + 0x120))
        return;
    FastVecAdd(object->position, buf2, base + 0x20);
    hero_apply_damage(2.0f);
    {
        char *state = g_camera_l05_state;

        *(float *)(state + 0x160) = 0.05f;
        *(int *)(state + 0x168) = 0x1E;
        *(int *)(state + 0x16C) = 0;
    }
    object->state = 4;
}

/* Checks whether the object was hit and, if so, switches it to its end state. */
int feltzin_helper_end_if_hit(Moby *object)
{
    int hit = moby_get_hit(object, (char *)0x230000, 0);

    object->hit_slot = MOBY_NO_HIT;
    if (hit != 0)
        object->state = 4;
}

/* Per-frame update. On the first frame it initializes the object and, if state+0x264 is set, clears
   the owners of the 128 interpolation records; afterwards it points the record at moby state+0x260
   and runs tail_trail_spawn_burst unless fast_bsphere_check returns -1 for the object's position. */
void feltzin_enemy_c_update(Moby *object)
{
    FeltzinEnemyCVars *state = object->pvars;
    Target05 *r;
    Vec4 buf;

    if (object->state == 0) {
        object->update_dist = 0xFF;
        if (func_379860(object) == 0)
            return;
        feltzin_enemy_init_position_fast(object);
        anim_start_blended(object, 1, 0, 0);
        vec_clear_128((char *)&buf);
        object->anim_speed = math_random_float_range(0.9f, 1.1f);
        if (state->is_leaving != 0) {
            char *base;
            int *p;
            int i;

            level_append_object(object, 0, 0, 0);
            base = g_beam_owned_records;
            p = (int *)(base + 0x27F0);
            i = 0x7F;
            do {
                *p = 0;
                p -= 0x14;
                i--;
            } while (i >= 0);
        }
        return;
    }
    r = (Target05 *)moby_get_motion_data(object);
    if (r->mode == 0)
        return;
    {
        int one = 1;

        moby_update_movement_state(object);
        moby_process_collision_hit(object, 0, 0, 0);
        moby_check_player_in_view_and_range(object, one, 64.0f);
        if (r->mode == one) {
            if (state->target != -1) {
                r->has_target = 1;
                r->target = g_feltzin_target_mobys + state->target * 256;
            }
            if (r->x108 != 0 && r->x104 != 0)
                beam_fire_burst(object);
            if (moby_can_take_next_step(object) != 0)
                moby_start_movement_state(object);
            fast_dec_word_timer(&state->delay);
            qcopy(&buf, object->position);
            buf.f[3] = object->bsphere[3] * 0.00097656f;
            if (fast_bsphere_check((char *)&buf, 100.0f) != -1)
                tail_trail_spawn_burst(object);
        }
    }
    gfx_add_draw_callback_third(blast_call_helper_no_args, object);
}

/* Sets up a new enemy: starts it at a random spot around its spawn point and resets its timers. */
void feltzin_enemy_init_position_fast(Moby *obj)
{
    FeltzinEnemyCVars *state = obj->pvars;
    char *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | 0x100;
    *(int *)(moby_get_motion_data(obj) + 0x148) = 5;
    moby_init_spawned_sub_object(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    state->delay = 0;
    state->info.health = 5.0f;
    obj->scale = 0.08f;
    radius = math_random_float_range(0.0f, *(float *)table);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table + 0x30, obj->position);
}

/* shared native body of family 5a97ab89858c */
/* Fills a record with a default square of four corner points and clears the rest of it. */
void quad_record_init_default(WorldQuad *record)
{
    record->clamp = 0;
    record->corners[0][2] = -1.0f;
    record->corners[1][2] = 1.0f;
    record->corners[2][2] = -1.0f;
    record->corners[3][2] = 1.0f;
    record->corners[0][1] = -1.0f;
    record->corners[2][1] = 1.0f;
    record->corners[3][1] = 1.0f;
    record->corners[0][0] = 0.0f;
    record->corners[1][0] = 0.0f;
    record->corners[2][0] = 0.0f;
    record->corners[3][0] = 0.0f;
    record->corners[0][3] = 1.0f;
    record->corners[1][3] = 1.0f;
    record->corners[2][3] = 1.0f;
    record->tex1 = TEX1_SMOOTH;
    record->corners[1][1] = -1.0f;
    record->corners[3][3] = 1.0f;
}
