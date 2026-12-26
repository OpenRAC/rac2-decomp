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

extern char *g_group_l20_member_table __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern void moby_destroy_with_explosion_pal(char *);
extern void yeedil_wake_group_troopers(char *);

/* Runs the swinging arm (moby class 4584). It goes through its raise, drop and settle steps and keeps its linked object attached to it. (PAL) */
void swinging_l20_arm_update_pal(Moby *obj) {
    Vec4 forward, side;
    unsigned int sel;
    SwingingArmVars *state = obj->pvars;
    Moby *target = g_group_l20_member_table + (state->linked_index << 8);

    sel = obj->state;
    switch (sel) {
    case 0:
        if (state->tank_index>=0) state->tank=(char *)(g_group_l20_member_table+(state->tank_index<<8));
        else state->tank=0;
        moby_set_state(obj, 1, -1); break;
    case 1:
        if (flag_is_third_pending_set(target)) {
            PlayMobySound(0, 0, obj);
            moby_set_state(obj, 2, -1);
        }
        if (g_moby_group_flags[(unsigned char)(s8)obj->mission+g_current_map_index*16]&0x80) {
            obj->rot[0]=fast_subtract_rotations(obj->rot[0], DEG(90));
            moby_set_state(obj, 6, -1);
        }
        break;
    case 2:
        math_step_value_toward_target(obj->rot, &state->velocity, -DEG(90), 0.000767945f, 251.32744f, 349.06592f);
        if (obj->rot[0]<=-DEG(45)) {
            Moby *other=state->tank;
            if (other && other->oclass==MOBY_CLASS_MEGACORP_HOVER_TANK && (unsigned char)(s8)other->state!=MOBY_FREE && (unsigned char)(s8)other->state!=MOBY_DELETED)
                moby_destroy_with_explosion_pal(other);
        }
        if (obj->rot[0]<=-DEG(90)) { state->velocity=0; moby_set_state(obj, 3, -1); PlayMobySound(1, 0, obj); }
        break;
    case 3:
        math_step_value_toward_target(obj->rot, &state->velocity, -PAL_TO_USA_SPEED(DEG(90)), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (obj->rot[0]>=-PAL_TO_USA_SPEED(DEG(90))) { state->velocity=0; moby_set_state(obj, 4, -1); }
        break;
    case 4:
        math_step_value_toward_target(obj->rot, &state->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (obj->rot[0]<=-DEG(90)) { state->velocity=0; moby_set_state(obj, 5, -1); PlayMobySound(1, 0, obj); }
        break;
    case 5:
        math_step_value_toward_target(obj->rot, &state->velocity, -DEG(85), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (obj->rot[0]>=-DEG(85)) { state->velocity=0; moby_set_state(obj, 6, -1); }
        break;
    case 6:
        if (flag_set_first_pending(obj)) yeedil_wake_group_troopers(obj);
        math_step_value_toward_target(obj->rot, &state->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (obj->rot[0]<=-DEG(90)) { state->velocity=0; moby_set_state(obj, 7, -1); PlayMobySound(1, 0, obj); }
        break;
    case 7:
        break;
    }
    {
        char *pos = target->position;

        qcopy(pos, obj->position);
        vec_scale_to_length(&forward, obj->rot_rows[2], 5.7f);
        FastVecAdd(pos, pos, (char *)&forward);
        vec_scale_to_length(&side, obj->rot_rows[1], 0.35f);
        FastVecAdd(pos, pos, (char *)&side);
    }
}
