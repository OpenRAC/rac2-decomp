#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PulseGroupMobyColors2Vars {
    /* 0x00 */ u8 pad_00[0x128];
    /* 0x128 */ f32 color_a;
} PulseGroupMobyColors2Vars;

extern char *g_moby_l02_pool __attribute__((sda));
extern char *g_entity_group_lists[];
extern int moby_count_group_not_in_state(int, int);
extern float FastAddRotations(float, float);
extern u32 PulseColor(float, u32, u32);
extern void gfx_pack_render_command_fields(void *, u32, int, int, int);
extern u8 *D_L02_001B359C_tbl[] __asm__("D_L02_001B359C") __attribute__((sda));
extern float FastAddRotations(float, float);

/* Advances the group's pulse phase by pi/30, tints every moby of the object's group
   (and the child of each 0x873 moby) blue in state 7 or dim otherwise, then sets the
   pulsing color between COLOR1 and COLOR2 on the group's 0xAF9-0xAFD, 0xB03 and 0x873
   mobys. */
void pulse_group_moby_colors_pal(Moby *obj, u32 color1, u32 color2) {
    PulseGroupMobyColors2Vars *vars = obj->pvars;
    u16 *list;
    Moby *moby;
    char *child;

    if (moby_count_group_not_in_state(obj->group, -1) < 2)
        return;
    list = (u16 *)g_entity_group_lists[obj->group];
    vars->color_a = FastAddRotations(vars->color_a, 0.12566373f);
    do {
        moby = g_moby_l02_pool + ((*list & 0x7FFF) << 8);
        if (obj->state == 7) {
            if (moby->oclass != 0x896) {
                gfx_pack_render_command_fields(moby, PulseColor(vars->color_a, 0x5050DD, 0x505050),
                              14, 14, 14);
                if (moby->oclass == 0x873) {
                    child = moby->pvars;
                    gfx_pack_render_command_fields(*(void **)(child + 0x1C),
                                  PulseColor(vars->color_a, 0x5050DD, 0x505050),
                                  14, 14, 14);
                }
            }
        } else if (moby->oclass != 0x896) {
            gfx_pack_render_command_fields(moby, 0x505010, 14, 14, 14);
            if (moby->oclass == 0x873)
                gfx_pack_render_command_fields(*(void **)(moby->pvars + 0x1C), 0x505010, 14, 14, 14);
        }
        if (moby->oclass == 0xAF9 || moby->oclass == 0xAFA ||
            moby->oclass == 0xAFB || moby->oclass == 0xAFD ||
            moby->oclass == 0xAFC || moby->oclass == 0xB03 ||
            moby->oclass == 0x873) {
            if (moby->oclass == 0x873) {
                child = moby->pvars;
                *(u32 *)(*(char **)(child + 0x1C) + 0x78) =
                    PulseColor(vars->color_a, color1, color2);
            } else {
                moby->glow_color = PulseColor(vars->color_a, color1, color2);
            }
        }
    } while ((short)*list++ >= 0);
}



