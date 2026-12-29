/* UpdateHeldBot_pal, the PAL copy of UpdateHeldBot: the same C with its rates and
   durations scaled for 50 Hz. Per-frame update of the hero-steered bot (class 0x81E): flight,
   collision, attachment, idle effects and self-destruct burst. Own unit: it reaches the level's
   globals through $gp. */
#include "common.h"
#include "moby_classes.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/particles.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "globals/big_effect_template.h"
#include "structs/voice.h"
#include "globals/part_tex_by_type.h"
#include "structs/enemies/update_held_bot.h"

/* One frame at 50 Hz (and at 60 Hz, which the turn rate keeps), and degrees to radians,
   as the retail constants fold. */
#define FRAME_AE900 0.020000001f
#define FRAME60_AE900 0.016666668f
#define DEG_AE900 0.017453294f
#define PI_AE900 3.1415927f

struct UpdateHeldBotVars;



/* The record handed to the collision test (its fifth argument). */

#define SLOT_AE900(i) (((SoundVoiceTable *)&g_sound_state)->slots[(i)])


/* Camera shake record: +0x160 amount, +0x168 frames, +0x16C counter. */

extern WeaponRow g_weapon_table_alt[];
extern CollisionHit g_collision_hit_l00;
extern BigEffectTemplate g_small_effect_template;
extern BigEffectTemplate g_big_effect_template;
extern RatesAE900 g_effect_default_rates;
extern int g_level_frame_count_l00 MACRO_ADDR;
extern float g_effect_duration_frames __attribute__((sda));
extern int g_effect_skip_flag __attribute__((sda));
extern int g_ripple_surfaces_l00 __attribute__((sda));
extern int g_ripple_surface_count_l00 __attribute__((sda));
extern CameraSystem g_camera_l00;
extern char g_nearby_mobys_l00[];
extern MobyData *g_target_list_l00[];
extern char g_moby_index_list_head[];
extern PartTexByType g_particle_texture_table_l00;

