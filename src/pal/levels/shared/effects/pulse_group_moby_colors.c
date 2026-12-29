#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"


#include "moby_classes.h"
#include "pvars/challenge_controller.h"
#include "structs/moby.h"
#include "pvars/ranged_enemy.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern char *g_moby_group_lists_l02[];
extern u32 PulseColor(float, u32, u32);

/* Advances the group's pulse phase by pi/30, tints every moby of the object's group
   (and the child of each 0x873 moby) blue in state 7 or dim otherwise, then sets the
   pulsing color between COLOR1 and COLOR2 on the group's 0xAF9-0xAFD, 0xB03 and 0x873
   mobys. */
void pulse_group_moby_colors_pal(Moby *obj, u32 color1, u32 color2) {
    ChallengeControllerVars *vars = obj->pvars;
    u16 *list;
    Moby *moby;
    ChallengeControllerVars *child;

    if (moby_count_group_not_in_state(obj->group, -1) < 2)
        return;
    list = (u16 *)g_moby_group_lists_l02[obj->group];
    vars->angles[0] = FastAddRotations(vars->angles[0], 0.12566373f);
    do {
        moby = &g_moby_pool_start_l02[*list & 0x7FFF];
        if (obj->state == 7) {
            if (moby->oclass != MOBY_CLASS_CHALLENGE_CONTROLLER) {
                gfx_pack_render_command_fields(moby, PulseColor(vars->angles[0], 0x5050DD, 0x505050),
                              14, 14, 14);
                if (moby->oclass == MOBY_CLASS_ROTATING_PIECE) {
                    child = moby->pvars;
                    gfx_pack_render_command_fields(child->restore_mode,
                                  PulseColor(vars->angles[0], 0x5050DD, 0x505050),
                                  14, 14, 14);
                }
            }
        } else if (moby->oclass != MOBY_CLASS_CHALLENGE_CONTROLLER) {
            gfx_pack_render_command_fields(moby, 0x505010, 14, 14, 14);
            if (moby->oclass == MOBY_CLASS_ROTATING_PIECE)
                gfx_pack_render_command_fields(((RangedEnemyVars *)moby->pvars)->blocks.parts, 0x505010, 14, 14, 14);
        }
        if (moby->oclass == 0xAF9 || moby->oclass == 0xAFA ||
            moby->oclass == 0xAFB || moby->oclass == 0xAFD ||
            moby->oclass == 0xAFC || moby->oclass == 0xB03 ||
            moby->oclass == MOBY_CLASS_ROTATING_PIECE) {
            if (moby->oclass == MOBY_CLASS_ROTATING_PIECE) {
                child = moby->pvars;
                *(u32 *)(child->restore_mode + 0x78) =
                    PulseColor(vars->angles[0], color1, color2);
            } else {
                moby->glow_color = PulseColor(vars->angles[0], color1, color2);
            }
        }
    } while ((short)*list++ >= 0);
}
