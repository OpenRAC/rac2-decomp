#include "common.h"
#include "globals/player_stats.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/camera.h"

extern unsigned char g_game_flag_table[0x100];
extern int arena_get_challenge_save_index(int);
extern int arena_start_announcer_message(char *, int);
extern s32 arena_start_announcer_message(char *, s32);
extern u8 g_game_flag_table[];
extern s32 arena_get_challenge_save_index(s32);
extern void *cam_alloc_override_slot_pal(s32);
extern f32 g_maktar_arena_cam_a_dist __attribute__((sda));
extern f32 g_maktar_arena_cam_a_height __attribute__((sda));
extern f32 g_maktar_arena_cam_a_z_ofs __attribute__((sda));
extern f32 g_maktar_arena_cam_b_dist __attribute__((sda));
extern f32 g_maktar_arena_cam_b_height __attribute__((sda));
extern f32 g_maktar_arena_cam_b_z_ofs __attribute__((sda));
extern f32 g_maktar_arena_cam_c_dist __attribute__((sda));
extern f32 g_maktar_arena_cam_c_height __attribute__((sda));
extern f32 g_maktar_arena_cam_c_z_ofs __attribute__((sda));

/* In state 8 the actor's 0xC0 object is created through cam_alloc_override_slot_pal(5) when missing,
   otherwise it gets one of three float triples: by the class (+0xAA, MOBY_CLASS_CHAINBLADE or MOBY_CLASS_B2_BRAWLER_LEGS) of the
   0xD0 object, or the default one when there is none. In any other state the object is
   released through cam_end_override and the slot cleared.
   Each branch writes its own triple; the y and z stores (re-reading 0xC0) come out as one tail
   through cross-jumping after reload, which is why z keeps its own register ($f2). The stores
   are struct fields so the sda loads are not ordered behind them. */
void actor_update_helper_offsets_pal(Moby *moby) {
    MaktarNebulaArenaVars *vars = moby->pvars;

    if (moby->state == 8) {
        CamOverride *cam_slot = vars->camera;

        if (cam_slot == 0) {
            vars->camera = cam_alloc_override_slot_pal(5);
        } else {
            Moby *target_moby = (void *)vars->boss;

            if (target_moby != 0) {
                if (target_moby->oclass == MOBY_CLASS_CHAINBLADE) {
                    cam_slot->dist = g_maktar_arena_cam_b_dist;
                    (((Vec3f *)vars->camera))->y = g_maktar_arena_cam_b_height;
                    (((Vec3f *)vars->camera))->z = g_maktar_arena_cam_b_z_ofs;
                } else if (target_moby->oclass == MOBY_CLASS_B2_BRAWLER_LEGS) {
                    cam_slot->dist = g_maktar_arena_cam_c_dist;
                    (((Vec3f *)vars->camera))->y = g_maktar_arena_cam_c_height;
                    (((Vec3f *)vars->camera))->z = g_maktar_arena_cam_c_z_ofs;
                }
            } else {
                cam_slot->dist = g_maktar_arena_cam_a_dist;
                (((Vec3f *)vars->camera))->y = g_maktar_arena_cam_a_height;
                (((Vec3f *)vars->camera))->z = g_maktar_arena_cam_a_z_ofs;
            }
        }
    } else {
        cam_end_override(vars->camera);
        vars->camera = 0;
    }
}
