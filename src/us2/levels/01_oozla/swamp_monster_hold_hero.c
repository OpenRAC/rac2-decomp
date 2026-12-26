#include "common.h"
#include "units.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/math.h"
/* swamp_monster_hold_hero_us2, the USA v2.00 copy of swamp_monster_hold_hero: the same C, without the debug print. */
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero.h"

extern int SetHeroMoveState_us2(int, int);

/* Drags the hero along with the swamp monster's joint while it holds him in its grip. */
void swamp_monster_hold_hero_us2(Moby *object)
{
    struct L01_003C08A0_S {
        float x;
        float y;
        float z;
    } joint_position;
    float offset[4];
    int saved_flag;

    if (g_hero.state.current != HERO_STATE_STAND_STILL) {
        saved_flag = g_hero.hide_hero != 0;
        object->collision = 0;
        SetHeroMoveState_us2(0x6F, 1);
        set_hero_animation(HERO_ANIM_FALL_LOW, 0, 10.0f);
        g_hero.hide_hero = saved_flag;
    }
    g_hero.collision_off_frames = 2;
    moby_transform_joint_to_world(object, 10, &joint_position);
    joint_position.z = joint_position.z - 1.0f;
    FastVecSub(offset, &joint_position, g_hero.motion.pos);
    vec_clamp_length(offset, PER_SEC(4));
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, offset);
    vec_clear_128(g_hero.motion.velocity);
    vec_clear_128(g_hero.motion.displacement);
    vec_clear_128(g_hero.motion.resolved_velocity);
    vec_clear_128(g_hero.motion.resolved_velocity_z);
    g_hero.on_deadly_ground = 0;
    g_hero.on_quicksand = 0;
    g_hero.state_timer = 0;
    g_hero.sink_jump_count = 0;
}
