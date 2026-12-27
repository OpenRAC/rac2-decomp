#include "common.h"
#include "pvars/grulch.h"
#include "enums/text_id.h"
#include "kill_counts.h"
#include "missions.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "structs/impact.h"
#include "pvars/effect_spawner.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hero.h"

extern CheckpointState g_level_checkpoint_l17;

/* This unit is built with -G8: every body here reaches a global through $gp. */

extern u8 *part_spawn_fading_l17(f32, s32, s32, s32);

extern f32 g_effect_spawner_seconds __attribute__((sda));

extern char *SpawnExplosion(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);

extern s32 g_hit_burst_piece_param __attribute__((sda));

extern s32 g_hit_burst_piece_table_c __attribute__((sda));

extern s32 g_hit_burst_piece_table_b __attribute__((sda));

extern s32 g_hit_burst_piece_table_a __attribute__((sda));

/* Counts the record's own timer down once, then hands the sub-object's four packed
   colour bytes and the measured scale to the level's own setter. */
/* Every so often creates a small light effect with its own colour and size, then waits and
   does it again (moby class 2477). */
void effect_spawner_update_l17(s32 moby)
{
    Moby *moby_addr = moby;
    EffectSpawnerVars *vars = moby_addr->pvars;
    u32 packed;
    s32 frames;
    f32 scale;

    if (moby_addr->state == 0) {

        moby_addr->update_dist = 0xFF;
        moby_addr->state_time = 1;
        moby_addr->state = 1;
    }
    {
        s32 remaining = (s32)moby_addr->state_time - 1;

        moby_addr->state_time = remaining;
        if ((u16)remaining != 0)
            return;
    }
    packed = vars->alpha << 24;
    packed |= vars->blue << 16;
    packed |= vars->green << 8;
    packed |= vars->red;
    scale = vars->scale * 210000.0f;
    frames = FloatToInt(g_effect_spawner_seconds * 60.0f);
    if (part_spawn_fading_l17(scale, moby_addr, packed, frames) != 0)
        moby_addr->state_time = FloatToInt(g_effect_spawner_seconds * 60.0f);
    else
        moby_addr->state_time = 1;
}

/* Sets the object's stage up: the first stage asks the level's own spawner for a child and
   gives up its handle, the second one only releases the handle. */
/* Waits until something hits it, then bursts into an effect and removes itself. */
void hit_burst_update_l17(Moby *moby)
{
    u8 state = moby->state;

    switch (state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010001, 0) != 0) {
            moby_set_state(moby, 2, -1);
            moby->hit_slot = 0xFF;
        }
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_hit_burst_piece_table_c, &g_hit_burst_piece_table_b, &g_hit_burst_piece_table_a,
                          0xFFFF, 0, g_hit_burst_piece_param, 0, 0xFFFF, 0xFF, 0);
        SpawnExplosion(moby->position, moby->scale * 10.0f, 0, 12, 10, 10, 10, 0, 0, 1, 0, 0, 0, 20.0f);
        DeleteMoby(moby);
        break;
    }
}

extern Moby *g_moby_pool_start_l17 __attribute__((sda));

extern float g_grulch_frame_scalar __attribute__((sda));
extern u8 g_grulch_init_bytes[4] __attribute__((sda));
extern CameraSystem g_camera_l17;
extern char g_str_returned_null[]; /* "returned null\n" */
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void STUB_printf(void *, ...);

/* Sets the state record up on the first update (the tuning block in field order), then
   handles damage and keeps a target, falling back to g_hero_moby when the record has none. */
/* Sets up a Smolgian creature the first time it updates (speeds, turn rates, timers),
   then checks for hits and picks the target it will chase. */
