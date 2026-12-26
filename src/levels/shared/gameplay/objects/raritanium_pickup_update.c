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
extern void anim_start_blended(u8 *object, int bank, int anim, int frames);
extern float coll_probe_ground_height_below(void *position, int flags, float distance);
extern float vec_distance_xy(void *a, void *b);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecScale(void *out, void *a, float scale);
extern void clamp_vector_length(void *out, void *a, float magnitude);
extern void FastVecAdd(void *out, void *a, void *b);
extern int fast_dec_word_timer(int *timer);
extern void DeleteMoby(void *object);
extern void SpawnParticlesAndDrawGlowRings(u8 *object);

typedef struct { u8 p[0x464]; u8 x[1]; } Hist;
typedef struct { u8 p[0x8e]; short lock; } VData;
typedef struct { u8 p[0x31]; u8 held; u8 p2[2]; u16 flags; u8 p3[0x12]; float scale; } OView;
/* Updates a pickup (moby class 2458, Raritanium): it waits to be grabbed, is pulled towards the
   mining vehicle, then follows the hero while its amount drains, and disappears when used up. */
void raritanium_pickup_update(Moby *object)
{
    PickupState *vars = object->pvars;
    Moby *vehicle;
    u8 *vehicle_vars;
    unsigned short pickup_id;
    float drain_step;
    float pull[4] __attribute__((aligned(16)));
    if (object->mission != 255) {
        pickup_id = (u16)object->uid;
        {
        int saved_bits;
        if (((Hist *)g_moby_spawn_state_flags_b)->x[(short)pickup_id])
            goto kill;
        saved_bits = g_moby_nibble_table[((short)pickup_id >> 1) + (g_current_map_index[0] << 10)];
        if (pickup_id & 1) { if ((saved_bits >> 4) & 7) goto kill; }
        else if (saved_bits & 7) goto kill;
        }
    }
    switch (object->state) {
    case 0: {
        float value;
        object->update_dist = 255;
        object->in_view = 0;
        object->flags |= 1;
        vars->timer = vars->duration * 60;
        if (object->next_seq)
            anim_start_blended(object, 0, 0, 2);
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
        vehicle_vars = vehicle->pvars;
        *(u8 **)(vehicle_vars + 0x1b0) = object;
        value = vec_distance_xy(object->position, &g_hero_state.position);
        if (value < *(float *)(vehicle_vars + 0x68)) {
            *(float *)(vehicle_vars + 0x68) = value;
            *(u8 **)(vehicle_vars + 0x6c) = object;
        }
        if (!(value < g_hud_l08_bar_threshold) || !(*g_pad_pressed_flags & 0x80))
            return;
        { u8 *activeVehicle = g_hero_state.vehicle;
        if (activeVehicle == 0 || (activeVehicle[0x42] != 2 && activeVehicle[0x43] != 2))
            return; }
        FastVecSub(pull, &g_hero_state.position, object->position);
        FastVecScale(pull, pull, 0.1f);
        pull[2] = 0;
        clamp_vector_length(pull, pull, g_pickup_pull_scale * 0.0166666675f);
        FastVecAdd(object->position, object->position, pull);
        if (!fast_dec_word_timer(&vars->timer))
            return;
        ((VData *)vehicle_vars)->lock = 180;
        vars->timer = g_raritanium_pickup_timer;
        qcopy(object->position, &g_hero_state.position);
        ((OView *)object)->held = 1;
        ((OView *)object)->flags = (((OView *)object)->flags & 0xfffe) | 0x800;
        vars->progress = g_raritanium_pickup_start_progress;
        if (object->next_seq != 1)
            anim_start_blended(object, 1, 0, 30);
        ((OView *)object)->scale = vars->progress * 2.0f;
        object->state = 2;
        break;
    }
    case 2: {
        float value;
        value = vars->progress;
        value += (1.0f - value) * g_raritanium_pickup_blend;
        vars->progress = value;
        object->anim_speed = value * 2.0f;
        qcopy(object->position, &g_hero_state.position);
        if (fast_dec_word_timer(&vars->timer) || object->scale <= 0.0f) {
            drain_step = g_raritanium_pickup_drain_scale * *(float *)(object->pclass + 0x24);
            if (drain_step < object->scale || g_hero_state.world == 20 ||
                g_hero_state.world == 25 ||
                g_hero_state.mode == 0x39 ||
                g_hero_state.mode == 0x6f) {
                object->scale -= drain_step;
            } else {
                g_current_map_index[3]++;
                { unsigned short pickup_id2 = (u16)object->uid;
                if (pickup_id2 & 1) {
                    u8 *saved_byte = &g_moby_nibble_table[((short)pickup_id2 >> 1) + (g_current_map_index[0] << 10)];
                    if (((*saved_byte >> 4) & 7) != 7)
                        *saved_byte += 16;
                } else {
                    u8 *saved_byte = &g_moby_nibble_table[((short)pickup_id2 >> 1) + (g_current_map_index[0] << 10)];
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
