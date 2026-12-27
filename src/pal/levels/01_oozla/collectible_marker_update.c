#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "globals/moby_entry.h"

extern CheckpointState g_level_checkpoint_l01;

#include "pvars/collectible_marker.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern MobyEntry *g_moby_pool_start_l01 __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_nibble_table[];

/* Pulses the object's grey colour until the player touches it (save nibble counter at
   g_moby_nibble_table) or its id is already collected; then marks it and its linked record active
   and plays sound 0x8A1 once. */
void collectible_marker_update_pal(Moby *obj) {
    f32 position[4] __attribute__((aligned(16)));
    CollectibleMarkerVars *vars = obj->pvars;
    f32 dist;
    s32 shade;
    u16 id;
    u32 color;
    if (!vars) return;
    vars->glow_phase = FastAddRotations(vars->glow_phase, PAL_SPEED(PER_SEC(DEG(360))));
    if (obj->state == 0) {
        moby_transform_joint_to_world(obj, 0, position);
        dist = vec_distance_xy(g_hero.motion.pos, position);
        vars->is_started = 0;
        if (g_hero.ground_moby == obj && g_hero.grounded_frames && dist < 0.5f) {
            u16 objectId;
            objectId = (u16)obj->uid;
            if (objectId & 1) {
                if (((g_moby_nibble_table[((s16)objectId >> 1) + (g_current_map_index[0] << 10)] >> 4) & 7) != 7)
                    g_moby_nibble_table[((s16)objectId >> 1) + (g_current_map_index[0] << 10)] += 16;
            } else {
                if ((g_moby_nibble_table[((s16)objectId >> 1) + (g_current_map_index[0] << 10)] & 7) != 7)
                    g_moby_nibble_table[((s16)objectId >> 1) + (g_current_map_index[0] << 10)] += 1;
            }
        }
        if (obj->mission != MISSION_NONE) {
            s32 nibble;
            id = (u16)obj->uid;
            if (g_level_checkpoint_l01.mobys.gone[(s16)id] != 0) goto activate;
            nibble = g_moby_nibble_table[((s16)id >> 1) + (g_current_map_index[0] << 10)];
            if ((id & 1) ? ((nibble >> 4) & 7) : (nibble & 7)) {
activate:
                obj->state = 1;
                obj->command = 1;
                if (vars->unk_00 != -1) g_moby_pool_start_l01[vars->unk_00].bytes[0xBC] = 1;
            }
        }
        shade = FloatToInt((FastSin(vars->glow_phase) * 4.0f - 3.0f) * 128.0f);
        if (shade > 128) shade = 128;
        else if (shade < 32) shade = 32;
        color = (shade << 8) | 0x80000000;
        obj->glow_color = (shade << 16) | color | shade;
    } else {
        if (!vars->is_started) {
            snd_play_from_class_bank(0, 0, obj, 0x8A1);
            vars->is_started = 1;
        }
        obj->glow_color = 0x80208010;
    }
}