extern void UpdateMobyLinks_pal(void);
extern int PredictMineImpact_pal(UpdateHeldBotVars *, MobyData *, int);
extern void *SpawnDistanceFadedParticle(void *, void *, unsigned int, float, float, int, float, int, int);
extern void * part_spawn_bubble_pal(void *, void *, float, float);
extern void * part_spawn_water_drop_pal(void *, void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern char *part_spawn_spark_pal(void *, void *, int, int, float, int, int, int, int, int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);

/* Leaves the current state: stops the owned sound and resets the fall. */
#define DETACH_AE900() \
    { \
        int sound; \
        moby->state = 0; \
        sound = vars->sound; \
        if (sound != -1) { \
            if (SLOT_AE900(sound).owner == moby && SLOT_AE900(sound).active) \
                snd_stop_voice(sound); \
        } \
        vars->sound = -1; \
        vars->timer34 = 0x64; \
        vars->vel.f[2] = 0.0f; \
    }

/* Rotation matrix for half a turn about X. */
static __inline__ void HalfTurnAE900(Vec4 *m)
{
    Vec4 turn;

    turn.q = 0;
    turn.f[0] = PI_AE900;
    euler_to_matrix(m, &turn);
}

/* Copies the owner's matrix into dst. */
static __inline__ void OwnerMatrixAE900(Vec4 *dst, MobyData *owner)
{
    copy_matrix_rotation(dst, owner->matrix);
}

/* While held (state 1): the bot's matrix is its owner's, turned half a turn about X. */
static __inline__ void AlignToOwnerAE900(MobyData *moby, UpdateHeldBotVars *vars)
{
    Vec4 own_rot[4];
    Vec4 owner_rot[4];
    Vec4 *rot = own_rot;
    Vec4 *own;

    HalfTurnAE900(rot);
    own = owner_rot;
    OwnerMatrixAE900(own, vars->owner);
    multiply_matrix(rot, own, rot);
    copy_matrix3x4(moby->matrix, rot);
}

/* Per-frame update of the hero-steered bot: flight, collision, attachment, idle effects and self-destruct burst (PAL: 50 Hz timings). */
void UpdateHeldBot_pal(MobyData *moby)
{
    BigEffectTemplate explosion_small;
    BigEffectTemplate explosion_large;
    Vec4 impulse;
    Vec4 prev;
    Vec4 up;
    UpdateHeldBotVars *vars;
    MobyRide *landed;
    MobyData *owner;

    explosion_small = g_small_effect_template;
    explosion_large = g_big_effect_template;
    landed = 0;
    impulse.q = 0;
    impulse.f[2] = 2.0f * FRAME_AE900;
    up.q = 0;
    up.f[2] = 1.0f;
    vars = moby->vars;
    UpdateMobyLinks_pal();

    if ((g_hero.hide_hero != 0 || g_hero.hide_item != 0) && moby->state == 1)
        moby->flags |= 0x41;
    else
        moby->flags &= ~0x41;

    if (g_hero.items[0].moby == 0 || ((MobyData *)g_hero.items[0].moby)->oClass != MOBY_CLASS_ITEM_THROWER) {
        if (moby->state == 1) {
            DeleteMoby(moby);
            return;
        }
    }
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        if (moby->state == 1) {
            DeleteMoby(moby);
            return;
        }
    }

    owner = vars->owner;
    if (owner != 0)
        if (owner->state != MOBY_FREE)
            if (owner->state != MOBY_DELETED)
                if (owner->oClass == MOBY_CLASS_ITEM_THROWER && vars->s36 == 0 && FastVecLength(vars) > 0.0f) {
                    if (g_hero.ground_moby == 0 || moby_get_ride(g_hero.ground_moby) == 0) {
                        PredictMineImpact_pal(vars, moby, 1);
                    } else {
                        if (PredictMineImpact_pal(vars, moby, 0) == 0)
                            PredictMineImpact_pal(vars, moby, 2);
                    }
                }

    if (moby->state == 1) {
        if (g_hero.items[0].moby == 0 || ((MobyData *)g_hero.items[0].moby)->oClass != MOBY_CLASS_ITEM_THROWER) {
            DeleteMoby(moby);
            return;
        }
        AlignToOwnerAE900(moby, vars);
        moby->collData = 0;
        moby->flags |= 0x100;
        return;
    } else {
        HitInfo hit;
        Vec4 hit_offset;
        Vec4 hit_normal;
        Vec4 local_normal;
        Vec4 old_velocity;
        Vec4 t160;
        Vec4 probe_position;
        Vec4 push_out;
        float bob_ramp;
        float dist;
        float water;
        MobyData *target;

        moby->flags &= ~0x100;
        qcopy_nc(&prev, &moby->pos);
        if (!(moby->state & 4)) {
            FastVecAdd(&moby->pos, &moby->pos, &vars->vel);
            if (vars->inWater == 0) {
                vars->vel.f[2] -= 9.8f / 50.0f / 50.0f;
            } else {
                vars->vel.f[2] -= 0.98f / 50.0f / 50.0f;
                if (math_random_int_below(4) == 0) {
                    float height = coll_get_ground_height_at_position(&moby->pos, &hit.push);
                    FastVecScale(&hit.push, &vars->vel, 0.25f);
                    part_spawn_bubble_pal(&moby->pos, &hit.push, math_random_float_range(0.05f, 0.1f) * 210000.0f, height);
                }
            }
        }
        hit.source = moby;
        hit.flags = 0x830000;
        hit.has_push = 1;
        hit.damage = (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->damage;
        qcopy(&hit.push, &vars->vel);
        vec_set_length_xy(&hit.push, &hit.push, 1.0f);
        hit.kind = 2;
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.strength = 1;
        hit.source_class = moby->oClass;
        hit.push.f[2] = 1.0f;
        moby->pos.f[2] -= 0.4f;
        bob_ramp = IntToFloat(g_level_frame_count_l00 - vars->frame) / ((g_effect_duration_frames * 5.0f + 2.0f) * (1.0f / 6.0f));
        if (bob_ramp > 1.0f)
            bob_ramp = 1.0f;
        else if (bob_ramp < 0.0f)
            bob_ramp = 0.0f;
        moby->pos.f[2] -= vars->amp * FastSin(vars->phase) * bob_ramp;

        if (!(moby->state & 4) && CollLine(&prev, &moby->pos, 0x10, moby, &hit)) {
            if (vars->inWater == 0 && GetCollHitMaterial() == 0 && vars->vel.f[2] < 0.0f) {
                char *splash;
                int i;

                RippleDisturb(g_ripple_surfaces_l00, g_ripple_surface_count_l00, 1, moby->pos.f[0], moby->pos.f[1], 0.5f, -0.35f);
                vars->inWater = 1;
                vec_clear_128(vars);
                vars->vel.f[2] = -1.5f * FRAME_AE900;
                hit_offset.f[0] = moby->pos.f[0];
                hit_offset.f[1] = moby->pos.f[1];
                hit_offset.f[2] = g_collision_hit_l00.point.f[2];
                splash = moby_spawn_scaled_effect(&hit_offset, 2.0f);
                if (splash)
                    splash[0x23] = 0x70;
                for (i = 0; i < 16; i++) {
                    float angle = math_random_angle();
                    float scatter_radius = math_random_float_range(0.0f, 3.0f * FRAME_AE900);
                    int life;

                    hit_normal.f[0] = FastCos(angle) * scatter_radius;
                    hit_normal.f[1] = FastSin(angle) * scatter_radius;
                    hit_normal.f[2] = math_random_float_range(3.0f * FRAME_AE900, 6.5f * FRAME_AE900);
                    life = math_random_int_range(90, 120);
                    part_spawn_water_drop_pal(&hit_offset, &hit_normal, math_random_int_below(2), life);
                }
            } else if (vars->inWater != 0 || GetCollHitMaterial() != 0) {
                if (g_collision_hit_l00.moby) {
                    if (moby_is_in_special_class_range(g_collision_hit_l00.moby) || (g_collision_hit_l00.moby->flags & 0x1000)) {
                        if (g_collision_hit_l00.moby->oclass != moby->oClass && (MobyData *)g_collision_hit_l00.moby != g_hero.moby
                            && (MobyData *)g_collision_hit_l00.moby != vars->owner) {
                            moby->bBC = 1;
                            if (moby->state != 1) {
                                qcopy(&moby->pos, g_collision_hit_l00.point.i);
                                moby->pos.f[2] = coll_probe_ground_height_below(&moby->pos, 0, 0.5f);
                            }
                            goto settled;
                        }
                    }
                }
                if ((MobyData *)g_collision_hit_l00.moby && g_collision_hit_l00.moby->oclass == moby->oClass) {
                    FastVecSub(g_collision_hit_l00.normal.i, &moby->pos, g_collision_hit_l00.moby->position);
                    if (vars->vel.f[2] < -9.8f * FRAME_AE900) {
                        moby->bBC = 1;
                        qcopy(&moby->pos, g_collision_hit_l00.point.i);
                        reflect_vector(&impulse, &vars->vel, g_collision_hit_l00.normal.i);
                        vec_scale_to_length(&impulse, &impulse, 2.0f * FRAME_AE900);
                        vec_scale_to_length(&up, g_collision_hit_l00.normal.i, 1.0f);
                    } else {
                        qcopy(&moby->pos, g_collision_hit_l00.point.i);
                        vec_scale_to_length(&hit_offset, g_collision_hit_l00.normal.i, 0.0038800002f);
                        FastVecAdd(&moby->pos, &moby->pos, &hit_offset);
                        reflect_vector(&vars->vel, &vars->vel, g_collision_hit_l00.normal.i);
                        FastVecScale(&vars->vel, &vars->vel, 0.4f);
                        vec_scale_to_length(&hit_offset, g_collision_hit_l00.normal.i, 1.0f);
                        FastVecDot(&hit_offset, &up);
                        qcopy(&hit_normal, g_collision_hit_l00.normal.i);
                        goto align;
                    }
                } else if (((MobyData *)g_collision_hit_l00.moby && (MobyData *)g_collision_hit_l00.moby != g_hero.moby && (MobyData *)g_collision_hit_l00.moby != vars->owner) || g_collision_hit_l00.surface > 0) {
                    if (vars->inWater != 0 || GetCollHitMaterial() == 0 || vars->vel.f[2] < -9.8f * FRAME_AE900) {
                        moby->bBC = 1;
                        qcopy(&moby->pos, g_collision_hit_l00.point.i);
                        reflect_vector(&impulse, &vars->vel, g_collision_hit_l00.normal.i);
                        vec_scale_to_length(&impulse, &impulse, 2.0f * FRAME_AE900);
                        vec_scale_to_length(&up, g_collision_hit_l00.normal.i, 1.0f);
                    } else {
                        Moby *under = g_collision_hit_l00.moby;

                        if (under)
                            landed = moby_get_ride(under);
                        qcopy(&moby->pos, g_collision_hit_l00.point.i);
                        vec_scale_to_length(&hit_offset, g_collision_hit_l00.normal.i, 0.0038800002f);
                        FastVecAdd(&moby->pos, &moby->pos, &hit_offset);
                        old_velocity.q = (VecQuad)vars->vel.q;
                        reflect_vector(&vars->vel, &vars->vel, g_collision_hit_l00.normal.i);
                        FastVecScale(&vars->vel, &vars->vel, 0.6f);
                        vars->vel.f[2] *= 0.5f;
                        if (vars->amp == 0.0f) {
                            float ph;

                            vars->amp = math_fabs(old_velocity.f[2]) * 2.0f;
                            ph = -DEG_PER_SEC(8100);
                            if (0.0f < old_velocity.f[2]) {
                                ph = DEG(45);
                            }
                            vars->frame = g_level_frame_count_l00;
                            vars->phase = ph;
                        }
                        vec_scale_to_length(&hit_offset, g_collision_hit_l00.normal.i, 1.0f);
                        if (FastVecDot(&hit_offset, &up) > 0.707f) {
                            if (old_velocity.f[2] < 0.0f) {
                                float floor = coll_probe_ground_height_below(&moby->pos, 0, 0.5f);

                                if (moby->pos.f[2] < floor)
                                    moby->pos.f[2] = floor;
                                vars->vel.f[2] = -vars->vel.f[2];
                                if (FastVecLength(vars) < 0.5f * FRAME_AE900 || landed) {
                                    vec_clear_128(vars);
                                    moby->state |= 4;
                                    moby->collData = ((MobyClass *)moby->pClass)->collision;
                                    if ((MobyData *)g_collision_hit_l00.moby && landed)
                                        vars->ground = g_collision_hit_l00.moby;
                                }
                            }
                        }
                        qcopy(&hit_normal, g_collision_hit_l00.normal.i);
                    align:
                        local_normal.f[0] = hit_normal.f[0] * FastCos(moby->rot[2]) + hit_normal.f[1] * FastSin(moby->rot[2]);
                        local_normal.f[1] = hit_normal.f[1] * FastCos(moby->rot[2]) - hit_normal.f[0] * FastSin(moby->rot[2]);
                        local_normal.f[2] = hit_normal.f[2];
                        moby->rot[0] = math_clamp_angle_step(moby->rot[0],
                            -fast_arc_tan(square_root(local_normal.f[0] * local_normal.f[0] + local_normal.f[2] * local_normal.f[2]), local_normal.f[1]),
                            PI_AE900 * FRAME60_AE900);
                        moby->rot[1] = math_clamp_angle_step(moby->rot[1], fast_arc_tan(local_normal.f[2], local_normal.f[0]), PI_AE900 * FRAME60_AE900);
                    }
                }
            }
        } else if (moby->state & 4) {
            float floor = coll_probe_ground_height_below(&moby->pos, 0, 0.5f);

            if (vars->ground) {
                if (vars->ground->state != MOBY_FREE)
                    if (vars->ground->state != MOBY_DELETED)
                        goto alive;
                moby->bBC = 1;
                vars->ground = 0;
                goto check;
            alive:
                if (g_collision_hit_l00.moby) {
                    landed = moby_get_ride(g_collision_hit_l00.moby);
                    if (landed)
                        moby_transform_point_and_rotation_by_parent(moby, vars->ground, &moby->pos, moby->rot, &moby->pos, moby->rot);
                }
            check:
                if (!landed) {
                    DETACH_AE900();
                    vars->ground = 0;
                }
            } else if (!(moby->state & 8)) {
                if (moby->pos.f[2] - floor < 0.016f) {
                    moby->pos.f[2] = floor;
                    vars->timer34 = 0;
                    if ((MobyData *)g_collision_hit_l00.moby && moby_get_ride(g_collision_hit_l00.moby))
                        vars->ground = g_collision_hit_l00.moby;
                } else {
                    DETACH_AE900();
                }
            }
            target = vars->target;
            if (target != 0 && target->state != MOBY_FREE) {
                if (target->state != MOBY_DELETED) {
                    if (target->flags & 0x1000)
                        goto kept;
                }
            }
            if (moby->state & 8) {
                DETACH_AE900();
                vars->target = 0;
                if (moby->b43)
                    anim_start_blended_pal(moby, 0, 0, 10);
            }
        kept:
            if (vars->target != 0 && (moby->state & 8)) {
                hit_normal.q = (VecQuad)moby->pos.q;
                if (moby->b60 & 2) {
                    if (moby->b42 == 1 && moby->b43 != 2)
                        anim_start_blended_pal(moby, 2, 0, 10);
                }
                if (!snd_is_voice_playing_for_owner(moby, vars->sound))
                    vars->sound = PlayMobySound(1, 4, moby);
                vars->pull += 0.006f;
                if (vars->pull > 16.0f * FRAME_AE900)
                    vars->pull = 16.0f * FRAME_AE900;
                if (vars->bob == 1) {
                    moby->pos.f[2] += PAL_SPEED(0.05f);
                    if (FastDecTimer(&vars->timer48)) {
                        vars->timer48 = 6;
                        vars->bob = 2;
                    }
                } else if (vars->bob == 2) {
                    moby->pos.f[2] -= PAL_SPEED(0.05f);
                    if (FastDecTimer(&vars->timer48))
                        vars->bob = 0;
                }
                FastVecSub(&hit_offset, &vars->target->pos, &moby->pos);
                vec_scale_to_length(&hit_offset, &hit_offset, vars->pull);
                FastVecAdd(&moby->pos, &moby->pos, &hit_offset);
                make_hit_descriptor(&local_normal, moby, 0x10000, &hit_offset, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->damage);
                qcopy(&probe_position, &moby->pos);
                probe_position.f[2] += 0.35f;
                if (coll_process_hit(&probe_position, 0x10, moby, &local_normal, 0.35f)) {
                    Moby *blocker = g_collision_hit_l00.moby;

                    if (blocker && blocker->oclass != 0x363 && blocker->oclass != MOBY_CLASS_HELD_BOT && blocker->oclass != 0x458
                        && blocker->oclass != 0x365 && blocker->oclass != MOBY_CLASS_MINE_GROUP)
                        moby->bBC = 1;
                }
                qcopy(&probe_position, &moby->pos);
                probe_position.f[2] += 0.25f;
                if (coll_test_point(&probe_position, 0, moby, 0.25f)) {
                    FastVecSub(&push_out, g_collision_hit_l00.pushed.i, &probe_position);
                    FastVecAdd(&moby->pos, &moby->pos, &push_out);
                }
                if (fast_dec_word_timer(&vars->timer58))
                    moby->bBC = 1;
            }
            moby_wobble(moby, &vars->f60, &vars->f64, 30.0f * DEG_AE900, 30.0f * DEG_AE900 * FRAME_AE900,
                          17.0f * DEG_AE900 * FRAME_AE900);
            if (moby->state & 4) {
                FastVecSub(&hit_offset, &moby->pos, &prev);
                vars->vel.q = (VecQuad)hit_offset.q;
            }
        }
    settled:
        if (!(moby->state & 2)) {
            if (FastDecTimer(&vars->timer34)) {
                moby->state |= 2;
                vars->target = 0;
            }
        }
        {
            Impact *link = moby_get_hit(moby, 0x830000, 0);

            if (link && *(MobyData **)(&link->source) && (*(MobyData **)(&link->source))->oClass != moby->oClass)
                moby->bBC = 1;
        }
        moby->bA8 = 0xFF;
        if (moby->state & 2) {
            if (!(moby->state & 4)
                || (vec_distance_xy(g_hero.moby->position, &moby->pos) < 0.75f
                    && math_fabs(moby->pos.f[2] - g_hero.motion.pos[2]) < 0.25f && (moby->state & 8))) {
                moby->bBC = 1;
            } else if (fast_vec_dist(g_hero.moby->position, &moby->pos) < 0.75f) {
                FastVecSub(&local_normal, &moby->pos, g_hero.moby->position);
                hit_offset.q = (VecQuad)local_normal.q;
                vec_scale_to_length(&hit_offset, &hit_offset, 0.75f);
                FastVecAdd(&local_normal, g_hero.moby->position, &hit_offset);
                hit_normal.q = (VecQuad)local_normal.q;
                moby_move_over_ground(moby, &moby->pos, &hit_normal, 0.4f, 0.25f, 0.25f, 30.0f * DEG_AE900, 0);
            } else {
                int i = 0;
                MobyData *other = g_target_list_l00[0];

                while (other) {
                    if (!(fast_vec_dist(&moby->pos, &other->pos) > 30.0f)) {
                        if (fast_vec_dist(&moby->pos, &other->pos) < 0.75f) {
                            moby->bBC = 1;
                            break;
                        }
                    }
                    i++;
                    other = g_target_list_l00[i];
                }
            }
        }
        vars->i78 = 0;
        if (vars->i5C < 0 || g_effect_skip_flag != 0) {
            part_spawn_explosion_with_sparks_pal(moby, &moby->pos, -1, 0.33f, 13.0f);
            RemoveMobyFromIndexList(moby, g_moby_index_list_head);
            DeleteMoby(moby);
        }
        if (vars->amp > 0.05f) {
            vars->amp *= 0.9856f;
            if (vars->amp < 0.05f)
                vars->amp = 0.05f;
        }
        bob_ramp = IntToFloat(g_level_frame_count_l00 - vars->frame) / ((g_effect_duration_frames * 5.0f + 2.0f) * (1.0f / 6.0f));
        if (bob_ramp > 1.0f)
            bob_ramp = 1.0f;
        else if (bob_ramp < 0.0f)
            bob_ramp = 0.0f;
        vars->phase = FastAddRotations(vars->phase, 360.0f * DEG_AE900 * FRAME_AE900);
        moby->pos.f[2] = moby->pos.f[2] + vars->amp * FastSin(vars->phase) * bob_ramp + 0.4f;
        if (moby->bBC) {
            dist = vec_distance_xy(&moby->pos, g_camera_l00.pos);
            if (vars->inWater == 0) {
                float radius = 2.0f;
                int count;

                if ((&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level)
                    radius = 3.0f;
                count = coll_process_hit(&moby->pos, 0x10, moby, 0, radius);
                hit_offset.q = (VecQuad)moby->pos.q;
                moby_queue_knockback_for_nodes(moby, &hit_offset, g_nearby_mobys_l00, count, 0, 0x810000, 4, 1, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->damage, 0.25f, 1.5f);
            }
            water = coll_get_ground_height_under_object(&moby->pos);
            if (vars->inWater != 0) {
                float surface;
                int i;
                int j;
                int l;
                int blue;
                int green;
                int red;
                int packed_color;

                hit_offset.q = (VecQuad)moby->pos.q;
                hit_offset.f[2] += 3.5f;
                surface = coll_probe_ground_height_below(&hit_offset, 0, 0.5f);
                for (i = 0; i < 150; i++) {
                    local_normal.q = 0;
                    local_normal.f[0] = math_random_float_range(-1.0f, 1.0f);
                    local_normal.f[1] = math_random_float_range(-1.0f, 1.0f);
                    local_normal.f[2] = math_random_float_range(-0.5f, -2.0f);
                    hit_normal.q = (VecQuad)local_normal.q;
                    vec_scale_to_length(&hit_normal, &hit_normal, math_random_float_range(4.0f * FRAME_AE900, 8.0f * FRAME_AE900));
                    part_spawn_bubble_pal(&moby->pos, &hit_normal, math_random_float_range(0.05f, 0.1f) * 210000.0f, surface);
                }
                red = 0x60;
                green = 0x60;
                blue = 0x7F;
                for (j = 0; j < 150; j++) {
                    float column_radius;
                    float column_angle;
                    float half;
                    int color_a;
                    int color_b;

                    local_normal.q = 0;
                    local_normal.f[0] = math_random_float_range(-0.75f * FRAME_AE900, 0.75f * FRAME_AE900);
                    local_normal.f[1] = math_random_float_range(-0.75f * FRAME_AE900, 0.75f * FRAME_AE900);
                    local_normal.f[2] = math_random_float_range(4.0f * FRAME_AE900, 16.0f * FRAME_AE900);
                    hit_normal.q = (VecQuad)local_normal.q;
                    column_radius = math_random_float_range(0.0f, 0.35f);
                    half = 0.5f;
                    column_angle = math_random_angle();
                    local_normal.f[0] = FastCos(column_angle) * column_radius;
                    local_normal.f[1] = FastSin(column_angle) * column_radius;
                    local_normal.f[2] = 0.0f;
                    FastVecAdd(&local_normal, &local_normal, &moby->pos);
                    local_normal.f[2] = surface + half;
                    hit_normal.f[2] -= column_radius * (8.0f * FRAME_AE900);
                    color_a = (0x16 << 24) | (blue << 16) | (green << 8);
                    color_b = (blue << 16) | (green << 8);
                    SpawnDistanceFadedParticle(&local_normal, &hit_normal, 0, math_random_float_range(0.35f, 1.25f), surface,
                                      color_a | red, 0.008f, color_b | red, 1);
                }
                packed_color = (0x7F << 24) | (blue << 16) | (green << 8);
                for (l = 0; l < 20; l++) {
                    int color_a = math_lerp_int_fraction(0x7F000000, packed_color | red, math_random_float_range(0.25f, 1.0f));
                    int color_b = math_lerp_int_fraction(0, ((blue / 2) << 16) | ((green / 2) << 8) | (red / 2),
                                               math_random_float_range(0.5f, 1.0f));
                    float size;
                    int life;
                    char **defs;
                    int tex;

                    local_normal.f[0] = math_random_float_range(-3.0f, 3.0f);
                    local_normal.f[1] = math_random_float_range(-3.0f, 3.0f);
                    local_normal.f[2] = math_random_float_range(4.0f * FRAME_AE900, 14.0f * FRAME_AE900);
                    vec_scale_to_length(&local_normal, &local_normal, math_random_float_range(1.5f, 3.0f) * FRAME_AE900);
                    local_normal.f[2] = math_random_float_range(3.0f, 6.0f) * FRAME_AE900;
                    hit_normal.q = (VecQuad)moby->pos.q;
                    hit_normal.f[2] = surface;
                    color_a = gfx_swap_packed_color_channels(color_a, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                    color_b = gfx_swap_packed_color_channels(color_b, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                    size = math_random_float_range(0.15f * 210000.0f, 0.25f * 210000.0f);
                    life = math_random_int_range(75, 125);
                    defs = &g_particle_texture_table_l00;
                    tex = *(unsigned char *)defs[11];
                    part_spawn_spark_pal(&hit_normal, &local_normal, color_a, color_b, size, life, 1, tex, -1, 0);
                }
            } else if (water + 2.0f < moby->pos.f[2]) {
                vec_clear_128(&hit_offset);
                SpawnExplosionEffects_pal(moby, &hit_offset, 0, 0.0f, 0.0f, 3, 3, 5, 2.0f, 1.0f, 4.0f, 1.0f, 2, 7.0f, 0, 1, -1,
                              (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0, 0x810001);
            } else {
                float scale = 1.0f;
                int count;
                int i;

                if ((&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level)
                    scale = 1.5f;
                count = FloatToInt(dist * 15.0f);
                for (i = 0; i < count; i++) {
                    int kind = math_random_int_below(4);
                    Vec4 *rates = &hit_offset;
                    float scatter_radius;
                    float angle;

                    *(RatesAE900 *)rates->i = g_effect_default_rates;
                    local_normal.q = 0;
                    local_normal.f[0] = math_random_float_range(-0.5f * FRAME_AE900, 0.5f * FRAME_AE900) * scale;
                    local_normal.f[1] = math_random_float_range(-0.5f * FRAME_AE900, 0.5f * FRAME_AE900) * scale;
                    local_normal.f[2] = math_random_float_range(4.0f * FRAME_AE900, rates->f[kind]) * scale;
                    hit_normal.q = (VecQuad)local_normal.q;
                    scatter_radius = math_random_float_range(0.0f, kind == 1 ? 0.5f : 0.25f) * scale;
                    angle = math_random_angle();
                    local_normal.f[0] = FastCos(angle) * scatter_radius;
                    local_normal.f[1] = FastSin(angle) * scatter_radius;
                    local_normal.i[2] = 0;
                    FastVecAdd(&local_normal, &local_normal, &moby->pos);
                    local_normal.f[2] -= scatter_radius * FastCos(0.785398f);
                    hit_normal.f[2] -= scatter_radius * (8.0f * FRAME_AE900);
                    switch (kind) {
                    case 0: {
                        int packed_color = gfx_swap_packed_color_channels(0x1F101820, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        float drop_size = math_random_float_range(200000.0f, 300000.0f) * scale;
                        part_spawn_falling_drop(&local_normal, &hit_normal, packed_color, 0x101010, drop_size, math_random_int_range(150, 200), 0);
                        break;
                    }
                    case 1: {
                        int color_a = gfx_swap_packed_color_channels(0x3F081020, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        int color_b = gfx_swap_packed_color_channels(0x0F081020, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        part_spawn_falling_drop(&local_normal, &hit_normal, color_a, color_b, math_random_float_range(50000.0f, 100000.0f) * scale, 150, 1);
                        break;
                    }
                    case 2: {
                        int color;
                        int color_a;
                        int color_b;
                        float drop_size;
                        int roll = math_random_int_below(100);

                        color = 0x2F486078;
                        if (roll <= 39)
                            color = 0x5FF8F8F8;
                        color_a = gfx_swap_packed_color_channels(color, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        color_b = gfx_swap_packed_color_channels(0x0F000020, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        drop_size = scale * 150000.0f;
                        part_spawn_falling_drop(&local_normal, &hit_normal, color_a, color_b, drop_size, math_random_int_range(25, 37), 2);
                        break;
                    }
                    case 3: {
                        int color_a = math_lerp_int_fraction(0x7F000000, 0x7F182030, math_random_float_range(0.25f, 1.0f));
                        int color_b = math_lerp_int_fraction(0, 0x5F5F5F, math_random_float_range(0.5f, 1.0f));
                        float drop_size;

                        color_a = gfx_swap_packed_color_channels(color_a, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        color_b = gfx_swap_packed_color_channels(color_b, (&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level != 0);
                        vec_build_spherical_offset(&hit_normal, math_random_float_range(0.0f, 1.0f) * FRAME_AE900, angle, math_random_angle());
                        drop_size = math_random_float_range(200000.0f, 300000.0f) * scale;
                        part_spawn_falling_drop(&local_normal, &hit_normal, color_a, color_b, drop_size, math_random_int_range(200, 250), 3);
                        break;
                    }
                    }
                }
            }
            moby->bBC = 0;
            if ((&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level)
                PlayMobySound(3, 0, moby);
            else
                PlayMobySound(2, 0, moby);
            {
                CameraSystem *shake = &g_camera_l00;

                if (dist < 20.0f)
                    shake->shake[0].amplitude = 0.4f - dist * 0.0175f;
                else
                    shake->shake[0].amplitude = 0.4f - 20.0f * 0.0175f;
            }
            g_camera_l00.shake[0].frames_max = 0;
            g_camera_l00.shake[0].frames = 21;
            if ((&g_weapon_table_alt[g_item_slot_to_record[ITEM_34]])->level)
                moby_spawn_template_effect(&explosion_large, &moby->pos, 0, 0);
            else
                moby_spawn_template_effect(&explosion_small, &moby->pos, 0, 0);
            RemoveMobyFromIndexList(moby, g_moby_index_list_head);
            DeleteMoby(moby);
        } else {
            part_queue_ground_shadow(moby, 0.25f);
        }
    }
}
