#include "common.h"
#include "structs/camera.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/camera.h"

#include "structs/hero.h"
typedef struct {
    short pending;
    short id;
    short timer;
    short arg;
} DelayedSlot_9CA8;
extern struct {
    u8 pad0[0x149D];
    u8 b149D;
    u8 pad149e[0x23EC - 0x149E];
    DelayedSlot_9CA8 slots[8];
} D_00189E20_9CA8;
extern void hero_play_footstep_sound_dust_pal(int, int, int, int);

/* Ticks the timer of each of the eight entries; one whose timer reports 2 is cleared and
   fires: id 0x16 calls hero_play_footstep_sound_dust_pal with the resident byte at +0x149D, any other id
   goes to hero_play_sound with the entry's argument. */
void UpdateDelayedSounds_pal(void)
{
    int i;
    short id;

    for (i = 0; i < 8; i++) {
        if (FastDecTimer(&D_00189E20_9CA8.slots[i].timer) == 2) {
            id = D_00189E20_9CA8.slots[i].id;
            D_00189E20_9CA8.slots[i].pending = 0;
            if (id == 0x16)
                hero_play_footstep_sound_dust_pal(D_00189E20_9CA8.b149D, 1, 1, 0x32);
            else
                hero_play_sound(id, D_00189E20_9CA8.slots[i].arg);
        }
    }
}


extern CameraSystem g_camera_l00;
extern void cancel_hero_item_animation_pal(void);
extern s32 hero_l00_set_move_state_pal(int a0, int a1);
extern void anim_start_object_at_frame(int a0, int a1);
extern void tracked_moby_set_state_pal(int a0, int a1);
extern void global_object_start_pal(void *a, int b);
extern void level_apply_nearest_env_preset(void *p);

/* Reset the hero position and direction, the resident movement state and the related level objects. */
void hero_reset_position_and_direction_pal(void *position, void *direction, int sound, int refresh)
{
    Hero *res;
    char *hero = &g_hero.motion;

    qcopy(hero, position);
    res = (Hero *)(hero - 0x80);
    qcopy(((char *)res->moby) + 0x10, position);
    qcopy(hero + 0x10, direction);

    euler_to_matrix(res, hero + 0x10);
    euler_rotation_basis(((char *)res->moby) + 0xC0, hero + 0x10);
    hero_reset_speeds_and_vectors();
    moby_trail_end(hero + 0x1860);
    moby_trail_end(hero + 0x19B0);

    res->attach_flags &= ~1;
    res->attach_flags &= ~2;
    res->air_frames = 1;
    res->platform_moby = 0;
    res->hover_active = 0;

    cancel_hero_item_animation_pal();
    attachment_reset_all();

    if (sound != -1)
        hero_l00_set_move_state_pal(sound, 2);

    anim_start_object_at_frame(*(u8 *)(((char *)res->moby) + 0x43), *(u8 *)(((char *)res->moby) + 0x41));

    if (res->state.control_mode == 0x11)
        g_camera_l00.in_water = 1;
    else
        g_camera_l00.in_water = 0;

    hero_l00_update_ground_contact();

    if (fast_vec_dist(g_hero.motion.pos, g_hero.ground_point) < 1.0f)
        qcopy(g_hero.motion.pos, g_hero.ground_point);

    tracked_moby_set_state_pal(0, 0);
    global_object_start_pal(0, 0);

    if (refresh != 0)
        cam_reset_default();

    level_apply_nearest_env_preset(g_hero.moby);
}