void grulch_init_state_check_hits(Moby *obj)
{
    GrulchVars *vars = obj->pvars;
    Impact *hit;
    u8 *target;
    int result;

    obj->alpha = 128;
    if (obj->state == 0) {
        float ground = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        float radius = obj->pclass->scale;

        obj->position[2] = ground;
        obj->scale = radius;
        qzero_nc(obj->rot);
        if (vars->linked_moby != -1) {
            obj->position[2] = g_moby_pool_start_l17[vars->linked_moby].position[2] + 1.4f;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            obj->collision = 0;
        }
        vars->ground_moby = 0;
        vars->fall_velocity = 0;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(4.0f);
        vars->info.is_living = 1;
        vars->reaction.state = 7;
        vars->reaction.behavior = 3;
        vars->reaction.small_anim = 9;
        vars->reaction.death_anim = 12;
        vars->reaction.tumble_anim = 15;
        vars->reaction.speed = PER_SEC(25);
        vars->reaction.rise_speed = PER_SEC(3);
        vars->reaction.gravity = PER_SEC_SQ(11);
        vars->reaction.fall_gravity = PER_SEC_SQ(20);
        vars->reaction.drag = PER_SEC_SQ(2);
        vars->reaction.radius = 0.35f;
        vars->reaction.height = 0.35f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.small_top_time = 6;
        vars->reaction.small_land_time = 11;
        vars->reaction.big_top_time = 6;
        vars->reaction.big_land_time = 11;
        vars->reaction.death_top_time = 6;
        vars->reaction.death_land_time = 11;
        MoveCtl_Init(&vars->step);
        vars->step.max_step_down = 2.5f;
        vars->step.max_step_up = 2.0f;
        vars->step.steps = FloatToInt(g_grulch_frame_scalar * 1024.0f);
        vars->step.radius = g_grulch_frame_scalar;
        vars->step.max_speed = vars->speed_bonus * (1.0f / 60.0f);
        if (vars->hero_position[3] != 12439.4f) {
            *(VecQuad *)vars->hero_position = *(VecQuad *)obj->position;
            vars->hero_position[3] = 12439.4f;
        }
        qcopy_nc(vars->wander.home, vars->hero_position);
        vars->wander.height = 0.5f;
        vars->timer_400 = math_random_int_range(120, 700);
        vars->timer_41C = 0;
        moby_copy_hero_light(obj);
        vars->full_scale = obj->scale;
        vars->fall_speed = vars->info.aim_height;
        vars->info.weight = 0;
        vars->timer_418 = 0;
        vars->unk_310 = g_grulch_init_bytes;
        vars->damage = (float)vars->info.damage;
        moby_set_state(obj, 1, 0);
        if (obj->next_seq)
            anim_start_blended(obj, 0, 0, 0);
        vars->partner = vars->linked_moby;
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l17.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = (u8 *)moby_get_hit(obj, 0x230000, 0);
    if (hit && hit->kind == 8) {
        obj->state = 9;
        obj->command = 4;
    }
    result = moby_apply_damage_to_object(obj, &vars->reaction, 0);
    if (result) {
        if (result == 5) {
            vars->reaction.spin[0] = 0.0f;
            vars->reaction.spin[1] = PER_SEC(DEG(2880));
        }
        moby_set_group_alert_flag_l17(obj);
    }
    vars->idle_count = weapon_select_aim_target(obj, -1, 15.0f, 3.0f, 0, 0);
    target = vars->aim.moby;
    if (!target) {
        STUB_printf(g_str_returned_null);
        target = g_hero.moby;
    }
    vars->target_408 = target;
}

/* The current level, read with the lw macro: absolute in ordinary flow, $gp in a
   delay slot. */
extern s32 g_current_map_index MACRO_ADDR;
/* Per-level save nibbles, 0x400 bytes a level, two object ids a byte. */
extern u8 g_moby_kill_counts[];
/* Per-level object flags, 16 bytes a level. */
extern u8 g_saved_mission_flags[];

/* Paths: a count, then 16-byte points from 0x10. */
extern LevelPath *g_paths_l17[];

extern s32 hero_set_move_state_l13(s32, s32);

/* target_pad_update's state record. */
typedef struct {
    s32 group;                  /* 0x0: handed to cam_start_path once, then -1 */
    f32 phase;                  /* 0x4: colour pulse angle */
    s32 cuboid;                 /* 0x8: IsPointInCuboid index, negative for none */
    s32 linked;                 /* 0xC: 0x100-byte record at g_moby_pool_start_l17, -1 for none */
    f32 speed;                  /* 0x10: given to the player block when nonzero */
} L17PadVars;

/* Pulses the object's colour. While the player block's target is this object it shows
   the lit colour and sets the player's status and speed; the first time (group set, id
   not collected, save nibble still zero) it also hands its group to cam_start_path,
   counts the id in its save nibble and passes the linked record to moby_switch.
   With the player inside its cuboid in mode 0x82 it calls hero_set_move_state_l13(6, 1). */
/* A glowing pad that pulses its colour and reacts when the player targets it. */
void target_pad_update(Moby *obj)
{
    L17PadVars *pad_vars = obj->pvars;
    s32 shade, nibble;
    u16 id;
    u8 *counter;

    pad_vars->phase = FastAddRotations(pad_vars->phase, PER_SEC(DEG(360)));
    shade = FloatToInt(FastSin(pad_vars->phase) * 128.0f);
    if (shade > 128)
        shade = 128;
    else if (shade < 32)
        shade = 32;
    switch (obj->state) {
    case 0:
        if (moby_enters_state(obj))
            obj->flags |= MOBY_GLOWS;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        moby_enters_state(obj);
        if (g_hero.ground_moby == obj) {
            if (pad_vars->group != -1) {
                id = (u16)obj->uid;
                if (!g_level_checkpoint_l17.mobys.gone[(s16)id]) {
                    nibble = KILL_COUNT_BYTE(id);
                    nibble = ((id & 1) ? nibble >> 4 : nibble) & 7;
                    if (!nibble) {
                        u16 slot;

                        cam_start_path(pad_vars->group);
                        slot = (u16)obj->uid;
                        if (slot & 1) {
                            counter = &KILL_COUNT_BYTE(slot);
                            if (((*counter >> 4) & 7) != 7)
                                *counter += 16;
                        } else {
                            counter = &KILL_COUNT_BYTE(slot);
                            if ((*counter & 7) != 7)
                                *counter += 1;
                        }
                        if (pad_vars->linked != -1)
                            moby_switch(&g_moby_pool_start_l17[pad_vars->linked], 1);
                        pad_vars->group = -1;
                    }
                }
            }
            ForceClaimNotice(12, TEXT_PRESS_AND_HOLD_TO_LAUNCH_THE_LEVITATOR, 1);
            obj->glow_color = (0x80 << 24) | (shade << 8);
            g_hero.levitator_timer = 2;
            if (pad_vars->speed != 0)
                g_hero.levitator_next_power = pad_vars->speed;
        } else
            obj->glow_color = (0x80 << 24) | shade;
        break;
    }
    if (pad_vars->cuboid >= 0 && IsPointInCuboid(g_hero.motion.pos, pad_vars->cuboid)
        && g_hero.state.current == HERO_STATE_LEVITATOR)
        hero_set_move_state_l13(HERO_STATE_FALL, 1);
}

/* switch_update_l17's state record. */
typedef struct {
    s32 path;                   /* 0x0: index into g_paths_l17, -1 for none */
    f32 marker;                 /* 0x4: point w values equal to it are cleared */
    s32 trigger;                /* 0x8: nonzero activates the object as well */
    f32 phase;                  /* 0xC: colour pulse angle */
} L17SwitchVars;

/* Starts at a random phase and goes straight to the active state when its level flag
   (g_saved_mission_flags, bit 0x80) is set; otherwise it pulses its grey until the player block
   targets it in state 0 or, with the trigger set, the flag becomes set. Activating sets
   the lit colour, plays sound 0 (from state 1 only) and clears the w of every point of
   its path that equals the marker. */
/* A glowing switch that pulses until the player targets it, then lights up and opens
   its path. */
void switch_update_l17(Moby *obj)
{
    L17SwitchVars *vars = obj->pvars;
    s32 shade;

    switch (obj->state) {
    case 0: {
        s32 level;

        vars->phase = math_random_angle();
        level = g_current_map_index;
        obj->position[2] -= 0.35f;
        if (MISSION_IS_DONE_ON(level, obj->mission)) {
            obj->command = 2;
            obj->glow_color = 0x80208020;
            obj->state = 2;
            if (vars->path != -1) {
                s32 i;

                for (i = 0; i < g_paths_l17[vars->path]->count; i++) {
                    if (g_paths_l17[vars->path]->points[i].w == vars->marker)
                        g_paths_l17[vars->path]->points[i].w = 0;
                }
            }
        } else
            obj->state = 1;
        break;
    }
    case 1:
        vars->phase = FastAddRotations(vars->phase, PER_SEC(DEG(360)));
        shade = FloatToInt((FastSin(vars->phase) * 4.0f - 3.0f) * 128.0f);
        if (shade > 128)
            shade = 128;
        else if (shade < 32)
            shade = 32;
        {
            u32 green = (shade << 8) | (0x80 << 24);

            obj->glow_color = ((shade << 16) | green) | shade;
        }
        if ((g_hero.ground_moby == obj && !g_hero.air_frames)
            || (vars->trigger && MISSION_IS_DONE(obj->mission))) {
            obj->state = 2;
            obj->command = 1;
            obj->glow_color = 0x80208020;
            PlayMobySound(0, 0, obj);
            if (vars->path != -1) {
                s32 i;

                for (i = 0; i < g_paths_l17[vars->path]->count; i++) {
                    if (g_paths_l17[vars->path]->points[i].w == vars->marker)
                        g_paths_l17[vars->path]->points[i].w = 0;
                }
            }
        }
        break;
    }
}
