/* func_PAL_L20_0039FEA0, the PAL copy of func_L20_0039CF58: the same C, where 20 becomes 17 (three
 * func_L20_0039DB50 calls), 0.25f becomes 0.3f, `> 120` becomes `> 100`, and six callees take their
 * PAL names. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_trooper.h"
typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
typedef struct {
    unsigned char reserved_00[0x18];
    unsigned char enabled, count, kind;
    unsigned char reserved_1b[0x65];
    unsigned char payload[1];
} DispatchContext;
extern unsigned long moby_dispatch_action_by_kind(void *, DispatchContext *);
extern void trooper_setup_stats_target_pal(unsigned char *);
extern void DeleteMoby(void *);
extern void moby_set_state(unsigned char *, unsigned char, int);
extern unsigned char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void SetDeathBits_pal(void *, int, int);
extern void trooper_destroy_parts(char *);
extern void trooper_play_anim_with_torso(char *, int, int, float);
extern int flag_set_first_pending(unsigned char *);
extern void trooper_choose_target(char *);
extern void trooper_choose_stand_point(void *);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(int, float);
extern float FastDiffRots(float, float);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern void FastVecSub(void *, const void *, const void *);
extern void vec_scale_to_length(void *, const void *, float);
extern int PlayMobySound(int, int, char *);
extern unsigned char *moby_spawn_aimed_effect_pal(void *, void *, void *, float);
extern void trooper_update_body_pal(char *);
extern int g_hero_vehicle_mode[] __attribute__((sda));
extern int g_level_l20_progress_stage;

/* Per-frame update of the Megacorp trooper: it picks a target, walks, turns and shoots, and breaks apart when it is hit. */
void trooper_update_pal(Moby *object) {
    Vector position, velocity;
    YeedilTrooperVars *state = object->pvars;
    Moby *child;
    Moby *target;
    unsigned long flags;
    int mode, code, hand;
    unsigned int tick;
    float angle;
    {
        unsigned char *initial = state->child_254;
        if (initial) *(int *)(initial + 0x98) = 0;
    }
    trooper_setup_stats_target_pal(object);
    if (g_hero_vehicle_mode[0] == 2) {
        if (g_level_l20_progress_stage < 5) return;
        child = state->child_258;
        if (child) DeleteMoby(child);
        child = state->child_25C;
        if (child) DeleteMoby(child);
        child = state->child_254;
        if (child) DeleteMoby(child);
        DeleteMoby(object);
        return;
    }
    mode = object->behavior;
    if (mode == 1) {
        flags = moby_dispatch_action_by_kind(object, (DispatchContext *)((unsigned char *)state + 0x140));
        if ((flags & 1UL) == 1UL) {
            position.q = *(Quadword *)object->position;
            position.f[2] += 0.5f;
            SpawnExplosion_pal(&position, 0, 25, 20, 20, 20, 45, 0, mode, 0, 0, 0, 0.5f, 20.0f);
            SetDeathBits_pal(object, 0, 3);
            trooper_destroy_parts((char *)object);
        } else if ((flags & 2UL) == 2UL) {
            moby_set_state(object, 3, 0);
            trooper_play_anim_with_torso((char *)object, 0, 17, 0.0f);
        }
    }
    code = object->state;
    switch (code) {
    case 6:
        goto finished;
    case 2:
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(object)) {
            trooper_choose_target((char *)object);
            trooper_choose_stand_point(object);
            trooper_play_anim_with_torso((char *)object, 11, 17, 0.0f);
        }
        if (state->unk_11C <= state->unk_84) {
            unsigned char *aim_target = state->unk_200;
            angle = fast_arc_tan(*(float *)(aim_target + 0x10) - object->position[0],
                                  *(float *)(aim_target + 0x14) - object->position[1]);
            moby_start_effect_from_entry((int)object, angle);
            if (FastDiffRots(object->rot[2], angle) < 0.05235988274216652f)
                moby_set_state(object, 4, -1);
        } else {
            moby_l01_turn_toward_target_pal((char *)object, &state->unk_260);
        }
        break;
    case 4:
        if (flag_set_first_pending(object)) trooper_play_anim_with_torso((char *)object, 10, 17, 0.0f);
        state->unk_284 = fast_arc_tan(state->unk_1F0[0] - object->position[0],
                                                state->unk_1F0[1] - object->position[1]);
        tick = object->state_time % 20;
        if (tick == 0 || tick == 10) {
            hand = tick == 0 ? 4 : 0;
            moby_transform_joint_to_world(*(char **)(hand + (unsigned char *)state + 0x258), 0, (char *)&position);
            FastVecSub(&velocity, state->unk_1F0, &position);
            vec_scale_to_length(&velocity, &velocity, 0.3f);
            PlayMobySound(1, 0, state->child_254);
            moby_spawn_aimed_effect_pal(object, &velocity, &position, (float)((unsigned char *)state)[0x34]);
        }
        if (object->state_time > 100 || ((target = state->target) && (target->flags & MOBY_HIDDEN)))
            moby_set_state(object, 3, -1);
        break;
    }
    trooper_update_body_pal((char *)object);
    child = state->child_254;
    if (child) child->collision = child->pclass->collision;
finished:
    return;
}
