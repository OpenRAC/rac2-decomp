#include "common.h"
#include "structs/moby.h"
extern void swamp_monster_apply_damage(u8 *);
extern void swamp_monster_release_timers(u8 *);
extern void anim_start_blended(void *,int,int,int);
extern u8 *D_L01_001B255C_base[] __asm__("D_L01_001B255C") __attribute__((sda));
extern void swamp_monster_init_linked_body_part(u8 *);
extern void swamp_monster_spawn_splash(u8 *, int, int, int);
extern u8 *g_path_l01_table[];
extern int math_random_int_below(int);
extern void script_queue_keyed_request(int,int);
extern void moby_set_state(u8 *,int,int);
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void clamp_vector_length(void *,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern float fast_arc_tan(float,float);
extern float FastVecLength(void *);
extern float MobySpringTurn(void *,void *,float,float,float,float);
extern int point_in_path_xy(void *,void *,int);
extern s32 math_closest_point_on_polygon_edge(void *,void *,void *,int);
extern void moby_set_byte_on_group(int,int);
extern void SetDeathBits(void *,int,int);
extern void DeleteMoby(void *);

/* Steps the owner state, moving along its path and releasing expired objects.
 * Separate unit for the jump table and small-data entity-base access. */
/* Updates the Swamp Monster I eye. It moves, plays its animations and is removed when it is finished. */
void swamp_monster_eye_update(Moby *moby)
{
    u8 *state = moby->pvars;
    float offset[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float value;
    swamp_monster_apply_damage(moby);
    switch (moby->behavior) {
    case 0:
        swamp_monster_init_linked_body_part(moby);
        break;
    case 1:
        if (moby->anim_flags & 2) {
            if (moby->seq != 2 && !math_random_int_below(15)) {
                if (moby->next_seq != 2) anim_start_blended(moby,2,0,10);
            } else if (moby->next_seq != 1) anim_start_blended(moby,1,0,10);
        }
        if (*(int *)(state+0xBC)) {
            script_queue_keyed_request(*(int *)(state+0xD0),*(int *)(state+0xD8));
            if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
            moby_set_state(moby,0,5);
        }
        break;
    case 2:
        if (!math_random_int_below(5)) swamp_monster_spawn_splash(moby,3,10,1);
        if (moby->anim_flags & 2) {
            moby->flags &= 0xEFFF;
            if (moby->next_seq) anim_start_blended(moby,0,0,10);
            moby->anim_speed=0.0f;
            moby_set_state(moby,0,4);
        }
        break;
    case 3:
        if (!math_random_int_below(5)) swamp_monster_spawn_splash(moby,3,10,1);
        if (moby->anim_flags & 2) {
            moby->flags |= 0x1000;
            if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
            moby_set_state(moby,0,5);
        }
        break;
    case 4:
        if (*(int *)(state+0xBC)>0) {
            moby->anim_speed=1.0f;
            if (moby->next_seq) anim_start_blended(moby,0,0,10);
            moby_set_state(moby,0,3);
        }
        break;
    case 5:
        if (moby->anim_flags & 2) {
            if (moby->seq != 2 && !math_random_int_below(15)) {
                if (moby->next_seq != 2) anim_start_blended(moby,2,0,10);
            } else if (moby->next_seq != 1) anim_start_blended(moby,1,0,10);
        }
        {
            if (!*(int *)(state+0xBC)) qcopy(state+0x70,state+0x60);
            FastVecSub(offset,state+0x70,moby->position);
            clamp_vector_length(offset,offset,0.050000004f);
            FastVecAdd(moby->position,moby->position,offset);
            value=fast_arc_tan(*(float *)(state+0x80)-moby->position[0],*(float *)(state+0x84)-moby->position[1]);
            MobySpringTurn(moby,state+0xB8,value,0.001163553f,0.1f,0.10471977f);
            if (!*(int *)(state+0xBC)) {
                script_queue_keyed_request(*(int *)(state+0xD4),*(int *)(state+0xDC));
                moby->flags &= 0xEFFF;
                if (moby->next_seq != 3) anim_start_blended(moby,3,0,20);
                moby_set_state(moby,0,2);
            }
        }
        break;
    case 6:
        FastVecAdd(offset,moby->position,state+0x90);
        if (point_in_path_xy(offset,g_path_l01_table[*(int *)(state+0xA8)]+0x10,*(int *)g_path_l01_table[*(int *)(state+0xA8)]))
            qcopy(moby->position,offset);
        else {
            math_closest_point_on_polygon_edge(moby->position,offset,g_path_l01_table[*(int *)(state+0xA8)]+0x10,*(int *)g_path_l01_table[*(int *)(state+0xA8)]);
            FastVecSub(step,state+0x60,moby->position);
            vec_scale_to_length(step,step,0.033333335f);
            FastVecAdd(moby->position,moby->position,step);
        }
        value=FastVecLength(state+0x90)-0.0030555557f;
        if (value<0.0f) value=0.0f;
        vec_scale_to_length(state+0x90,state+0x90,value);
        if (*(float *)(state+0x20)<=0.0f && !math_random_int_below(4)) swamp_monster_spawn_splash(moby,3,10,1);
        if (moby->anim_flags&2) {
            if (*(float *)(state+0x20)<=0.0f) {
                moby->flags &= 0xEFFF;
                moby_set_state(moby,0,7);
            } else {
                moby->flags |= 0x1000;
                if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
                moby_set_state(moby,0,5);
            }
        }
        break;
    case 7:
        script_queue_keyed_request(*(int *)(state+0xD4),*(int *)(state+0xDC));
        if (*(int *)(state+0xB0)!=-1) moby_set_byte_on_group(*(int *)(state+0xB0),1);
        SetDeathBits(moby,0x200,3);
        if (*(int *)(state+0xCC)!=-1) DeleteMoby(D_L01_001B255C_base[0]+(*(int *)(state+0xCC)<<8));
        *(int *)(state+0xCC)=-1;
        DeleteMoby(moby);
        return;
    }
    swamp_monster_release_timers(moby);
}
