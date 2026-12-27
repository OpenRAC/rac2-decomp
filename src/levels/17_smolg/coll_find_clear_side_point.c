#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "structs/particle.h"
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
#include "game/collision.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/animation.h"
#include "globals/cutscene_state_data.h"
#include "pvars/bomb_glove_shot.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgPathLiftVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ s32 path_ref_D0;
    /* 0xD4 */ u8 pad_D4[0x54];
    /* 0x128 */ s32 path_ref_128;
} SmolgPathLiftVars;

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_projectile_model_id __attribute__((sda));
extern int g_ripple_surfaces_l17 __attribute__((sda)), g_ripple_surface_count_l17 __attribute__((sda));
extern CollisionHit g_collision_hit_l17;
extern WeaponRow g_weapon_table_l17[];

/* Read once as a GP macro load in a delay slot and otherwise as lui/lw, as at -G0 in retail. */
extern int g_current_game_mode_l17 __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l17;
extern Moby *g_moby_list_head_l17 __attribute__((sda));
typedef struct { char pad0[4]; int state; char pad1[2]; unsigned char opacity, age; } EffectTail;
/* Each register bank keeps the callee's order (a0-t0: position, spin, axis, colour, count;
   f12-f15: jitter, lo, hi, size); the interleaving gives retail's argument setup order. */
extern Particle *SpawnSpinningSparkParticle(void *, int, float, float, void *, float, unsigned int, float, int);

extern char g_paths_l17[];

extern char g_path_point_template[];

extern char g_path_transform_template[];

extern void falling_object_wake_up();

/* Picks a random open spot to the side of a start point. It tries left and right first, then
   wider diagonal spots, and stops each try at walls. Returns 1 if the first tries worked. */
int coll_find_clear_side_point(float *origin, float *target, void *out, void *object, float radius, float height)
{
    Vec4 left, right, farLeft, farRight, start;
    float heading, angle, dleft, dright, finalDistance;
    heading = fast_arc_tan(target[0] - origin[0], target[1] - origin[1]);
    angle = FastAddRotations(heading, DEG(90));
    left.f[0] = FastCos(angle) * radius;
    left.f[1] = FastSin(angle) * radius;
    left.f[2] = 0;
    FastVecAdd(&left, &left, origin);
    angle = fast_subtract_rotations(heading, DEG(90));
    right.f[0] = FastCos(angle) * radius;
    right.f[1] = FastSin(angle) * radius;
    right.f[2] = 0;
    FastVecAdd(&right, &right, origin);
    start.q = *(VecQuad *)origin;
    path_clamp_move_to_area(&start, &left, &left, object, height);
    start.q = *(VecQuad *)origin;
    path_clamp_move_to_area(&start, &right, &right, object, height);
    dleft = vec_distance_xy(origin, &left);
    dright = vec_distance_xy(origin, &right);
    if (radius < dleft + dright) {
        if (math_random_float_range(0, dleft + dright) < dleft) qcopy(out, &left);
        else qcopy(out, &right);
        return 1;
    }
    angle = FastAddRotations(heading, DEG(45));
    farLeft.f[0] = FastCos(angle) * 12.0f;
    farLeft.f[1] = FastSin(angle) * 12.0f;
    farLeft.f[2] = 0;
    FastVecAdd(&farLeft, &farLeft, origin);
    angle = fast_subtract_rotations(heading, DEG(45));
    farRight.f[0] = FastCos(angle) * 12.0f;
    farRight.f[1] = FastSin(angle) * 12.0f;
    farRight.f[2] = 0;
    FastVecAdd(&farRight, &farRight, origin);
    start.q = *(VecQuad *)origin;
    path_clamp_move_to_area(&start, &farLeft, &farLeft, object, height);
    start.q = *(VecQuad *)origin;
    path_clamp_move_to_area(&start, &farRight, &farRight, object, height);
    finalDistance = vec_distance_xy(origin, &farLeft);
    dright = vec_distance_xy(origin, &farRight);
    if (math_random_float_range(0, finalDistance + dright) < finalDistance) qcopy(out, &farLeft);
    else qcopy(out, &farRight);
    return 0;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 unk_0C;
} PartUpdateFadingExtra;

/* divides two sub-object measurements taken through the float accessor, scales the ratio by a fixed
   2*pi-scale constant, folds the result through two helpers and packs a colour byte into the object's
   high word */
