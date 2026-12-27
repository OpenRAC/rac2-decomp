/* pickup_update_interactive_pal, the PAL copy of pickup_update_interactive: the same C, where UpdateEquipmentPieces
   becomes update_equipment_pieces_pal; 0x2798 becomes 0x12ea. */
#include "common.h"
#include "globals/hero_moby_default.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/collision.h"

typedef struct PickupVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s16 unk_0C;
} PickupVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PickupUpdateInteractiveVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s16 unk_0C;
} PickupUpdateInteractiveVars;

typedef void (*DrawCallback)(void *);
extern int g_current_game_mode_l00 __attribute__((sda));
extern char *g_equipment_pieces_l00[];
extern short g_robot_part_ids_c_l00[2] MACRO_ADDR;
extern unsigned int g_equipment_bits __attribute__((sda));
extern CameraSystem g_camera_l00;
extern char g_hero_position[];

extern HeroMobyDefault g_hero_moby_default;
extern int g_pickup_request_pending __attribute__((sda));
extern void update_equipment_pieces_pal(void *);
extern void gfx_draw_ground_shadow(void *);
extern int level_release_matching_resource(int);

#define HERO_RIDING_D54() \
    ((*(unsigned char **)(g_hero_position + 0x2BC)) && *(short *)((*(unsigned char **)(g_hero_position + 0x2BC)) + 0xAA) == 0xD54 && \
     (unsigned char)(*(unsigned char **)(g_hero_position + 0x2BC))[0x20] != 254 && (unsigned char)(*(unsigned char **)(g_hero_position + 0x2BC))[0x20] != 253)

/* Updates an interactive pickup: pulses its glow, shows a prompt when the hero is close and
   spawns the item when the pad button is pressed. */
void pickup_update_interactive_pal(Moby *object) {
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
    if (!g_current_game_mode_l00) update_equipment_pieces_pal(object);
    if ((unsigned char)object->in_view) {
        ((unsigned char *)private)[0xE] = (unsigned char)((unsigned char *)private)[0xE] + 2;
        key = g_robot_part_ids_c_l00[(g_equipment_bits >> 4) & 1];
        for (index = 0; g_equipment_pieces_l00[index]; index++) {
            slot = g_equipment_pieces_l00 + index;
            if (((Moby *)g_equipment_pieces_l00[index])->oclass == key) {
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
    if (object->flags & 1) private->unk_0C = 0;
    if (private->unk_0C) {
        available = TryClaimNotice(2, 0x12ea, 1) != 0;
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
