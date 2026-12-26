#include "common.h"
#include "structs/moby.h"

extern char g_sound_state[];
typedef struct { char pad[0x33c]; char *object; int active; } Player10608;
extern Player10608 g_hero_state;
extern char g_str_object_debug_state[];
extern char *g_dobbo_point_table;
extern int g_collision_hit_object NOT_SDA;
extern float g_hit_test_radius __attribute__((sda));
extern void STUB_printf(void *, int, int);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void FastVecSub(void *, const void *, const void *);
extern void vec_scale_to_length(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern float fast_vec_dist(const void *, const void *);
extern int coll_test_point(void *, int, void *, float);
extern void parts_turn_to_target_angles(void *);
extern void part_spawn_below_object(void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
#define WORD(p,o) (*(int *)((char *)(p)+(o)))
#define FLOAT(p,o) (*(float *)((char *)(p)+(o)))
#define BYTE(p,o) (*(u8 *)((char *)(p)+(o)))
#define HALF(p,o) (*(short *)((char *)(p)+(o)))
typedef int Quad __attribute__((mode(TI)));
typedef struct { char pad[0x74]; u8 active; char gap[0x13]; char *owner; } SoundSlot;
#define SLOT(i) (D_00188660 + (i)*0x70)
#define SOUND_SLOT(i) ((SoundSlot *)SLOT(i))

/* Moves to the selected waypoint while ridden, then returns to its starting position. */
/* Update for moby class 3716, a moving platform. (Moves to the chosen waypoint while ridden and returns afterwards.) */
void UpdateReturningWaypointMover(Moby *object)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    char *slot;
    char *state = object->pvars;
    qcopy(old_position, object->position);
    qcopy(old_rotation, object->rot);
    switch (BYTE(object,0x20)) {
    case 0:
        *(Quad *)(state+0x80) = *(Quad *)object->position;
        FLOAT(state,0x64) *= 0.0166666675f;
        FLOAT(object,0x2c) *= 1.75f;
        if (WORD(state,0x60) == -1)
            STUB_printf(g_str_object_debug_state, HALF(object,0xaa), HALF(object,0xb2));
        WORD(state,0x6c) = -1;
        moby_set_state(object,1,-1);
        break;
    case 1:
        if (flag_set_first_pending(object)) {
            if (WORD(state,0x6c) != -1) {
                slot = SLOT(WORD(state,0x6c));
                if (*(char **)(slot+0x88) == object && BYTE(slot,0x74))
                    snd_stop_voice(WORD(state,0x6c));
            }
            WORD(state,0x6c) = -1;
        }
        slot = SLOT(WORD(state,0x6c));
        if (*(char **)(slot+0x88) != object || !BYTE(slot,0x74))
            WORD(state,0x6c) = PlayMobySound(1,4,object);
        if (WORD(state,0x60) != -1 && g_hero_state.object==object && g_hero_state.active)
            moby_set_state(object,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            if (WORD(state,0x6c) != -1) {
                slot = SLOT(WORD(state,0x6c));
                if (*(char **)(slot+0x88) == object && BYTE(slot,0x74))
                    snd_stop_voice(WORD(state,0x6c));
            }
            WORD(state,0x6c) = -1;
        }
        slot = SLOT(WORD(state,0x6c));
        if (*(char **)(slot+0x88) != object || !BYTE(slot,0x74))
            WORD(state,0x6c) = PlayMobySound(0,4,object);
        FastVecSub(delta,g_dobbo_point_table+WORD(state,0x60)*0x80+0x30,object->position);
        vec_scale_to_length(delta,delta,FLOAT(state,0x64));
        FastVecAdd(object->position,object->position,delta);
        if (fast_vec_dist(object->position,g_dobbo_point_table+WORD(state,0x60)*0x80+0x30)<=0.88f)
            moby_set_state(object,3,-1);
        break;
    case 3:
        if (flag_set_first_pending(object)) {
            if (WORD(state,0x6c) != -1) {
                slot = SLOT(WORD(state,0x6c));
                if (*(char **)(slot+0x88) == object && BYTE(slot,0x74))
                    snd_stop_voice(WORD(state,0x6c));
            }
            WORD(state,0x6c) = -1;
        }
        slot = SLOT(WORD(state,0x6c));
        if (*(char **)(slot+0x88) != object || !BYTE(slot,0x74))
            WORD(state,0x6c) = PlayMobySound(1,4,object);
        if (g_hero_state.object!=object)
            moby_set_state(object,4,-1);
        break;
    case 4: {
        if (flag_set_first_pending(object)) {
            if (WORD(state,0x6c) != -1) {
                if (SOUND_SLOT(WORD(state,0x6c))->owner == object && SOUND_SLOT(WORD(state,0x6c))->active)
                    snd_stop_voice(WORD(state,0x6c));
            }
            WORD(state,0x6c) = -1;
        }
        if (coll_test_point(object->position,0x10,object,g_hit_test_radius) && g_collision_hit_object)
            break;
        if (SOUND_SLOT(WORD(state,0x6c))->owner != object || !SOUND_SLOT(WORD(state,0x6c))->active)
            WORD(state,0x6c) = PlayMobySound(0,4,object);
        FastVecSub(delta,state+0x80,object->position);
        vec_scale_to_length(delta,delta,FLOAT(state,0x64));
        FastVecAdd(object->position,object->position,delta);
        if (fast_vec_dist(object->position,state+0x80)<=0.88f)
            moby_set_state(object,1,-1);
        break;
    }
    }
    parts_turn_to_target_angles(object);
    part_spawn_below_object(object);
    FastVecSub(delta,object->position,old_position);
    mat_combine_and_store(state+0x20,delta,old_rotation,object->rot);
}
