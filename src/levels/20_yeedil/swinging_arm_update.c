#include "common.h"
#include "pvars/swinging_arm.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"

extern char *g_group_l20_member_table __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern void moby_destroy_with_explosion(char *);
extern void yeedil_wake_group_troopers(char *);

/* Runs the swinging arm (moby class 4584). It goes through its raise, drop and settle steps and keeps its linked object attached to it. */
void swinging_l20_arm_update(Moby *moby) {
    Vec4 up_offset, side_offset;
    unsigned int arm_state;
    SwingingArmVars *state = moby->pvars;
    Moby *linked = g_group_l20_member_table + (state->linked_index << 8);

    arm_state = moby->state;
    switch (arm_state) {
    case 0:
        if (state->tank_index>=0) state->tank=(char *)(g_group_l20_member_table+(state->tank_index<<8));
        else state->tank=0;
        moby_set_state(moby, 1, -1); break;
    case 1:
        if (flag_is_third_pending_set(linked)) {
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (g_moby_group_flags[(unsigned char)(s8)moby->mission+g_current_map_index*16]&0x80) {
            moby->rot[0]=fast_subtract_rotations(moby->rot[0], 1.57079649f);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 2:
        math_step_value_toward_target(moby->rot, &state->velocity, -1.57079649f, 0.000533295097f, 174.532944f, 290.888275f);
        if (moby->rot[0]<=-0.785398245f) {
            Moby *tank=state->tank;
            if (tank && tank->oclass==MOBY_CLASS_MEGACORP_HOVER_TANK && (unsigned char)(tank->state)!=0xFE && (unsigned char)(tank->state)!=0xFD)
                moby_destroy_with_explosion(tank);
        }
        if (moby->rot[0]<=-1.57079649f) { state->velocity=0; moby_set_state(moby, 3, -1); PlayMobySound(1, 0, moby); }
        break;
    case 3:
        math_step_value_toward_target(moby->rot, &state->velocity, -1.30899704f, 0.0174532942f, 0.000436332368f, 0.87266475f);
        if (moby->rot[0]>=-1.30899704f) { state->velocity=0; moby_set_state(moby, 4, -1); }
        break;
    case 4:
        math_step_value_toward_target(moby->rot, &state->velocity, -1.57079649f, 0.000436332368f, 0.17453295f, 2.90888262f);
        if (moby->rot[0]<=-1.57079649f) { state->velocity=0; moby_set_state(moby, 5, -1); PlayMobySound(1, 0, moby); }
        break;
    case 5:
        math_step_value_toward_target(moby->rot, &state->velocity, -1.48353004f, 0.0174532942f, 0.000436332368f, 0.87266475f);
        if (moby->rot[0]>=-1.48353004f) { state->velocity=0; moby_set_state(moby, 6, -1); }
        break;
    case 6:
        if (flag_set_first_pending(moby)) yeedil_wake_group_troopers(moby);
        math_step_value_toward_target(moby->rot, &state->velocity, -1.57079649f, 0.000436332368f, 0.17453295f, 2.90888262f);
        if (moby->rot[0]<=-1.57079649f) { state->velocity=0; moby_set_state(moby, 7, -1); PlayMobySound(1, 0, moby); }
        break;
    case 7:
        break;
    }
    {
        char *pos = linked->position;

        qcopy(pos, moby->position);
        vec_scale_to_length(&up_offset, moby->rot_rows[2], 5.7f);
        FastVecAdd(pos, pos, (char *)&up_offset);
        vec_scale_to_length(&side_offset, moby->rot_rows[1], 0.35f);
        FastVecAdd(pos, pos, (char *)&side_offset);
    }
}
