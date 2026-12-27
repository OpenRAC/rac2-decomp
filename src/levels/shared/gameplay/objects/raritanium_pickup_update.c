#include "common.h"
#include "kill_counts.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/moby.h"
#include "structs/pad.h"
#include "pvars/raritanium_pickup.h"

extern CheckpointState g_level_checkpoint_l08;
extern u8 g_moby_kill_counts[];
extern int g_current_map_index[] __attribute__((sda));
typedef struct { int duration; int timer; float progress; } PickupState;
extern float g_hud_bar_threshold_l08 __attribute__((sda));
extern float g_raritanium_pickup_blend __attribute__((sda));
extern float g_raritanium_pickup_start_progress __attribute__((sda));
extern float g_raritanium_pickup_drain_scale __attribute__((sda));
extern float g_pickup_pull_scale __attribute__((sda));
extern int g_raritanium_pickup_timer __attribute__((sda));
extern void SpawnParticlesAndDrawGlowRings(u8 *object);

typedef struct { u8 p[0x8e]; short lock; } VData;
typedef struct { u8 p[0x31]; u8 held; u8 p2[2]; u16 flags; u8 p3[0x12]; float scale; } OView;
/* Updates a pickup (moby class 2458, Raritanium): it waits to be grabbed, is pulled towards the
   mining vehicle, then follows the hero while its amount drains, and disappears when used up. */
void raritanium_pickup_update(Moby *object)
{
    PickupState *vars = object->pvars;
    Moby *vehicle;
    VData *vehicle_vars;
    unsigned short pickup_id;
    float drain_step;
    float pull[4] __attribute__((aligned(16)));
    if (object->mission != MISSION_NONE) {
        pickup_id = (u16)object->uid;
        {
        int saved_bits;
        if (g_level_checkpoint_l08.mobys.gone[(short)pickup_id])
            goto kill;
        saved_bits = KILL_COUNT_BYTE_ON(g_current_map_index[0], pickup_id);
        if (pickup_id & 1) { if ((saved_bits >> 4) & 7) goto kill; }
        else if (saved_bits & 7) goto kill;
        }
    }
    switch (object->state) {
    case 0: {
        float value;
        object->update_dist = 255;
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
        vars->timer = vars->duration * 60;
        if (object->next_seq)
            anim_start_blended(object, 0, 0, 2);
        object->state = RARITANIUM_WAITS;
        value = coll_probe_ground_height_below(object->position, 0, 200.0f);
        if (value != 0.0f)
            object->position[2] = value;
        break;
    }
    case RARITANIUM_WAITS: {
        float value;
        vehicle = g_hero.ship_moby;
        if (vehicle == 0 || vehicle->oclass != MOBY_CLASS_MINING_VEHICLE ||
            vehicle->state == MOBY_FREE || vehicle->state == MOBY_DELETED ||
            g_hero.state.current != HERO_STATE_RIDE)
            return;
        vehicle_vars = vehicle->pvars;
        *(u8 **)((u8 *)vehicle_vars + 0x1b0) = object;
        value = vec_distance_xy(object->position, g_hero.motion.pos);
        if (value < *(float *)((u8 *)vehicle_vars + 0x68)) {
            *(float *)((u8 *)vehicle_vars + 0x68) = value;
            *(u8 **)((u8 *)vehicle_vars + 0x6c) = object;
        }
        if (!(value < g_hud_bar_threshold_l08) || !(g_pad_state.held & PAD_SQUARE))
            return;
        { Moby *activeVehicle = g_hero.ship_moby;
        if (activeVehicle == 0 || (activeVehicle->seq != 2 && activeVehicle->next_seq != 2))
            return; }
        FastVecSub(pull, g_hero.motion.pos, object->position);
        FastVecScale(pull, pull, 0.1f);
        pull[2] = 0;
        clamp_vector_length(pull, pull, g_pickup_pull_scale * PER_SEC(1));
        FastVecAdd(object->position, object->position, pull);
        if (!fast_dec_word_timer(&vars->timer))
            return;
        vehicle_vars->lock = 180;
        vars->timer = g_raritanium_pickup_timer;
        qcopy(object->position, g_hero.motion.pos);
        ((OView *)object)->held = 1;
        ((OView *)object)->flags = (((OView *)object)->flags & 0xfffe) | 0x800;
        vars->progress = g_raritanium_pickup_start_progress;
        if (object->next_seq != 1)
            anim_start_blended(object, 1, 0, 30);
        ((OView *)object)->scale = vars->progress * 2.0f;
        object->state = RARITANIUM_IS_DRAINED;
        break;
    }
    case RARITANIUM_IS_DRAINED: {
        float value;
        value = vars->progress;
        value += (1.0f - value) * g_raritanium_pickup_blend;
        vars->progress = value;
        object->anim_speed = value * 2.0f;
        qcopy(object->position, g_hero.motion.pos);
        if (fast_dec_word_timer(&vars->timer) || object->scale <= 0.0f) {
            drain_step = g_raritanium_pickup_drain_scale * object->pclass->scale;
            if (drain_step < object->scale || g_hero.state.control_mode == HERO_MODE_DYING ||
                g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
                g_hero.state.current == HERO_STATE_DYING ||
                g_hero.state.current == HERO_STATE_STAND_STILL) {
                object->scale -= drain_step;
            } else {
                g_current_map_index[3]++;
                { unsigned short pickup_id2 = (u16)object->uid;
                if (pickup_id2 & 1) {
                    u8 *saved_byte = &KILL_COUNT_BYTE_ON(g_current_map_index[0], pickup_id2);
                    if (((*saved_byte >> 4) & 7) != 7)
                        *saved_byte += 16;
                } else {
                    u8 *saved_byte = &KILL_COUNT_BYTE_ON(g_current_map_index[0], pickup_id2);
                    if ((*saved_byte & 7) != 7)
                        (*saved_byte)++;
                } }
kill:
                DeleteMoby(object);
                return;
            }
        }
        SpawnParticlesAndDrawGlowRings(object);
        break;
    }
    }
}
