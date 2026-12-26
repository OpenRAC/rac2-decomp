#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"

extern CheckpointState g_level_l08_checkpoint;
/* raritanium_pickup_update_pal, the PAL copy of raritanium_pickup_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename SpawnParticlesAndDrawGlowRings becomes spawn_particles_and_draw_glow_rings_pal; scale g_raritanium_pickup_timer; wrap *(float *)(object->pclass + 0x24) (({e}) * 1.2. */
extern u8 g_moby_nibble_table[];
extern int g_current_map_index[] __attribute__((sda));
typedef struct { int duration; int timer; float progress; } PickupState;
extern float g_hud_l08_bar_threshold __attribute__((sda));
extern float g_raritanium_pickup_blend __attribute__((sda));
extern float g_raritanium_pickup_start_progress __attribute__((sda));
extern float g_raritanium_pickup_drain_scale __attribute__((sda));
extern float g_pickup_pull_scale __attribute__((sda));
extern int g_raritanium_pickup_timer __attribute__((sda));
extern void anim_start_blended_pal(u8 *object, int bank, int anim, int frames);
extern void spawn_particles_and_draw_glow_rings_pal(u8 *object);

typedef struct { u8 p[0x8e]; short lock; } VData;
typedef struct { u8 p[0x31]; u8 held; u8 p2[2]; u16 flags; u8 p3[0x12]; float scale; } OView;
/* Updates a pickup (moby class 2458, Raritanium): it waits to be grabbed, is pulled towards the mining vehicle, then follows the hero while its amount drains, and disappears when used up (PAL: 50 Hz timings). */
void raritanium_pickup_update_pal(Moby *object)
{
    PickupState *data = object->pvars;
    Moby *vehicle;
    VData *vehicle_data;
    unsigned short id;
    float cost;
    float movement[4] __attribute__((aligned(16)));
    if (object->mission != MISSION_NONE) {
        id = (u16)object->uid;
        {
        int n;
        if (g_level_l08_checkpoint.mobys.gone[(short)id])
            goto kill;
        n = g_moby_nibble_table[((short)id >> 1) + (g_current_map_index[0] << 10)];
        if (id & 1) { if ((n >> 4) & 7) goto kill; }
        else if (n & 7) goto kill;
        }
    }
    switch (object->state) {
    case 0: {
        float value;
        object->update_dist = 255;
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
        data->timer = data->duration * 50;
        if (object->next_seq)
            anim_start_blended_pal(object, 0, 0, 2);
        object->state = 1;
        value = coll_probe_ground_height_below(object->position, 0, 200.0f);
        if (value != 0.0f)
            object->position[2] = value;
        break;
    }
    case 1: {
        float value;
        vehicle = g_hero.ship_moby;
        if (vehicle == 0 || vehicle->oclass != MOBY_CLASS_MINING_VEHICLE ||
            vehicle->state == MOBY_FREE || vehicle->state == MOBY_DELETED ||
            g_hero.state.current != HERO_STATE_RIDE)
            return;
        vehicle_data = vehicle->pvars;
        *(u8 **)((u8 *)vehicle_data + 0x1b0) = object;
        value = vec_distance_xy(object->position, (VecQuad *)g_hero.motion.pos);
        if (value < *(float *)((u8 *)vehicle_data + 0x68)) {
            *(float *)((u8 *)vehicle_data + 0x68) = value;
            *(u8 **)((u8 *)vehicle_data + 0x6c) = object;
        }
        if (!(value < g_hud_l08_bar_threshold) || !(g_pad_state.held & PAD_SQUARE))
            return;
        { Moby *active_vehicle = g_hero.ship_moby;
        if (active_vehicle == 0 || (active_vehicle->seq != 2 && active_vehicle->next_seq != 2))
            return; }
        FastVecSub(movement, (VecQuad *)g_hero.motion.pos, object->position);
        FastVecScale(movement, movement, 0.1f);
        movement[2] = 0;
        clamp_vector_length(movement, movement, g_pickup_pull_scale * PAL_SPEED(PER_SEC(1)));
        FastVecAdd(object->position, object->position, movement);
        if (!fast_dec_word_timer(&data->timer))
            return;
        vehicle_data->lock = 180;
        data->timer = PAL_FRAMES(g_raritanium_pickup_timer);
        qcopy(object->position, (VecQuad *)g_hero.motion.pos);
        ((OView *)object)->held = 1;
        ((OView *)object)->flags = (((OView *)object)->flags & 0xfffe) | 0x800;
        data->progress = g_raritanium_pickup_start_progress;
        if (object->next_seq != 1)
            anim_start_blended_pal(object, 1, 0, 30);
        ((OView *)object)->scale = data->progress * 2.0f;
        object->state = 2;
        break;
    }
    case 2: {
        float value;
        value = data->progress;
        value += (1.0f - value) * g_raritanium_pickup_blend;
        data->progress = value;
        object->anim_speed = value * 2.0f;
        qcopy(object->position, (VecQuad *)g_hero.motion.pos);
        if (fast_dec_word_timer(&data->timer) || object->scale <= 0.0f) {
            cost = g_raritanium_pickup_drain_scale * (object->pclass->scale * 1.2f);
            if (cost < object->scale || g_hero.state.control_mode == HERO_MODE_DYING ||
                g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
                g_hero.state.current == HERO_STATE_DYING ||
                g_hero.state.current == HERO_STATE_STAND_STILL) {
                object->scale -= cost;
            } else {
                g_current_map_index[3]++;
                { unsigned short id2 = (u16)object->uid;
                if (id2 & 1) {
                    u8 *h = &g_moby_nibble_table[((short)id2 >> 1) + (g_current_map_index[0] << 10)];
                    if (((*h >> 4) & 7) != 7)
                        *h += 16;
                } else {
                    u8 *h = &g_moby_nibble_table[((short)id2 >> 1) + (g_current_map_index[0] << 10)];
                    if ((*h & 7) != 7)
                        (*h)++;
                } }
kill:
                DeleteMoby(object);
                return;
            }
        }
        spawn_particles_and_draw_glow_rings_pal(object);
        break;
    }
    }
}
