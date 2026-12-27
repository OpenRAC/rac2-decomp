#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(void *, int, int, int);

/* Creates the torso and leg parts if asked, then puts them on the trooper pose. Returns 0 if a part cannot be made. */
int trooper_spawn_parts_pal(char *moby_in, int create_parts) {
    Moby *part;
    char *leg_slot;
    Moby *moby = moby_in;
    YeedilTrooperVars *vars;
    char *work;
    int leg_index;
    char *leg_slot_ptr;
    int leg_blend;
    int result;

    vars = moby->pvars;
    if (create_parts != 0) {
        if ((char *)vars->child_254 == 0) {
            part = (char *)CreateMoby(MOBY_CLASS_MEGACORP_TROOPER_TORSO);
            if (part == 0) {
                result = 0;
                return result;
            }
            moby_init_child_from_parent(part, moby);
            part->parts_left = 0x3FF;
            vars->child_254 = part;
        }
        work = 0;
        leg_slot = ((char *)&vars->child_258);
        while ((int)work < 2) {
            if (*(u32 *)leg_slot == 0) {
                part = (char *)CreateMoby(MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2);
                if (part == 0) {
                    result = 0;
                    return result;
                }
                moby_init_child_from_parent(part, moby);
                *(u32 *)leg_slot = part;
            }
            work++;
            leg_slot += 4;
        }
    }
    work = (char *)moby_pack_handle(moby);
    if ((char *)vars->child_254 != 0) {
        moby_transform_joint_to_world(moby, 0, vars->child_254->position);
        vars->child_254->rot[2] = FastAddRotations(moby->rot[2], vars->gun_turn);
        refresh_moby_spatial_bounds(vars->child_254);
        moby_set_light_color(vars->child_254, work);
        if (vars->child_254->next_seq != moby->next_seq) {
            anim_start_blended_pal(vars->child_254, moby->next_seq, moby->next_frame, 0x8);
        }
    }
    leg_index = 0;
    leg_blend = 6;
    leg_slot_ptr = ((char *)&vars->child_258);
    while (leg_index < 2) {
        if (*(u32 *)leg_slot_ptr != 0) {
            moby_copy_joint_transform_to_object(vars->child_254, *(u32 *)leg_slot_ptr, leg_index, (leg_index == 1) ? leg_blend : 0);
            moby_set_light_color(*(u32 *)leg_slot_ptr, work);
        }
        leg_index++;
        leg_slot_ptr += 4;
    }
    result = 1;
    return result;
}
