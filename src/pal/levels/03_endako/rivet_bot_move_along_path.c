#include "common.h"
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"


extern void set_vector_unit_z(void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float ApproachValue(void *, float, float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern u8 g_sound_l03_slot_table[];
extern u32 func_31CFF8(void *a, void *b, u32 c);
extern u8 *g_moby_record_base __attribute__((sda));
extern u8 *g_entity_id_lists[];
typedef struct {
    u32 field00;
    u8 pad04[0x0C];
    u8 field10[1];
} Entry;
extern Entry *g_path_l03_entry_table[];
extern u8 g_status_flag_b[0x40] __attribute__((sda));

/* Projects the state position onto its path, clamps lateral displacement,
 * advances the path blend nearby, and maintains its movement sound. */
void rivet_bot_move_along_path_pal(Moby *moby) {
    EndakoPathActorVars *state = moby->pvars;
    u8 *entry = (u8 *)g_path_l03_entry_table[state->path];
    float delta[4], along[4], across[4], axis[4], point[4], scaled[4];
    float distance;
    float side;
    set_vector_unit_z(axis);
    FastVecSub(along, entry + 0x20, entry + 0x10);
    along[2] = 0;
    FastVecCross(across, along, axis);
    vec_scale_to_length(across, across, 1.0f);
    vec_scale_to_length(along, along, 1.0f);
    FastVecSub(delta, state->aim.position, entry + 0x10);
    delta[2] = 0;
    distance = FastVecDot(delta, across);
    if (distance > state->distance) distance = state->distance;
    else if (distance < -state->distance) distance = -state->distance;
    lerp_vector(point, entry + 0x10, entry + 0x20, state->path_distance);
    vec_scale_to_length(scaled, across, distance);
    FastVecAdd(point, point, scaled);
    FastVecSub(delta, state->aim.position, point);
    delta[2] = 0;
    side = FastVecDot(delta, along);
    if (vec_distance_xy(state->aim.position, point) < 6.0f) {
        float target = (side < 0.0f);
        ApproachValue(&state->path_distance, target, 0.020000001f);
    }
    if (fast_vec_dist(moby->position, point) >= 0.5f) {
        u8 *sound = g_sound_l03_slot_table + state->slot * 0x70;
        if (*(u8 **)(sound + 0x88) != moby || !sound[0x74])
            state->slot = PlayMobySound(0, 4, moby);
    } else {
        int slot = state->slot;
        if (slot != -1) {
            u8 *sound = g_sound_l03_slot_table + slot * 0x70;
            if (*(u8 **)(sound + 0x88) == moby && sound[0x74]) snd_stop_voice(slot);
        }
        state->slot = -1;
    }
    moby_l01_turn_toward_target_pal(moby, point);
    *(s32 *)&state->move.velocity[2] = 0;
}





