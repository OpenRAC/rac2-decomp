#include "common.h"
#include "structs/camera.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/homing_bomb.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern f32 g_bomb_scale __attribute__((sda));
extern CameraSystem g_camera_l07 __attribute__((nosda));
extern f32 g_bomb_scale __attribute__((sda));
extern u8 *g_nearby_mobys_l07[];
extern int coll_process_hit(void *, float, int, char *, void *);
extern int coll_sweep_from_object(char *, char *, int, float, float, float, int, int, int);
extern char *part_spawn_blast_effect_moby_pal(char *, char *, char *, float);
extern void homing_bomb_tick_fuse_pal(u8 *a);
extern void homing_bomb_move_to_target_pal(u8 *self, float *target);
extern void part_spawn_falling_puff_pal(u8 *a0);

/* Updates the homing bomb: it flies toward the player and, when it touches something, explodes with a sound and damage, then waits to be reset. */
void homing_bomb_update_pal(Moby *moby)
{
    HomingBombVars *vars;
    u8 *hit_ptr;
    char *position;
    CameraSystem *tuning;
    f32 direction[4];
    s32 hit_count, hit_index;

    vars = moby->pvars;
    if (moby->state != 1)
        homing_bomb_tick_fuse_pal(moby);
    switch (moby->state) {
    case 2:
        moby->scale = moby->pclass->scale * g_bomb_scale;
        homing_bomb_move_to_target_pal(moby, g_hero.motion.pos);
        part_spawn_falling_puff_pal(moby);
        hit_count = coll_process_hit(moby->position, 0.333f, 0, (char *)moby, 0);
        if (hit_count > 0) {
            hit_ptr = (u8 *)g_nearby_mobys_l07;
            for (hit_index = hit_count; hit_index != 0; hit_index--, hit_ptr += 4) {
                u8 *hit = *(u8 **)hit_ptr;
                if (hit == moby)
                    continue;
                if (hit != moby->parent)
                    moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        snd_play_from_class_bank(6, 0, moby, 0xE5F);
        position = moby->position;
        coll_sweep_from_object((char *)moby, position, 0x10000, 6.0f, 5.0f, 1.0f, 0, 1, 0);
        coll_sweep_from_object((char *)moby, position, 1, 4.0f, (f32)vars->info.damage, 1.0f, 0, 1, 0);
        FastVecSub(direction, g_camera_l07.pos, position);
        vec_scale_to_length(direction, direction, 1.0f);
        part_spawn_blast_effect_moby_pal((char *)moby, position, (char *)direction, 0.0f);
        tuning = &g_camera_l07;
        tuning->shake[2].amplitude = 0.1f;
        tuning->shake[2].frames = 0x4B;
        tuning->shake[0].amplitude = 0.2f;
        tuning->shake[0].frames = 0x32;
        tuning->shake[0].frames_max = 0;
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 1, -1);
        break;
    }
}
