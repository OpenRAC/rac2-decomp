#include "names.h"
/* func_US2_L01_003C1CA8, the USA v2.00 copy of func_L01_003C08A0: the same C, without the debug print. */
#include "common.h"
#include "structs/hero.h"

extern int SetHeroMoveState_us2(int, int);
extern void set_hero_animation(int, int, float);
extern void moby_transform_joint_to_world(void *, int, void *);
extern void FastVecSub(void *, void *, void *), vec_clamp_length(void *, float);
extern void FastVecAdd(void *, void *, void *), vec_clear_128(void *);

/* Drags the hero along with the swamp monster's joint while it holds him in its grip. */
void swamp_monster_hold_hero_us2(char *object)
{
    Hero *hero = &g_hero;
    struct L01_003C08A0_S {
        float x;
        float y;
        float z;
    } joint_position;
    float offset[4];
    int saved_flag;

    if (hero->state.current != HERO_STATE_STAND_STILL) {
        saved_flag = hero->hide_hero != 0;
        *(int *)(object + 0x98) = 0;
        SetHeroMoveState_us2(0x6F, 1);
        set_hero_animation(10, 0, 10.0f);
        hero->hide_hero = saved_flag;
    }
    hero->collision_off_frames = 2;
    moby_transform_joint_to_world(object, 10, &joint_position);
    joint_position.z = joint_position.z - 1.0f;
    FastVecSub(offset, &joint_position, hero->motion.pos);
    vec_clamp_length(offset, 0.06666667f);
    FastVecAdd(hero->motion.pos, hero->motion.pos, offset);
    vec_clear_128(hero->motion.velocity);
    vec_clear_128(hero->motion.displacement);
    vec_clear_128(hero->motion.resolved_velocity);
    vec_clear_128(hero->motion.resolved_velocity_z);
    hero->on_deadly_ground = 0;
    hero->on_quicksand = 0;
    hero->state_timer = 0;
    hero->sink_jump_count = 0;
}
