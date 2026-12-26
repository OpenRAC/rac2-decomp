#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"
extern int trooper_spawn_parts(char *, int);
extern void anim_start_blended_pal(void *, int, int, int);

/* Creates the torso and leg parts if asked, then puts them on the trooper pose. Returns 0 if a part cannot be made. */
int trooper_spawn_parts_pal(char *moby_arg, int create_parts) {
    char *part;
    char *part_slot;
    Moby *moby = moby_arg;
    YeedilTrooperVars *state;
    char *work;
    int part_index;
    char *part_ptr;
    int six;
    int result;

    state = moby->pvars;
    if (create_parts != 0) {
        if ((char *)state->child_254 == 0) {
            part = (char *)CreateMoby(MOBY_CLASS_MEGACORP_TROOPER_TORSO);
            if (part == 0) {
                result = 0;
                return result;
            }
            moby_init_child_from_parent(part, moby);
            *(u16 *)(part + 0x7C) = 0x3FF;
            state->child_254 = part;
        }
        work = 0;
        part_slot = ((char *)&state->child_258);
        while ((int)work < 2) {
            if (*(u32 *)part_slot == 0) {
                part = (char *)CreateMoby(0xD66);
                if (part == 0) {
                    result = 0;
                    return result;
                }
                moby_init_child_from_parent(part, moby);
                *(u32 *)part_slot = (u32)part;
            }
            work++;
            part_slot += 4;
        }
    }
    work = (char *)moby_pack_handle(moby);
    if ((char *)state->child_254 != 0) {
        moby_transform_joint_to_world(moby, 0, state->child_254->position);
        state->child_254->rot[2] = FastAddRotations(moby->rot[2], state->gun_turn);
        refresh_moby_spatial_bounds((char *)state->child_254);
        moby_set_light_color((char *)state->child_254, work);
        if (state->child_254->next_seq != moby->next_seq) {
            anim_start_blended_pal((char *)state->child_254, moby->next_seq, moby->next_frame, 0x8);
        }
    }
    part_index = 0;
    six = 6;
    part_ptr = ((char *)&state->child_258);
    while (part_index < 2) {
        if (*(u32 *)part_ptr != 0) {
            moby_copy_joint_transform_to_object((char *)state->child_254, *(u32 *)part_ptr, part_index, (part_index == 1) ? six : 0);
            moby_set_light_color(*(u32 *)part_ptr, work);
        }
        part_index++;
        part_ptr += 4;
    }
    result = 1;
    return result;
}