/* Fades a particle's colour over its lifetime and removes the particle when its time is up. */
void part_update_fading(Particle *particle)
{
    float life_ratio;
    float wave;
    PartUpdateFadingExtra *extra;

    if (particle == 0)
        return;
    extra = particle->data;
    if (FastDecTimer(&particle->data[4]) != 0) {
        part_kill(particle);
        return;
    }
    life_ratio = IntToFloat(extra->unk_04) / IntToFloat(extra->unk_06);
    wave = FastSin(life_ratio * DEG(360));
    particle->color = (particle->color & 0x00FFFFFF)
                       + (FloatToInt(math_fabs(IntToFloat(extra->unk_0C) * wave)) << 24);
}

/* Activates the scene's effect mobys during phase 6 and emits paired sparks from the
   scene actor during two frame windows of phases 4 and 5. */
void cutscene_update_spark_effects(Moby *self) {
    Vec4 velocity, point;
    Moby *obj;
    Particle *first;
    Particle *second;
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
                first = SpawnSpinningSparkParticle(&point, amount, 0.1f, 1.0f, &velocity, 0.9f, 0x7F204080, 100000.0f, 0);
                if (first) {
                    first->timer = 16;
                    first->draw_range = FloatToInt(4.0f) + 64;
                    detail = (EffectTail *)first->data;
                    detail->opacity = 127;
                    detail->state = state;
                    detail->age = (unsigned char)first->timer;
                }
                amount = 16;
                second = SpawnSpinningSparkParticle(&point, amount, 0.05f, 1.0f, &velocity, 0.97f, 0x7FFFFFFF, 60000.0f, 0);
                /* Retail tests the first spark again before writing the second. */
                if (first) {
                    detail = (EffectTail *)second->data;
                    second->draw_range = FloatToInt(4.0f) + 64;
                    second->timer = amount;
                    second->spin = math_random_int_below(255);
                    detail->state = state;
                    detail->opacity = 127;
                    detail->age = (unsigned char)first->timer;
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
                first = SpawnSpinningSparkParticle(&point, amount, 0.1f, 1.0f, &velocity, 0.9f, 0x7F204080, 100000.0f, 0);
                if (first) {
                    first->timer = 16;
                    first->draw_range = FloatToInt(4.0f) + 64;
                    detail = (EffectTail *)first->data;
                    detail->opacity = 127;
                    detail->state = state;
                    detail->age = (unsigned char)first->timer;
                }
                amount = 16;
                second = SpawnSpinningSparkParticle(&point, amount, 0.05f, 1.0f, &velocity, 0.97f, 0x7FFFFFFF, 60000.0f, 0);
                if (first) {
                    detail = (EffectTail *)second->data;
                    second->draw_range = FloatToInt(4.0f) + 64;
                    second->timer = amount;
                    second->spin = math_random_int_below(255);
                    detail->state = state;
                    detail->opacity = 127;
                    detail->age = (unsigned char)first->timer;
                }
            }
        }
        break;
    }
}

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l17(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    BombGloveShotVars *vars = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars->velocity, position);
    part_steer_effect_direction(vars->effect_slot, vars->velocity, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars->velocity, vars->velocity);
    vec_add_object_direction_scaled(position, vars->velocity, PER_SEC_SQ(11));
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l17[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->velocity[2] < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l17, g_ripple_surface_count_l17, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            vars->flight = 1;
            vec_clear_128(vars->velocity);
            vars->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l17.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l17 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l17.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left <= 0x121) {
                    model = g_collision_hit_l17.moby;
                    if (((int)model->update) != g_projectile_model_id || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l17.point);
                        reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l17.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l17.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l17.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l17.point);
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l17.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l17.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (obj->command) {
        effect_slot_free(vars->effect_slot);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l17(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BombGloveShotVars *vars = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars->velocity);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l17[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->flight++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l17.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left < 0x122) {
                model = g_collision_hit_l17.moby;
                if (((int)model->update) != g_projectile_model_id || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l17.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l17.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l17.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l17.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l17.point);
                reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l17.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l17.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (obj->command) {
        effect_slot_free(vars->effect_slot);
        if (vars->flight < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}

/* flashing_update is defined in platform_update_bob_sway.c: the -G8 profile of that
   unit is what makes its register allocation come out right. */

/* runs seven two-stage transforms over a record reached from an id in the sub-object; the id -1
   aborts, and the last id is echoed into the shared resident word */
/* Moves a seven-point path so it follows the platform (turned and shifted to match it) and
   remembers that path in the player data. */
void platform_attach_path_to_lift(Moby *moby)
{
    SmolgPathLiftVars *vars;
    char *point;
    char *template;
    char *position;
    char *matrix;
    int path_ref;
    int i;

    vars = moby->pvars;
    path_ref = vars->path_ref_D0;
    if (path_ref == -1)
        return;
    path_ref = *(int *)(g_paths_l17 + path_ref * 4);
    if (*(int *)path_ref != 7)
        return;
    matrix = moby->rot_rows;
    position = moby->position;
    template = g_path_point_template;
    point = path_ref + 0x10;
    for (i = 6; i >= 0; i--) {
        matrix_mul_vec3(point, template, matrix);
        template += 0x10;
        FastVecAdd(point, point, position);
        point += 0x10;
    }
    g_hero.path_constrain_pending = vars->path_ref_D0;
}

/* raises the state word to 0x920 and runs a three-argument setup, or, when it is already 0x929,
   re-runs the 0x71B0 activation if the object is still unmarked */
/* Starts a ride platform: a class 0x920 one in its first state moves on to state 1, and a class
   0x929 one in its first state runs its own set-up. */
void ride_platform_start(Moby *moby)
{
    if (moby->oclass == MOBY_CLASS_FALLING_BREAKABLE) {
        if (moby->state == 0) {
            moby->state = 1;
            anim_start_immediate(moby, 1, 0);
            return;
        }
    }
    if (moby->oclass == MOBY_CLASS_FALLING_OBJECT) {
        if (moby->state == 0)
            falling_object_wake_up(moby);
    }
}

/* true for the sub-state 0x922 when the object's stage byte sits in the 2..6 window */
/* Returns 1 while a class 0x922 platform is in one of its states 2 to 6, which is while it is
   carrying the player along. */
int ride_platform_is_carrying(Moby *moby)
{
    if (moby->oclass != MOBY_CLASS_RIDE_PLATFORM)
        return 0;
    return moby->state - 2U < 5;
}

/* true when the level's shared record names the given sub-state; the shared word at
   0x34E closes the answer when the record is not the level's own */
/* Returns 1 when the given object is the one the player is standing on or attached to. */
int hero_is_on_moby_l17(int moby)
{

    if (g_hero.state.control_mode == HERO_MODE_LEDGE || g_hero.state.current == HERO_STATE_LEDGE_JUMP) {
        if ((int)g_hero.ledge_moby != moby)
            goto zero;
        return 1;
    }
    if (g_hero.air_frames == 0) {
        if ((int)g_hero.ground_moby == moby)
            return 1;
    }
zero:
    return 0;
}

/* twin of platform_attach_path_to_lift on the 0x128 sub-object id and its own table */
/* Same as platform_attach_path_to_lift, but for the second path of the platform. */
void platform_attach_path_to_transform(Moby *moby)
{
    SmolgPathLiftVars *vars;
    char *point;
    char *template;
    char *position;
    char *matrix;
    int path_ref;
    int i;

    vars = moby->pvars;
    path_ref = vars->path_ref_128;
    if (path_ref == -1)
        return;
    path_ref = *(int *)(g_paths_l17 + path_ref * 4);
    if (*(int *)path_ref != 7)
        return;
    matrix = moby->rot_rows;
    position = moby->position;
    template = g_path_transform_template;
    point = path_ref + 0x10;
    for (i = 6; i >= 0; i--) {
        matrix_mul_vec3(point, template, matrix);
        template += 0x10;
        FastVecAdd(point, point, position);
        point += 0x10;
    }
    g_hero.path_constrain_pending = vars->path_ref_128;
}

/* Stores the second argument in the object's sub-record at 0xA4. */
void platform_set_path_index(Moby *moby, int path_index)
{
    *(int *)(moby->pvars + 0xA4) = path_index;
}

/* true when the sub-object word at 0xBC holds the value two */
/* Returns 1 when the platform's second path is in its waiting stage (stage 2). */
int platform_is_waiting(Moby *moby)
{
    return *(int *)((int)moby->pvars + 0xBC) == 2;
}
