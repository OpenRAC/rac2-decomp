#include "common.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "pvars/rotating_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/hero.h"

extern CheckpointState g_level_checkpoint_l18;

typedef struct { float v[4]; } TriggerPoint __attribute__((aligned(16)));
typedef u8 TriggerActor[0x100];
extern TriggerActor *g_moby_pool_start_l18 __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern u8 g_moby_group_flags[];

extern int g_current_map_index;

/* Activate the tagged linkage when the hero touches this rotating trigger. */
void rotating_trigger_update_pal(Moby *object)
{
    TriggerPoint point;
    RotatingTriggerVars *vars = object->pvars;
    int touched, value;
    float distance;
    unsigned short id;
    u8 *counter; Hero *hero_state;
    if (!vars) return;
    vars->spin = FastAddRotations(vars->spin, PAL_SPEED(PER_SEC(DEG(360))));
    if (object->state == 0) {
        moby_transform_joint_to_world(object, 0, &point);
        touched = 0;
        distance = vec_distance_xy(g_hero.motion.pos, &point);
        vars->is_first_frame = 0;
        hero_state = &g_hero;
        if (hero_state->ground_moby == object && hero_state->grounded_frames &&
            distance < (object->scale * 0.5f) / object->pclass->scale) {
            touched = 1;
            if (!vars->is_done) {
                unsigned short id2 = (u16)object->uid;
                if (id2 & 1) {
                    u8 *h = &g_moby_nibble_table[((short)id2 >> 1) + (g_current_map_index << 10)];
                    if (((*h >> 4) & 7) != 7) *h += 16;
                } else {
                    u8 *h = &g_moby_nibble_table[((short)id2 >> 1) + (g_current_map_index << 10)];
                    if ((*h & 7) != 7) (*h)++;
                }
            }
            if (vars->marks_mission) moby_mark_table_entry_flagged(object->mission);
        }
        if (object->mission != MISSION_NONE && !vars->ignores_mission) {
            id = (u16)object->uid;
            if (g_level_checkpoint_l18.mobys.gone[(short)id]) goto activate;
            { int n = g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
            if (id & 1) { if ((n >> 4) & 7) goto activate; }
            else if (n & 7) goto activate; }
        }
        if ((vars->needs_mission && (g_moby_group_flags[object->mission + (g_current_map_index << 4)] & 0x80)) || touched) {
activate:
            object->state = 1;
            object->command = 1;
            if (vars->target_index != -1) moby_set_flag_bit(g_moby_pool_start_l18[vars->target_index], 1);
            if (vars->holds_hero) hero_detach_from_object(0);
            if (vars->group_id != -1) {
                if (vars->enabled) moby_set_group_enabled(vars->group_id, vars->enabled);
                if (vars->group_state != 255) moby_set_byte_on_group(vars->group_id, vars->group_state);
            }
            if (vars->marks_mission && touched) {
                if ((char)g_hero.vehicle_mode) {
                    u8 saved = (char)g_hero.vehicle_mode;
                    Moby *hero = g_hero.own_moby;
                    Moby *previous = g_hero.moby;
                    g_hero.vehicle_mode = HERO_AS_RATCHET;
                    g_hero.moby = hero;
                    level_capture_checkpoint_state((unsigned char *)hero->position, hero->rot);
                    g_hero.vehicle_mode = saved;
                    g_hero.moby = previous;
                } else level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
            }
        }
        value = FloatToInt((FastSin(vars->spin) * 4.0f - 3.0f) * 128.0f);
        if (value > 128) value = 128;
        else if (value < 32) value = 32;
        { u32 color = ((u32)value << 8) | 0x80000000;
        object->glow_color = (((u32)value << 16) | color) | value; }
    } else {
        if (!vars->is_first_frame) {
            snd_play_from_class_bank(0, 0, object, 0x8A1);
            vars->is_first_frame = 1;
        }
        object->glow_color = 0x80208010;
    }
}
