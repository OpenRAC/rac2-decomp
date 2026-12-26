#include "names.h"
/* func_PAL_L08_003D81E8, the PAL copy of func_L08_003D4190: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_L08_003D3EF8 becomes func_PAL_L08_003D7F30; scale D_L08_001B0370; wrap *(float *)(*(u8 **)(object + 0x24) + 0x24) (({e}) * 1.2. */
#include "common.h"
#include "structs/moby.h"
typedef int PickupQuad __attribute__((mode(TI)));
extern u8 g_moby_spawn_state_flags_b[];
extern u8 g_moby_nibble_table[];
extern int g_current_map_index[] __attribute__((sda));
/* Partial resident view through the last state field read here. */
typedef struct {
    u8 unknown00[0x80];
    PickupQuad position;
    u8 unknown90[0x17A0];
    u8 *vehicle;
    u8 unknown1834[0xA60];
    int mode;
    u8 unknown2298[4];
    int world;
} ResidentPrefix;
extern ResidentPrefix g_hero_state;
typedef struct { int duration; int timer; float progress; } PickupState;
extern int g_pad_pressed_flags[];
extern float g_hud_l08_bar_threshold __attribute__((sda));
extern float g_raritanium_pickup_blend __attribute__((sda));
extern float g_raritanium_pickup_start_progress __attribute__((sda));
extern float g_raritanium_pickup_drain_scale __attribute__((sda));
extern float g_pickup_pull_scale __attribute__((sda));
extern int g_raritanium_pickup_timer __attribute__((sda));
extern void anim_start_blended_pal(u8 *object, int bank, int anim, int frames);
extern float coll_probe_ground_height_below(void *position, int flags, float distance);
extern float vec_distance_xy(void *a, void *b);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecScale(void *out, void *a, float scale);
extern void clamp_vector_length(void *out, void *a, float magnitude);
extern void FastVecAdd(void *out, void *a, void *b);
extern int fast_dec_word_timer(int *timer);
extern void DeleteMoby(void *object);
extern void spawn_particles_and_draw_glow_rings_pal(u8 *object);

typedef struct { u8 p[0x464]; u8 x[1]; } Hist;
typedef struct { u8 p[0x8e]; short lock; } VData;
typedef struct { u8 p[0x31]; u8 held; u8 p2[2]; u16 flags; u8 p3[0x12]; float scale; } OView;
/* Updates a pickup (moby class 2458, Raritanium): it waits to be grabbed, is pulled towards the mining vehicle, then follows the hero while its amount drains, and disappears when used up (PAL: 50 Hz timings). */
void raritanium_pickup_update_pal(Moby *object)
{
    PickupState *data = object->pvars;
    Moby *vehicle;
    u8 *vehicle_data;
    unsigned short id;
    float cost;
    float movement[4] __attribute__((aligned(16)));
    if (object->mission != 255) {
        id = (u16)object->uid;
        {
        int n;
        if (((Hist *)g_moby_spawn_state_flags_b)->x[(short)id])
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
        object->flags |= 1;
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
        vehicle = g_hero_state.vehicle;
        if (vehicle == 0 || vehicle->oclass != MOBY_CLASS_MINING_VEHICLE ||
            vehicle->state == 254 || vehicle->state == 253 ||
            g_hero_state.mode != 0x31)
            return;
        vehicle_data = vehicle->pvars;
        *(u8 **)(vehicle_data + 0x1b0) = object;
        value = vec_distance_xy(object->position, &g_hero_state.position);
        if (value < *(float *)(vehicle_data + 0x68)) {
            *(float *)(vehicle_data + 0x68) = value;
            *(u8 **)(vehicle_data + 0x6c) = object;
        }
        if (!(value < g_hud_l08_bar_threshold) || !(*g_pad_pressed_flags & 0x80))
            return;
        { u8 *active_vehicle = g_hero_state.vehicle;
        if (active_vehicle == 0 || (active_vehicle[0x42] != 2 && active_vehicle[0x43] != 2))
            return; }
        FastVecSub(movement, &g_hero_state.position, object->position);
        FastVecScale(movement, movement, 0.1f);
        movement[2] = 0;
        clamp_vector_length(movement, movement, g_pickup_pull_scale * 0.020000001f);
        FastVecAdd(object->position, object->position, movement);
        if (!fast_dec_word_timer(&data->timer))
            return;
        ((VData *)vehicle_data)->lock = 180;
        data->timer = (((int)(g_raritanium_pickup_timer) * 5 + 2) / 6);
        qcopy(object->position, &g_hero_state.position);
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
        qcopy(object->position, &g_hero_state.position);
        if (fast_dec_word_timer(&data->timer) || object->scale <= 0.0f) {
            cost = g_raritanium_pickup_drain_scale * ((*(float *)(object->pclass + 0x24)) * 1.2f);
            if (cost < object->scale || g_hero_state.world == 20 ||
                g_hero_state.world == 25 ||
                g_hero_state.mode == 0x39 ||
                g_hero_state.mode == 0x6f) {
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
