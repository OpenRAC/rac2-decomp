#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggerSwitchVars {
    /* 0x00 */ u8 pad_00[0xBE];
    /* 0xBE */ s8 unk_BE;
} TriggerSwitchVars;

extern s32 g_frame_l09_counter MACRO_ADDR;
extern char g_dobbo_target_point[];
extern char g_camera_l09_position[];
extern s32 func_325E78(char *a0, s32 a1);
extern void dobbo_apply_setting_group(char *a0, char *a1, s32 a2, s32 a3);
extern void dobbo_apply_setting_by_index(char *a0, s32 a1, char *a2, s32 a3);
typedef int Quadword __attribute__((mode(TI)));

/* Decides whether the object is on (state 0: any of its four ids passes func_325E78 against one
   of two positions; state 1: always) and, when that changed or +0x20 is still clear, records it
   and passes it to the ids of both of its lists. */
void trigger_switch_update(Moby *obj) {
    TriggerSwitchVars *vars;
    s32 *second_list;
    s32 i;
    s32 flag;
    s32 state;
    s32 v;
    Quadword buf;

    if (g_frame_l09_counter >= 5) {
        vars = obj->pvars;
        obj->update_dist = 0xFF;
        flag = 0;
        if (vars->unk_BE != 0) {
            qcopy(&buf, g_camera_l09_position);
        } else {
            qcopy(&buf, g_dobbo_target_point);
        }
        state = obj->behavior;
        if (state == 0) {
            for (i = 0; i < 4; i++) {
                v = ((s32 *)vars)[i];
                if (v != -1) {
                    if (func_325E78((char *)&buf, v) != 0) {
                        flag = 1;
                        break;
                    }
                }
            }
        } else {
            flag = 0;
            if (state == 1) {
                v = 1;
                flag = v;
            }
        }
        if (flag) {
            if (obj->unk_BC == 0)
                goto update;
        } else {
            if (obj->unk_BC != 0)
                goto update;
        }
        if (obj->state != 0)
            return;
update:
        if (flag)
            obj->unk_BC = 1;
        else
            obj->unk_BC = 0;
        obj->state = obj->unk_BC + 1;
        second_list = (s32 *)((char *)vars + 0x84);
        for (i = 0; i < 29; i++) {
            s32 id = ((s32 *)((char *)vars + 0x10))[i];
            if (id != -1) {
                dobbo_apply_setting_group(obj, vars, id, flag);
            }
        }
        for (i = 0; i < 14; i++) {
            s32 id = second_list[i];
            if (id != -1) {
                dobbo_apply_setting_by_index(obj, id, vars, flag);
            }
        }
    }
}
