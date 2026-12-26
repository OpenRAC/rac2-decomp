#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"


/* func_PAL_L01_003C4768, the PAL copy of func_L01_003C08A0: the same C, without the func_0026FEB8
 * call, with 8.0f for 10.0f and 0.080000006f for 0.06666667f (the 50 Hz scale). */
extern void set_hero_animation_pal(int, int, float);
extern s32 SetHeroMoveState_pal(int, int);
extern void FastVecSub(void *, void *, void *), vec_clamp_length(void *, float);
extern void FastVecAdd(void *, void *, void *), vec_clear_128(void *);

/* Holds the player in the monster's grip, pulling him to the monster's hand and stopping him moving (PAL: 50 Hz timings). */
void swamp_monster_hold_hero_pal(Moby *moby)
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
        moby->collision = 0;
        SetHeroMoveState_pal(0x6F, 1);
        set_hero_animation_pal(10, 0, 8.0f);
        hero->hide_hero = saved_flag;
    }
    hero->collision_off_frames = 2;
    moby_transform_joint_to_world(moby, 10, &joint_position);
    joint_position.z = joint_position.z - 1.0f;
    FastVecSub(offset, &joint_position, hero->motion.pos);
    vec_clamp_length(offset, 0.080000006f);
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
