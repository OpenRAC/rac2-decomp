#include "common.h"
#include "structs/path.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "pvars/beam_link_emitter.h"
#include "pvars/patrol_drone.h"
#include "pvars/record.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/audio.h"
#include "pvars/bomb_glove_shot.h"

extern int g_beam_slot_angle_x[] MACRO_ADDR;
extern int g_beam_slot_angle_y[] MACRO_ADDR;
extern int g_beam_slot_angle_z[] MACRO_ADDR;
extern int g_beam_slot_light_handle[] MACRO_ADDR;
extern int g_beam_slot_light_handle_alt[] MACRO_ADDR;
extern int g_beam_slot_third_value[] MACRO_ADDR;
extern int g_beam_slot_flag[] MACRO_ADDR;

extern void scale_vector_xyz_in_place(void *, void *, float);
extern float g_beam_slot_uv_scroll[16] MACRO_ADDR;
extern char g_beam_strip_buffers[][0x60];
extern int g_beam_slot_state_2[16] MACRO_ADDR;
extern unsigned char *g_sound_slot_ptrs[16][2];

extern void DrawDobboPairedGlowQuads(void *, int, int);
extern void DrawBeamLinkStrip(int, int, void *, int, int, int, int, int);

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_model_ptr_l09 __attribute__((sda));
extern int g_ripple_surfaces_l09 __attribute__((sda)), g_ripple_surface_count_l09 __attribute__((sda));
extern CollisionHit g_collision_hit_l09;
extern WeaponRow g_weapon_table_l09[];

/* Resident (boot) bodies that are placed in every level program: their addresses differ
   from level to level, so they are named by their boot catalogue name. */

/* same resident body, called here with three arguments */

/* Shared level-runtime bodies this file reaches: the eight-argument record
   starter and the two-argument record stepper. */
/* the sixteen-float record starter, called here for its live-record flag */

extern LevelPath *g_paths_l09[];

/* Level 09 table of track pointers, indexed by a record byte. */
extern short *g_moby_group_lists_l09[];

extern void beam_slot_clear_by_index(int);
extern void UpdateBeamLinkStrips(void *, int);
extern void DrawBeamLinks(Moby *);

extern MobList g_scene_playback_state;
extern int g_current_map_index __attribute__((sda));
extern void gfx_draw_state_nine_pulsing_quad(void *);

/* Walks the level's list of mobs like level_update_moby_list_effects; when the game state is 9 and the
   list's word at +0x30 is 1 it queues a callback. */
