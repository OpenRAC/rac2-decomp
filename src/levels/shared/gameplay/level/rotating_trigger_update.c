#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotatingTriggerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 group_id;
} RotatingTriggerVars;

typedef struct { float v[4]; } TriggerPoint __attribute__((aligned(16)));
typedef u8 TriggerActor[0x100];
extern TriggerActor *g_moby_l18_table __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern u8 g_moby_group_flags[];
typedef struct { u8 p[0x464]; u8 x[1]; } Hist;
extern u8 g_trigger_l18_flags[];
extern int g_current_map_index;
extern float FastAddRotations(float, float), vec_distance_xy(void *, void *), FastSin(float);
extern int FloatToInt(float);
extern void moby_mark_table_entry_flagged(int), moby_set_flag_bit(void *, int);
extern void hero_detach_from_object(int), moby_set_group_enabled(int, int), moby_set_byte_on_group(int, int);
extern void level_capture_checkpoint_state(void *, void *);
extern int snd_play_from_class_bank(int, int, void *, int);

/* Activate the tagged linkage when the hero touches this rotating trigger. */
/* Per-frame update for moby class 3792 (a rotating trigger): it turns, glows, and switches on its linked objects when touched. */
void rotating_trigger_update(Moby *object)
{
    TriggerPoint point;
    RotatingTriggerVars *state = object->pvars;
    int touched, value;
    float distance;
    unsigned short id;
    u8 *counter; Hero *hero0;
    if (!state) return;
    state->unk_04 = FastAddRotations(state->unk_04, 0.10471977293491364f);
    if (object->state == 0) {
        moby_transform_joint_to_world(object, 0, &point);
        touched = 0;
        distance = vec_distance_xy(g_hero.motion.pos, &point);
        ((u8 *)state)[8] = 0;
        hero0 = &g_hero;
        if (hero0->ground_moby == object && hero0->grounded_frames &&
            distance < (object->scale * 0.5f) / *(float *)(((u8 *)object->pclass) + 0x24)) {
            touched = 1;
            if (!((u8 *)state)[0x10]) {
                unsigned short id2 = (u16)object->uid;
                if (id2 & 1) {
                    u8 *h = &g_moby_nibble_table[((short)id2 >> 1) + (g_current_map_index << 10)];
                    if (((*h >> 4) & 7) != 7) *h += 16;
                } else {
                    u8 *h = &g_moby_nibble_table[((short)id2 >> 1) + (g_current_map_index << 10)];
                    if ((*h & 7) != 7) (*h)++;
                }
            }
            if (((u8 *)state)[0x12]) moby_mark_table_entry_flagged(object->mission);
        }
        if (object->mission != MISSION_NONE && !((u8 *)state)[0x11]) {
            id = (u16)object->uid;
            if (((Hist *)g_trigger_l18_flags)->x[(short)id]) goto activate;
            { int n = g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
            if (id & 1) { if ((n >> 4) & 7) goto activate; }
            else if (n & 7) goto activate; }
        }
        if ((((u8 *)state)[0x13] && (g_moby_group_flags[object->mission + (g_current_map_index << 4)] & 0x80)) || touched) {
activate:
            object->state = 1;
            object->unk_BC = 1;
            if (*(int *)state != -1) moby_set_flag_bit(g_moby_l18_table[*(int *)state], 1);
            if (((u8 *)state)[9]) hero_detach_from_object(0);
            if (state->group_id != -1) {
                if (((u8 *)state)[0xB]) moby_set_group_enabled(state->group_id, ((u8 *)state)[0xB]);
                if (((u8 *)state)[0xA] != 255) moby_set_byte_on_group(state->group_id, ((u8 *)state)[0xA]);
            }
            if (((u8 *)state)[0x12] && touched) {
                if ((char)g_hero.vehicle_mode) {
                    u8 saved = (char)g_hero.vehicle_mode;
                    u8 *hero = g_hero.own_moby;
                    u8 *previous = g_hero.moby;
                    g_hero.vehicle_mode = HERO_AS_RATCHET;
                    g_hero.moby = hero;
                    level_capture_checkpoint_state(hero + 0x10, hero + 0xF0);
                    g_hero.vehicle_mode = saved;
                    g_hero.moby = previous;
                } else level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
            }
        }
        value = FloatToInt((FastSin(state->unk_04) * 4.0f - 3.0f) * 128.0f);
        if (value > 128) value = 128;
        else if (value < 32) value = 32;
        { u32 color = ((u32)value << 8) | 0x80000000U;
        object->glow_color = (((u32)value << 16) | color) | value; }
    } else {
        if (!((u8 *)state)[8]) {
            snd_play_from_class_bank(0, 0, object, 0x8A1);
            ((u8 *)state)[8] = 1;
        }
        object->glow_color = 0x80208010;
    }
}
