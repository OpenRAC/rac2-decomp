#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"

#include "pvars/swinging_arm.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern Moby *g_moby_pool_start_l20 __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern void moby_destroy_with_explosion_pal(char *);
extern void yeedil_wake_group_troopers(char *);

/* Runs the swinging arm (moby class 4584). It goes through its raise, drop and settle steps and keeps its linked object attached to it. (PAL) */
void swinging_arm_update_l20_pal(Moby *moby) {
    Vec4 up_offset, side_offset;
    unsigned int arm_state;
    SwingingArmVars *state = moby->pvars;
    Moby *linked = &g_moby_pool_start_l20[state->linked_index];

    arm_state = moby->state;
    switch (arm_state) {
    case 0:
        if (state->tank_index>=0) state->tank=&g_moby_pool_start_l20[state->tank_index];
        else state->tank=0;
        moby_set_state(moby, 1, -1); break;
    case 1:
        if (flag_is_third_pending_set(linked)) {
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (g_moby_group_flags[(unsigned char)(s8)moby->mission+g_current_map_index*16]&0x80) {
            moby->rot[0]=fast_subtract_rotations(moby->rot[0], DEG(90));
            moby_set_state(moby, 6, -1);
        }
        break;
    case 2:
        math_step_value_toward_target(moby->rot, &state->velocity, -DEG(90), 0.000767945f, 251.32744f, 349.06592f);
        if (moby->rot[0]<=-DEG(45)) {
            Moby *other=state->tank;
            if (other && other->oclass==MOBY_CLASS_MEGACORP_HOVER_TANK && (unsigned char)(s8)other->state!=MOBY_FREE && (unsigned char)(s8)other->state!=MOBY_DELETED)
                moby_destroy_with_explosion_pal(other);
        }
        if (moby->rot[0]<=-DEG(90)) { state->velocity=0; moby_set_state(moby, 3, -1); PlayMobySound(1, 0, moby); }
        break;
    case 3:
        math_step_value_toward_target(moby->rot, &state->velocity, -PAL_TO_USA_SPEED(DEG(90)), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (moby->rot[0]>=-PAL_TO_USA_SPEED(DEG(90))) { state->velocity=0; moby_set_state(moby, 4, -1); }
        break;
    case 4:
        math_step_value_toward_target(moby->rot, &state->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (moby->rot[0]<=-DEG(90)) { state->velocity=0; moby_set_state(moby, 5, -1); PlayMobySound(1, 0, moby); }
        break;
    case 5:
        math_step_value_toward_target(moby->rot, &state->velocity, -DEG(85), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (moby->rot[0]>=-DEG(85)) { state->velocity=0; moby_set_state(moby, 6, -1); }
        break;
    case 6:
        if (flag_set_first_pending(moby)) yeedil_wake_group_troopers(moby);
        math_step_value_toward_target(moby->rot, &state->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (moby->rot[0]<=-DEG(90)) { state->velocity=0; moby_set_state(moby, 7, -1); PlayMobySound(1, 0, moby); }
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