void mob_list_update_flags(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = g_scene_playback_state.mobs[i];

        if (mob != 0 && mob->oclass == 0xE29)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && mob->pvars != 0)
            moby_pulse_glow(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_DOBBO && g_scene_playback_state.mode == 1)
        gfx_add_draw_callback_first(gfx_draw_state_nine_pulsing_quad, *(void **)((char *)&g_scene_playback_state + 0x194));
}

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l09(Moby *obj) {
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
        (&g_weapon_table_l09[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_surfaces_l09, g_ripple_surface_count_l09, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->flight = 1;
            vec_clear_128(ctx->velocity);
            ctx->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l09.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l09 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l09.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left <= 0x121) {
                    model = g_collision_hit_l09.moby;
                    if (((int)model->update) != g_debris_model_ptr_l09 || model->oclass == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l09.point);
                        reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l09.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l09.point);
                    reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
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
void bomb_glove_shot_update_plain_l09(Moby *obj) {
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
    frame.packet.damage = (&g_weapon_table_l09[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->flight++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l09.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->time_left < 0x122) {
                model = g_collision_hit_l09.moby;
                if (((int)model->update) != g_debris_model_ptr_l09 || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l09.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l09.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l09.point);
                reflect_vector(&frame.velocity, ctx->velocity, &g_collision_hit_l09.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l09.normal, 1.0f);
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

/* Two-state gate on the record's byte 0x20. In state 0, as long as the live
   word the sub-object opens with is not -1, the record is stamped 0xFF, the
   shared eight-argument starter is run on the sub-object's track block and the
   record flips to state 1. In state 1 the sub-object's first float is scaled by
   2*pi/21600 (a per-frame 1/100 s turn rate) and folded into the record's own
   angle before its track block is stepped again. */
void turn_record_update(unsigned char *moby) {
    Moby *self = moby;
    RecordVars *vars = self->pvars;
    switch (self->state) {
    case 0:
        if (vars->tie_group == -1) {
            break;
        }
        {
            unsigned char stamp = 0xFF;
            self->update_dist = stamp;
        }
        BuildObjectAttachmentTransforms(self, (unsigned char *)vars + 0x30, 0x64, *(int *)((u8 *)vars + 0x4), vars->tie_group,
                          -1, 7, 0);
        vars->unk_C5A = 1;
        self->state = 1;
        break;
    case 1:
        self->rot[0] = FastAddRotations(
            self->rot[0], vars->unk_008 * DEG_PER_SEC(1));
        moby_update_attached_transforms(self, (unsigned char *)vars + 0x30);
        break;
    }
}

/* Two-state step of a scripted record: while the state byte is clear a random
   duration in 150..200 is drawn and the record is marked active; in the active
   state the stored duration becomes a signed angle (DEG_PER_SEC(1) is
   2*pi/21600) which the resident step body folds into the record's angle. */
void random_offset_anim_start_l09(Moby *moby) {
    MobyClass *type_data;
    AnimSeq *type_stats;
    if (moby->state != 0)
        return;
    type_data = moby->pclass;
    type_stats = type_data->seqs[0];
    anim_start_blended(moby, 0,
                  (int)((float)type_stats->nframes * ((float)((int)moby % 3) * 0.333f)), 1);
    moby_set_state(moby, 1, -1);
}

/* Same measured body as random_offset_anim_start_l09, at its own place in the level. */
void random_offset_anim_start_2_l09(Moby *moby) {
    MobyClass *type_data;
    AnimSeq *type_stats;
    if (moby->state != 0)
        return;
    type_data = moby->pclass;
    type_stats = type_data->seqs[0];
    anim_start_blended(moby, 0,
                  (int)((float)type_stats->nframes * ((float)((int)moby % 3) * 0.333f)), 1);
    moby_set_state(moby, 1, -1);
}

/* The record's state byte is a small switch, not an if/else chain: the retail
   compares it against 0 and 1 in turn and falls straight out for anything else.
   State 0 draws a random duration in 150..200 and marks the record active;
   state 1 converts the drawn duration to a signed angle and folds it into the
   record's angle through the resident step body. */
void random_turn_update(Moby *moby) {
    switch (moby->state) {
    case 0:
        moby->command = math_random_int_range(0x96, 0xC8);
        if (math_random_int_below(2) != 0) {
            moby->behavior = 1;
        }
        moby->state = 1;
        break;
    case 1:
        if (moby->behavior != 0) {
            moby->rot[1] = FastAddRotations(
                moby->rot[1], -((float)moby->command * DEG_PER_SEC(1)));
        } else {
            moby->rot[1] = FastAddRotations(
                moby->rot[1], (float)moby->command * DEG_PER_SEC(1));
        }
        break;
    }
}

/* Arms the sub-object: the halfword 10 at 0x24, the angle 10.0f, the word
   at 0xA4 copied to 0x8C, the byte 3, the scale 1.0f and the live byte 0x2F,
   then the resident four-argument starter on the record. */
void sub_object_arm_defaults(Moby *moby) {
    PatrolDroneVars *state = moby->pvars;

    state->info.health = 10.0f;
    state->info.max_health = 10;
    state->info.weight = 3;
    state->info.aim_height = 1.0f;
    state->info.unk_0F = 1;
    state->move.area_path = *(s32 *)&state->move.ground_normal[1];
    moby_set_state(moby, 0, 1);
}

/* Advances the object's saturation counter while it is below 0xFFFF and runs
   the resident two-call teardown on the sub-object; the counter's guard is an
   unsigned `x < 0xFFFF`, which cc1 prints as `0xFFFE < x`. */
void counter_tick_release_sounds(Moby *moby) {
    BeamLinkEmitterVars *vars = moby->pvars;
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    FastDecTimer(&vars->timer);
    fast_dec_byte_timer((unsigned short *)((unsigned char *)vars + 0x90));
}

extern LevelChunks g_level_chunks_l09;
extern void dobbo_handle_damage(unsigned char *);
Moby;
extern Moby *SpawnBeamLink(void *, void *, Moby *, Moby *,
                                           int, float, float, float);
extern int ReserveDobboPairSlot(unsigned char *, unsigned char *, int, int);

/* Updates the beam-link emitter; outside the region limits it does nothing. The mode byte at
   +0x95 can move it to state 1 or 0, then the state at +0x20 runs the cycle: 1 waits for the
   timer at +0x92, then moves to 2; 2 waits for the animation flag, reloads the timer, plays
   sound 2 and spawns three pairs of beam links (class 0xD09) at joints i and i + 1, keeping a
   pair only when both links spawned, then moves to 3; 3 waits for the timer and moves to 4; 4
   moves back to 1 once the animation flag is set; 5 does the same to 4; and 6 destroys the
   emitter in an explosion. Every state but 6 then steps the emitter's counter and timers. */
void UpdateBeamLinkEmitter(Moby *object)
{
    BeamLinkEmitterVars *state;
    Moby *first;
    Moby *second;
    Vec4 point, direction;
    int i;

    if (g_level_chunks_l09.count) {
        if (object->position[2] < g_level_chunks_l09.plane_points[0][2] && g_level_chunks_l09.current == 1)
            return;
        if (g_level_chunks_l09.plane_points[0][2] < object->position[2] && g_level_chunks_l09.current == 0)
            return;
        if (g_level_chunks_l09.count == 2) {
            if (g_level_chunks_l09.plane_points[1][2] < object->position[2] && g_level_chunks_l09.current == 1)
                return;
            if (object->position[2] < g_level_chunks_l09.plane_points[1][2] && g_level_chunks_l09.current == 2)
                return;
        }
    }
    state = object->pvars;
    dobbo_handle_damage(object);
    /* the jump table has entries 0 to 4; 0, 3 and 4 do nothing */
    switch (object->behavior) {
    case 0:
    case 3:
    case 4:
        break;
    case BEAM_EMITTER_IS_CALM:
        if (state->aim.found == 1) {
            state->color = state->on_color;
            moby_set_state(object, BEAM_EMITTER_WAITS, BEAM_EMITTER_FIGHTS);
        }
        break;
    case BEAM_EMITTER_FIGHTS:
        if (state->aim.found != 1 && object->state == BEAM_EMITTER_WAITS) {
            state->color = state->off_color;
            if (object->next_seq)
                anim_start_blended(object, 0, 0, 3);
            moby_set_state(object, 0, BEAM_EMITTER_IS_CALM);
        }
        break;
    }
    /* the jump table starts at state 0, which only steps the timers */
    switch (object->state) {
    case 0:
        break;
    case BEAM_EMITTER_WAITS:
        if (!state->timer) {
            if (object->next_seq != 1)
                anim_start_blended(object, 1, 0, 3);
            moby_set_state(object, BEAM_EMITTER_OPENS, -1);
        }
        break;
    case BEAM_EMITTER_OPENS:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            state->timer = state->on_frames;
            if (object->next_seq != 2)
                anim_start_blended(object, 2, 0, 3);
            PlayMobySound(2, 0, object);
            for (i = 0; i < 6; i += 2) {
                vec_scale_to_length(&direction, object->rot_rows, state->speed * (1.0f / 60.0f));
                moby_transform_joint_to_world(object, i, &point);
                first = (unsigned char *)SpawnBeamLink(&point, &direction,
                    (Moby *)object, 0, (i / 2) * state->delay_step + state->delay_start,
                    state->radius, (float)state->info.damage, state->max_distance);
                if (first && first->oclass == MOBY_CLASS_BEAM_LINK && first->state != MOBY_FREE && first->state != MOBY_DELETED) {
                    moby_transform_joint_to_world(object, i + 1, &point);
                    second = (unsigned char *)SpawnBeamLink(&point, &direction,
                        (Moby *)object, first,
                        (i / 2) * state->delay_step + state->delay_start,
                        state->radius, (float)state->info.damage, state->max_distance);
                    /* the first link's partner */
                    *(unsigned char **)(((unsigned char *)first->pvars) + 0x24) = second;
                    if (second && second->oclass == MOBY_CLASS_BEAM_LINK && second->state != MOBY_FREE &&
                        second->state != MOBY_DELETED)
                        ReserveDobboPairSlot(first, second, 1, 0);
                    else
                        DeleteMoby(first);
                }
            }
            moby_set_state(object, BEAM_EMITTER_HAS_FIRED, -1);
        }
        break;
    case BEAM_EMITTER_HAS_FIRED:
        if (!state->timer) {
            state->timer = state->off_frames;
            if (object->next_seq != 3)
                anim_start_blended(object, 3, 0, 3);
            moby_set_state(object, BEAM_EMITTER_CLOSES, -1);
        }
        break;
    case BEAM_EMITTER_CLOSES:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (object->next_seq)
                anim_start_blended(object, 0, 0, 3);
            moby_set_state(object, BEAM_EMITTER_WAITS, -1);
        }
        break;
    case BEAM_EMITTER_IS_HIT:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            state->color = state->on_color;
            state->timer = state->off_frames;
            if (object->next_seq != 3)
                anim_start_blended(object, 3, 0, 1);
            moby_set_state(object, BEAM_EMITTER_CLOSES, -1);
        }
        break;
    case BEAM_EMITTER_EXPLODES:
        SetDeathBits(object, 0, 3);
        moby_transform_joint_to_world(object, 6, &direction);
        FastVecSub(&point, &direction, object->position);
        SpawnExplosionEffects(object, &point, &direction, 0, 0, 10, 3, 16, 4, 2, 9, 1, -1, 15, 1, 1, -1, 0,
                      0x810001);
        PlayMobySound(3, 0, object);
        DeleteMoby(object);
        return;
    }
    counter_tick_release_sounds(object);
}

/* State block of a beam link (class 0xD09), at its +0x68. */
typedef struct {
    float direction[4];
    float velocity[4];
    Moby *owner;
    Moby *partner;
    float radius;
    float f2c;
    int timer;
    float max_distance;
    float duration_f;
    int hit_timer;
} DobboLinkState;

/* Fields shared by the beam link and its owner. */

/* Spawns a beam-link moby (class 0xD09) at the given position with a random rotation, the
   class scale and the given direction, owner, partner link, radius, range and duration. A spawn
   without a partner also sets byte 0xBC. Returns the moby, or NULL if none was available. */
Moby *SpawnBeamLink(void *position, void *direction, Moby *owner, Moby *partner,
                             int duration, float radius, float f2c, float max_distance)
{
    Moby *moby = (Moby *)CreateMoby(MOBY_CLASS_BEAM_LINK);
    DobboLinkState *state;

    if (moby) {
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->in_view = 1;
        state = moby->pvars;
        moby->rot[2] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[0] = math_random_angle();
        moby->scale = ((MobyClass *)moby->pclass)->scale;
        state->owner = owner;
        moby->flags |= 0x2200;
        qcopy(moby->position, position);
        qcopy(state->direction, direction);
        qzero(state->velocity);
        state->radius = radius;
        state->f2c = f2c;
        state->partner = partner;
        state->timer = duration;
        state->duration_f = IntToFloat(duration);
        state->max_distance = max_distance;
        moby->alpha = 0;
        /* stored as !partner: a plain 1 here is not what retail emits */
        if (!partner)
            moby->command = !partner;
        if (moby->next_seq)
            anim_start_blended(moby, 0, 0, 1);
        moby->in_view = 0;
        moby->anim_speed = 0.5f;
        moby->flags |= MOBY_HIDDEN;
        moby_set_state(moby, 0, -1);
    }
    return moby;
}

/* Steps the beam-link slot table once per frame. State 0 clears all sixteen slots. State 1 walks
   them: a slot whose first moby has been destroyed is released, a slot in state 4 is handed to
   beam_slot_clear_by_index, and any other live slot is handed to UpdateBeamLinkStrips and moves to state 4.
   If any slot was handed over, DrawBeamLinks is queued on the moby to draw the links. */
void UpdateBeamLinkSlots(Moby *moby)
{
    int i, count;
    int clearIndex;

    switch (moby->state) {
    case 0:
        for (clearIndex = 0; clearIndex < 16; clearIndex++) {
            g_beam_slot_state_2[clearIndex] = 0;
            g_sound_slot_ptrs[clearIndex][0] = 0;
            g_sound_slot_ptrs[clearIndex][1] = 0;
        }
        moby->state = 1;
        moby->update_dist = 255;
        break;
    case 1:
        count = 0;
        for (i = 0; i < 16; i++) {
            if (g_beam_slot_state_2[i] == 1) {
                if ((signed char)g_sound_slot_ptrs[i][0][0x20] < 0) {
                    g_sound_slot_ptrs[i][0] = 0;
                    g_beam_slot_state_2[i] = 0;
                    g_sound_slot_ptrs[i][1] = 0;
                }
            } else if (g_beam_slot_state_2[i] == 4) {
                beam_slot_clear_by_index(i);
            } else if (g_beam_slot_state_2[i]) {
                count++;
                UpdateBeamLinkStrips(g_sound_slot_ptrs[i][0], i);
                g_beam_slot_state_2[i] = 4;
            }
        }
        if (count)
            gfx_queue_draw_callback(DrawBeamLinks, moby);
        break;
    }
}

/* Starts a record slot: the first pass returns 1 when the id is already live
   in either half of a slot, the second takes the first free slot, fills its
   parallel tables and returns 1; 0 when every slot is taken. */
int ReserveDobboPairSlot(unsigned char *object, unsigned char *partner, int third, int fourth)
{
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        if (g_sound_slot_ptrs[i][0] == object)
            return 1;
        if (g_sound_slot_ptrs[i][1] == object)
            return 1;
    }
    for (j = 0; j < 16; j++) {
        if (g_sound_slot_ptrs[j][0] == 0) {
            g_sound_slot_ptrs[j][0] = object;
            g_sound_slot_ptrs[j][1] = partner;
            g_beam_slot_angle_x[j] = 0;
            g_beam_slot_angle_y[j] = 0;
            g_beam_slot_angle_z[j] = 0;
            g_beam_slot_light_handle[j] = -1;
            g_beam_slot_light_handle_alt[j] = -1;
            g_beam_slot_third_value[j] = third;
            g_beam_slot_flag[j] = fourth;
            g_beam_slot_uv_scroll[j] = 0;
            g_beam_slot_state_2[j] = 1;
            return 1;
        }
    }
    return 0;
}

/* Releases the first slot holding the id in either half: both halves and the
   slot's live word are cleared, and the two handles at 0x1B36E0 and 0x1B3720
   are given back to the shared release body. 1 when a slot was found. */

/* Same release at its own place in the level, on the id byte of a slot rather
   than a live id: both halves and the slot's live word are cleared and the two
   handles are given back. */

extern VecQuad g_sound_slot_matrices[][4];
extern VecQuad g_sound_slot_positions[];

/* Stores a new record for the link that holds object, copies both end positions and moves its
   state on (1 to 2, 4 to 3). Returns 1, or 0 when no link holds object. */
int UpdateBeamLinkRecord(unsigned char *object, void *src)
{
    VecQuad (*blocks)[4] = g_sound_slot_matrices;
    int i;

    for (i = 0; i < 16; i++) {
        if (g_sound_slot_ptrs[i][0] == object || g_sound_slot_ptrs[i][1] == object) {
            unsigned char **row;
            VecQuad *position;
            if (g_beam_slot_state_2[i] == 1)
                g_beam_slot_state_2[i] = 2;
            else if (g_beam_slot_state_2[i] == 4)
                g_beam_slot_state_2[i] = 3;
            FastMemCopy(blocks[i], src, 0x40);
            position = &blocks[i][3];
            row = g_sound_slot_ptrs[i];
            qcopy(position, row[0] + 0x10);
            qcopy(&g_sound_slot_positions[i], row[1] + 0x10);
            return 1;
        }
    }
    return 0;
}

/* Draws every active beam link whose bounding sphere is visible: a large and a small textured
   quad per link, with a per-link scroll offset that advances while game_is_playing() is true. */
void DrawBeamLinks(Moby *moby)
{
    Vec4 sphere, midpoint;
    int i, fade, x, y, big, small;
    char *small_tex;
    Vec2i *screen = moby->pvars;

    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    for (i = 0; i < 16; i++) {
        if (!g_sound_slot_ptrs[i][0] || !g_sound_slot_ptrs[i][1] || g_beam_slot_state_2[i] < 2)
            continue;

        FastVecAdd(&midpoint, g_sound_slot_ptrs[i][0] + 0x10, g_sound_slot_ptrs[i][1] + 0x10);
        sphere.q = midpoint.q;
        scale_vector_xyz_in_place(&midpoint, &sphere, 0.5f);
        sphere.f[3] = fast_vec_dist(g_sound_slot_ptrs[i][0] + 0x10, g_sound_slot_ptrs[i][1] + 0x10) * 0.5263158f;
        if (fast_bsphere_check(&sphere, 64.0f) == -1)
            continue;

        big = i * 2;
        small = big + 1;
        fade = g_sound_slot_ptrs[i][0][0x23];
        if (game_is_playing()) {
            g_beam_slot_uv_scroll[i] -= 0.2f;
            if (g_beam_slot_uv_scroll[i] <= -8.0f)
                g_beam_slot_uv_scroll[i] += 8.0f;
        }
        small_tex = g_beam_strip_buffers[small];
        DrawDobboPairedGlowQuads(g_sound_slot_ptrs[i][0], i, fade);
        y = screen->y + 63;
        x = screen->x + 63;
        DrawBeamLinkStrip(y, x, g_beam_strip_buffers[big], 128, 64, fade, i, -1);
        DrawBeamLinkStrip(y, x, small_tex, 48, 16, fade, i, math_random_int_range(1, 6));
    }
    gfx_append_vectors_to_packet(2, 0x47, 0x5340BUL, 0x42, 0x8000000044UL);
}

/* Samples the sub-object through the shared record starter and ramps the
   three floats it wrote into the object's 0x390/0x394/0x398 channels at 0.02
   per frame. When the sub-object's halfword 0x32A is clear and the starter
   reported no live record, the saved 0x324 word and 0x3EC float are put back
   and the 0x388 angle is negated. */
void sub_object_ramp_channels(Moby *moby) {
    PatrolDroneVars *vars = moby->pvars;
    float buf[4];
    float step = 0.02f;
    float keep = vars->keep;
    int save = vars->save;
    int live = Spline_AdvanceByDistance(
        g_paths_l09[vars->path], buf,
        &vars->save, &vars->keep, vars->wrap,
        vars->strafe_side);
    math_spring_float_to_goal(vars->point, &vars->velocity_x, buf[0], step, 0.2f,
                  0.0f);
    math_spring_float_to_goal(&vars->point[1], &vars->velocity_y, buf[1], step, 0.2f,
                  0.0f);
    math_spring_float_to_goal(&vars->point[2], &vars->velocity_z, buf[2], step, 0.2f,
                  0.0f);
    if (vars->wrap == 0 && live != 0) {
        vars->keep = keep;
        vars->save = save;
        vars->strafe_side = -vars->strafe_side;
    }
}

/* Sums the floats of a sixteen-byte-strided sample block, scales the total by
   the object's 0x38C and 0x3B0, and hands it to the shared record starter
   together with a zero pair it fills in; the three floats it wrote then ramp
   the object's 0x10/0x14/0x18 channels at 0.02 per frame. */

/* Feeds the sub-object two measured channel ramps, then, only in state 1 and
   only while the sub-object's halfword 0x3D4 is live, stamps it 0x104 and
   folds a 2.0943954 radian turn into its 0xF8 angle -- sign drawn from the
   resident two-way draw -- before the shared four-float ramp body runs on the
   block at 0x3D8. */
void sub_object_update_turn_ramps(unsigned char *moby) {
    Moby *self = moby;
    PatrolDroneVars *vars = self->pvars;
    moby_bob(moby, &vars->pitch_offset, &vars->pitch_speed, 0.25f, 0.06f, -1.0f);
    moby_wobble(self, &vars->roll_offset, &vars->roll_speed, 0.15f, 0.05f, 0.025f);
    if (self->state != 1)
        return;
    if (FastDecTimer(&vars->turn_delay) != 0) {
        float t = DEG(120);
        vars->turn_delay = 0x104;
        if (math_random_int_below(2) != 0)
            t = -t;
        vars->yaw_goal = FastAddRotations(self->rot[2], t);
    }
    math_spring_float_to_goal(&self->rot[2], &vars->yaw_speed, vars->yaw_goal, 0.003f, 0.2f,
                  0.02f);
}

/* Number of leading non-negative halfwords of the track the record's byte 0x21
   selects, counting the first negative one. The pointer has to walk itself
   (`v = *q; q++;`) inside a do/while: the indexed spelling rotates the two
   body instructions the other way and grows an induction-variable copy. */
int track_count_entries(Moby *moby) {
    short *q = g_moby_group_lists_l09[moby->group];
    int i = 0;
    int v;
    if (q == 0)
        return 0;
    do {
        v = *q;
        q++;
        i++;
    } while (v >= 0);
    return i;
}

/* Same counter step as counter_tick_release_sounds, followed by the sub-object's own
   two-track restart: track 0x412 only when its live word at 0x154 is clear,
   then tracks 0x428 and 0x426 unconditionally. */
void counter_tick_restart_tracks(Moby *moby) {
    PatrolDroneVars *vars = moby->pvars;
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    if (vars->aim.found == 0) {
        FastDecTimer(&vars->life);
    }
    fast_dec_byte_timer(&vars->shot_delay);
    FastDecTimer(&vars->attack_delay);
}
