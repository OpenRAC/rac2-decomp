#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern char g_str_swamp_monster_hold_debug[];
extern int g_oozla_intro_stage[] __attribute__((sda));
extern void set_hero_animation(int, int, float);
extern s32 SetHeroMoveState(int, int);
extern void STUB_printf(const char *, ...);
extern void FastVecSub(void *, void *, void *), vec_clamp_length(void *, float);
extern void FastVecAdd(void *, void *, void *), vec_clear_128(void *);

/* Holds the player in the monster's grip, pulling him to the monster's hand and stopping him moving. */
void swamp_monster_hold_hero(Moby *moby)
{
    Hero *hero = &g_hero;
    struct SwampMonsterGripPoint {
        float x;
        float y;
        float z;
    } joint_position;
    float offset[4];
    int saved_flag;

    if (hero->state.current != HERO_STATE_STAND_STILL) {
        saved_flag = hero->hide_hero != 0;
        moby->collision = 0;
        SetHeroMoveState(0x6F, 1);
        set_hero_animation(10, 0, 10.0f);
        STUB_printf(g_str_swamp_monster_hold_debug, g_oozla_intro_stage[0]);
        hero->hide_hero = saved_flag;
    }
    hero->collision_off_frames = 2;
    moby_transform_joint_to_world(moby, 10, &joint_position);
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
