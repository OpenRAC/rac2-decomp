/* pickup_update_interactive_us2, the USA v2.00 copy of pickup_update_interactive: the same C, where rename ship_update_parts becomes ship_update_parts_us2. */
#include "common.h"
#include "enums/text_id_us2.h"
#include "globals/hero_moby_default.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "globals/level_update_object.h"
#include "globals/sound_state_params.h"
#include "structs/vendor.h"
#include "structs/weapon_row.h"
#include "structs/gameplay/pickup_update_interactive.h"

/* Table search: walks the 8-byte records of g_sound_lookup_table until the key is
 * found or the -1 terminator is met, and stores the record's index and value. */
typedef void (*DrawCallback)(void *);
extern int g_current_game_mode_l00 __attribute__((sda));
extern char *g_ship_parts_l00[];
extern short g_robot_part_ids_c_l00[2] MACRO_ADDR;
extern unsigned int g_ship_parts_shown __attribute__((sda));
extern CameraSystem g_camera_l00;
extern char g_hero_position[];

extern HeroMobyDefault g_hero_moby_default;
extern int g_pickup_request_pending __attribute__((sda));
extern void ship_update_parts_us2(void *);
/* gfx_add_draw_callback_third in level 0; its address differs in levels 8, 9, 19 and 30. */
extern void gfx_draw_ground_shadow(void *);
extern int level_release_matching_resource(int);

/* The hero's current vehicle (+0x2BC) is class 0xD54 and not in state 253 or 254. An inline
   function reading the pointer once compiles differently (964 bytes); retail matches the
   expression repeated at each use. */
#define HERO_VEHICLE (*(unsigned char **)(g_hero_position + 0x2BC))
#define HERO_RIDING_D54() \
    (HERO_VEHICLE && *(short *)(HERO_VEHICLE + 0xAA) == 0xD54 && \
     (unsigned char)HERO_VEHICLE[0x20] != 254 && (unsigned char)HERO_VEHICLE[0x20] != 253)

/* Updates a pickup that glows and pulses its colour, and activates when the hero is near or riding vehicle class 0xD54. */
void pickup_update_interactive_us2(Moby *object) {
    Vec4 position;
    Vec4 offset;
    Vec4 angles;
    PickupVars *private = object->pvars;
    char **slot;
    int index;
    short key;
    char *spawn;
    unsigned int shade;
    int available;
    if (!g_current_game_mode_l00) ship_update_parts_us2(object);
    if ((unsigned char)object->in_view) {
        ((unsigned char *)private)[0xE] = (unsigned char)((unsigned char *)private)[0xE] + 2;
        key = g_robot_part_ids_c_l00[(g_ship_parts_shown >> 4) & 1];
        for (index = 0; g_ship_parts_l00[index]; index++) {
            slot = g_ship_parts_l00 + index;
            if (((Moby *)g_ship_parts_l00[index])->oclass == key) {
                shade = (int)(FastCos(IntToFloat((unsigned char)((unsigned char *)private)[0xE] - 128) * 0.024543693f) * 50.0f) + 140;
                *(unsigned int *)(*slot + 0x78) = shade | (shade << 8) | (shade << 16);
                *(unsigned short *)(*slot + 0x34) |= 0x10;
                break;
            }
        }
        gfx_register_overlay_draw_callback(render_environment_mapped_object, object);
        if (vec_distance_xy(object->position, g_camera_l00.pos) < 32.0f)
            gfx_add_draw_callback_first(gfx_draw_ground_shadow, object);
    }
    if (private->unk_0C != 0) {
        if (fast_vec_dist(object->position, &g_hero_position) > 6.1f && !HERO_RIDING_D54())
            private->unk_0C = 0;
    } else {
        if (vec_distance_xy(object->position, &g_hero_position) < 8.0f || HERO_RIDING_D54()) {
            if (fast_vec_dist(object->position, &g_hero_position) < 6.0f || HERO_RIDING_D54())
                private->unk_0C = 1;
        }
    }
    if (object->flags & MOBY_HIDDEN) private->unk_0C = 0;
    if (private->unk_0C) {
        available = TryClaimNotice(2, TEXT_ENTER_SHIP, 1) != 0;
        if ((g_pad_state.pressed & PAD_TRIANGLE) && available) {
            offset.q = 0;
            angles.q = 0;
            offset.f[0] = 1.48f;
            offset.f[1] = 2.64f;
            angles.f[0] = -0.021118486f;
            angles.f[1] = 0.0588176f;
            angles.f[2] = 1.2252212f;
            matrix_mul_vec3(&position, &offset, object->rot_rows);
            FastVecAdd(&position, &position, object->position);
            position.f[2] = coll_probe_ground_height_below(&position, 0, 0.5f);
            angles.f[2] = FastAddRotations(angles.f[2], object->rot[2]);
            spawn = (char *)((u8 *)&g_hero_moby_default + 0x70);
            qcopy(spawn, &position);
            qcopy(spawn + 0x10, &angles);
            level_release_matching_resource(2);
            *(short *)(spawn - 0x4A) = 0;
            g_pickup_request_pending = 1;
        }
    }
}

#define NOT_SDA __attribute__((section(".data")))

/* rac1-decomp src/core/001138A8.c: func_001138A8 */

/* The call must reach the compiler's builtin: its argument setup order differs from a plain call. */
