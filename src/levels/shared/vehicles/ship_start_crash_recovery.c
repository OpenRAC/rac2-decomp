#include "common.h"
#include "structs/ship_flight.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/vehicles.h"
#include "globals/path_entry_entry_data.h"
/* Starts state 6, scales the object, and builds the affine basis used by the
 * level effect. The two tables use 32-byte slots and 256-byte model records. */
extern int g_ship_state __attribute__((sda));
extern int g_ship_crash_recovery_time __attribute__((sda));
extern int g_ship_transition_timer __attribute__((sda));
extern int g_black_fade_l05 MACRO_ADDR, g_white_fade_l05 MACRO_ADDR;
typedef struct { char pad[0x20]; int model; } ShipCrashRecoveryEntry;
typedef struct { char data[256]; } ModelRecord;
extern CameraDef *g_camera_defs_l05 MACRO_ADDR;
extern ModelRecord *g_moby_pool_start_l05 MACRO_ADDR;
extern char g_ship_scene_position[] __attribute__((aligned(16))) MACRO_ADDR;
extern char g_ship_scene_rotation[] __attribute__((aligned(16))) MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
/* Starts the ship's crash recovery. It remembers where the ship was and sets up the countdown before the ship is reset. */
void ship_start_crash_recovery(Camera *obj)
{
    VecQuad matrix[4];
    ShipCrashRecoveryEntry *entry;
    float scale;
    if (g_ship_state != SHIP_CRASHED) {
        PathEntryEntryData *slots = (PathEntryEntryData *)g_camera_defs_l05;
        ModelRecord *models = g_moby_pool_start_l05;
        {
            int index = obj->def_index;

            g_ship_state = SHIP_CRASHED;
            entry = slots[index].entry;
        }
        g_black_fade_l05 = 0;
        {
            int index = entry->model;

            g_white_fade_l05 = 0;
            space_explosion_allocate_slot(models[index].data + 0x10, 0, 1);
        }
        qcopy(g_ship_scene_position, obj->pos);
        scale = 1.0f;
        if (g_current_map_index == LEVEL_YEEDIL) scale = 2.0f;
        ship_update_record_transform(obj, scale);
        g_ship_transition_timer = g_ship_crash_recovery_time;
        qcopy(matrix, obj);
        qcopy(&matrix[1], obj->basis[1]);
        qcopy(&matrix[2], obj->basis[2]);
        qzero(&matrix[3]);
        ((float *)matrix)[3] = ((float *)matrix)[7] = ((float *)matrix)[11] = 0.0f;
        ((float *)matrix)[15] = 1.0f;
        mat_get_euler_angles(matrix, g_ship_scene_rotation);
    }
}
