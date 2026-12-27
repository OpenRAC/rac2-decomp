#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/math.h"

extern char g_str_swamp_monster_hold_debug[];
extern int g_level_frame_count_l01[] __attribute__((sda));
extern void STUB_printf(const char *, ...);

/* Holds the player in the monster's grip, pulling him to the monster's hand and stopping him moving. */
void swamp_monster_hold_hero(Moby *moby)
{
    struct SwampMonsterGripPoint {
        float x;
        float y;
        float z;
    } joint_position;
    float offset[4];
    int saved_flag;

    if (g_hero.state.current != HERO_STATE_STAND_STILL) {
        saved_flag = g_hero.hide_hero != 0;
        moby->collision = 0;
        SetHeroMoveState(0x6F, 1);
        set_hero_animation(HERO_ANIM_FALL_LOW, 0, 10.0f);
        STUB_printf(g_str_swamp_monster_hold_debug, g_level_frame_count_l01[0]);
        g_hero.hide_hero = saved_flag;
    }
    g_hero.collision_off_frames = 2;
    moby_transform_joint_to_world(moby, 10, &joint_position);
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
