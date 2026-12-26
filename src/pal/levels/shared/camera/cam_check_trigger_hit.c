#include "names.h"
/* func_PAL_L00_0042C190, the PAL copy of func_L00_00426C78: the same C, where the count limit
   7 becomes 6, the timer 30 becomes 25, and the time record is scaled to 50 Hz. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
extern float FastVecDot(char *, char *);
extern float FastVecLength(char *);
extern float FastCos(float);
extern float FastSin(float);
extern float FastArcSin(float);
extern void FastVecScale(char *, char *, float);
extern void FastVecSub(char *, char *, char *);
extern char *FindIntersectingGridPrimitive(char *, float);
extern void follow_camera_turn_to_direction_at(char *, float, float);
extern void cam_reset_default(void);
extern int FastDecTimer(char *);
typedef struct { char *table; } Table_b0898;
extern Table_b0898 g_camera_def_table[] __attribute__((section(".sdata")));
extern int g_cam_trigger_skip_once __attribute__((sda));
extern char *g_follow_camera_object __attribute__((section(".data")));
extern unsigned int g_frame_counter[] __attribute__((section(".sdata")));
extern int g_current_map_index[] __attribute__((section(".sdata")));
typedef struct { char pad[0x190]; char *owner; char pad194[0x3C]; char axis[16]; } Global_6C78B;
extern Global_6C78B D_L00_001B8C80_6C78;
typedef struct { char pad[0x198]; unsigned short count; char pad19a[2]; unsigned int time; unsigned int flags; } Global_6C78C;
extern Global_6C78C D_0018C750_6C78;

typedef struct { char pad[0x20]; short count, active, timer; } TransitionState;
/* Counts the hero hits on a camera trigger: switches the camera when it is hit often enough (PAL: six
   hits, 25 frame timer), records the best time, and steers the camera back while the timer runs. */
int cam_check_trigger_hit_pal(char *trigger, Camera *other)
{
    float temp[4] __attribute__((aligned(16)));
    char v1[16] __attribute__((aligned(16)));
    char v2[16] __attribute__((aligned(16)));
    TransitionState *trans = *(TransitionState **)(g_camera_def_table[0].table + *(short *)(trigger + 0x84)*32 + 28);
    char *owner;
    char *hit;
    int type;
    int otherType, ownerType;
    float len, dot;
    if (g_cam_trigger_skip_once) { g_cam_trigger_skip_once = 0; return 0; }
    type = g_hero.camera_id;
    { int identity = *(short *)(trigger + 0x86);
    g_cam_trigger_skip_once = 0;
    if (type == identity || type == HERO_CAMERA_LOOK_WITH_WEAPON) {
        owner = g_follow_camera_object;
        otherType = other->id;
        if (otherType == 0 || otherType == 10 || otherType == 14 || otherType == 2) {
            ownerType = *(short *)(owner + 0x86);
            if (ownerType == 0 || ownerType == 10 || ownerType == 14 || ownerType == 2) {
                *(VecQuad *)temp = *(VecQuad *)&g_hero.motion;
                hit = FindIntersectingGridPrimitive((char *)temp, 0.25f);
                if (hit && (*(int *)(hit + 0x18) & 1)) return 0;
                trans->timer = 0;
                trans->active = 1;
                trans->count++;
                if (trans->count >= 6) {
                    if (*(short *)(owner + 0x86) == 0) *(char *)(trigger + 0x7C) = 5;
                    return 1;
                }
                temp[0] = FastCos(g_hero.motion.rot[2]);
                temp[1] = FastSin(g_hero.motion.rot[2]);
                temp[2] = 0;
                follow_camera_turn_to_direction_at((char *)temp, 0.06981317698955536f, temp[2]);
                goto timer;
            }
        }
        trans->count = 0;
        trans->active = 0;
        goto timer;
    }
    }
    trans->count = 0;
    if (trans->active != 0) {
        trans->active = 0;
        if (*(short *)(D_L00_001B8C80_6C78.owner + 0x86) == 0) {
            if (D_0018C750_6C78.count < 65535) ++D_0018C750_6C78.count;
            if (((int)g_frame_counter[0] * 5 + 2) / 6 > D_0018C750_6C78.time) D_0018C750_6C78.time = ((int)g_frame_counter[0] * 5 + 2) / 6;
            D_0018C750_6C78.flags = (D_0018C750_6C78.flags | (1U << g_current_map_index[0])) | 0x80000000U;
            dot = FastVecDot(D_L00_001B8C80_6C78.axis, D_L00_001B8C80_6C78.owner);
            FastVecScale((char *)temp, D_L00_001B8C80_6C78.axis, dot);
            FastVecSub(v1, D_L00_001B8C80_6C78.owner, (char *)temp);
            dot = FastVecDot(D_L00_001B8C80_6C78.axis, g_hero.moby->rot_rows);
            FastVecScale((char *)temp, D_L00_001B8C80_6C78.axis, dot);
            FastVecSub(v2, g_hero.moby->rot_rows, (char *)temp);
            len = FastVecLength(v2);
            if (len != 0.0f) {
                len *= FastVecLength(v1);
            }
            if (len != 0.0f) {
                dot = FastArcSin(FastVecDot(v2, v1) / len);
                if (1.3962636f <= 1.5707964f - dot) { cam_reset_default(); return 0; }
            }
            trans->timer = 25;
        }
    }
timer:
    if (trans->timer) {
        FastDecTimer((char *)&trans->timer);
        temp[0] = FastCos(g_hero.motion.rot[2]);
        temp[1] = FastSin(g_hero.motion.rot[2]);
        temp[2] = 0;
        follow_camera_turn_to_direction_at((char *)temp, 0.13962635397911072f, temp[2]);
    }
    return 0;
}
