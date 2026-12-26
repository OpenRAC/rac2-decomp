#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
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
/* Checks every frame whether the hero is hitting a trigger the right way. Counts the hits, and after 7 in a row it fires the trigger. It also nudges the camera while a hit is in progress. */
int cam_check_trigger_hit(char *trigger_obj, char *other_obj)
{
    float scratch[4] __attribute__((aligned(16)));
    char dir_a[16] __attribute__((aligned(16)));
    char dir_b[16] __attribute__((aligned(16)));
    TransitionState *transition = *(TransitionState **)(g_camera_def_table[0].table + *(short *)(trigger_obj + 0x84)*32 + 28);
    char *owner;
    char *blocker;
    int hero_identity;
    int otherType, ownerType;
    float length_product, dot_value;
    if (g_cam_trigger_skip_once) { g_cam_trigger_skip_once = 0; return 0; }
    hero_identity = g_hero.camera_id;
    { int identity = *(short *)(trigger_obj + 0x86);
    g_cam_trigger_skip_once = 0;
    if (hero_identity == identity || hero_identity == HERO_CAMERA_LOOK_WITH_WEAPON) {
        owner = g_follow_camera_object;
        otherType = *(short *)(other_obj + 0x86);
        if (otherType == 0 || otherType == 10 || otherType == 14 || otherType == 2) {
            ownerType = *(short *)(owner + 0x86);
            if (ownerType == 0 || ownerType == 10 || ownerType == 14 || ownerType == 2) {
                *(VecQuad *)scratch = *(VecQuad *)&g_hero.motion;
                blocker = FindIntersectingGridPrimitive((char *)scratch, 0.25f);
                if (blocker && (*(int *)(blocker + 0x18) & 1)) return 0;
                transition->timer = 0;
                transition->active = 1;
                transition->count++;
                if (transition->count >= 7) {
                    if (*(short *)(owner + 0x86) == 0) *(char *)(trigger_obj + 0x7C) = 5;
                    return 1;
                }
                scratch[0] = FastCos(g_hero.motion.rot[2]);
                scratch[1] = FastSin(g_hero.motion.rot[2]);
                scratch[2] = 0;
                follow_camera_turn_to_direction_at((char *)scratch, 0.06981317698955536f, scratch[2]);
                goto timer;
            }
        }
        transition->count = 0;
        transition->active = 0;
        goto timer;
    }
    }
    transition->count = 0;
    if (transition->active != 0) {
        transition->active = 0;
        if (*(short *)(D_L00_001B8C80_6C78.owner + 0x86) == 0) {
            if (D_0018C750_6C78.count < 65535) ++D_0018C750_6C78.count;
            if (g_frame_counter[0] > D_0018C750_6C78.time) D_0018C750_6C78.time = g_frame_counter[0];
            D_0018C750_6C78.flags = (D_0018C750_6C78.flags | (1U << g_current_map_index[0])) | 0x80000000U;
            dot_value = FastVecDot(D_L00_001B8C80_6C78.axis, D_L00_001B8C80_6C78.owner);
            FastVecScale((char *)scratch, D_L00_001B8C80_6C78.axis, dot_value);
            FastVecSub(dir_a, D_L00_001B8C80_6C78.owner, (char *)scratch);
            dot_value = FastVecDot(D_L00_001B8C80_6C78.axis, g_hero.moby->rot_rows);
            FastVecScale((char *)scratch, D_L00_001B8C80_6C78.axis, dot_value);
            FastVecSub(dir_b, g_hero.moby->rot_rows, (char *)scratch);
            length_product = FastVecLength(dir_b);
            if (length_product != 0.0f) {
                length_product *= FastVecLength(dir_a);
            }
            if (length_product != 0.0f) {
                do { dot_value = FastArcSin(FastVecDot(dir_b, dir_a) / length_product); } while (0);
                if (1.3962636f <= 1.5707964f - dot_value) { cam_reset_default(); return 0; }
            }
            transition->timer = 30;
        }
    }
timer:
    if (transition->timer) {
        FastDecTimer((char *)&transition->timer);
        scratch[0] = FastCos(g_hero.motion.rot[2]);
        scratch[1] = FastSin(g_hero.motion.rot[2]);
        scratch[2] = 0;
        follow_camera_turn_to_direction_at((char *)scratch, 0.13962635397911072f, scratch[2]);
    }
    return 0;
}
