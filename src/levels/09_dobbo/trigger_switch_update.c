#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggerSwitchVars {
    /* 0x00 */ u8 pad_00[0xBE];
    /* 0xBE */ s8 unk_BE;
} TriggerSwitchVars;

extern s32 g_level_frame_count_l09 MACRO_ADDR;
extern CameraSystem g_camera_l09;
extern void dobbo_apply_setting_group(char *a0, char *a1, s32 a2, s32 a3);
extern void dobbo_apply_setting_by_index(char *a0, s32 a1, char *a2, s32 a3);

/* Decides whether the object is on (state 0: any of its four ids passes coll_point_inside_region against one
   of two positions; state 1: always) and, when that changed or +0x20 is still clear, records it
   and passes it to the ids of both of its lists. */
void trigger_switch_update(Moby *obj) {
    TriggerSwitchVars *vars;
    s32 *second_list;
    s32 i;
    s32 flag;
    s32 state;
    s32 v;
    VecQuad buf;

    if (g_level_frame_count_l09 >= 5) {
        vars = obj->pvars;
        obj->update_dist = 0xFF;
        flag = 0;
        if (vars->unk_BE != 0) {
            qcopy(&buf, g_camera_l09.pos);
        } else {
            qcopy(&buf, g_hero.motion.pos);
        }
        state = obj->behavior;
        if (state == 0) {
            for (i = 0; i < 4; i++) {
                v = ((s32 *)vars)[i];
                if (v != -1) {
                    if (coll_point_inside_region((char *)&buf, v) != 0) {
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
            if (obj->command == 0)
                goto update;
        } else {
            if (obj->command != 0)
                goto update;
        }
        if (obj->state != 0)
            return;
update:
        if (flag)
            obj->command = 1;
        else
            obj->command = 0;
        obj->state = obj->command + 1;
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
