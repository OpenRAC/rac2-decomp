#include "common.h"
#include "missions.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "structs/camera.h"
/* linked_sequence_controller_update_pal, the PAL copy of linked_sequence_controller_update: the same C, where hero_reset_position_and_direction
   becomes hero_reset_position_and_direction_pal. */
#include "pvars/barlow_linked_sequence.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    /* 0x000 */ u8 pad_000[0x250];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x8];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
} LinkedSequenceControllerVars;

typedef struct {
    /* 0x000 */ u8 pad_000[0x270];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
} LinkedSequenceControllerVars2;

typedef struct {
    /* 0x000 */ u8 pad_000[0x270];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
} LinkedSequenceControllerVars2_;

extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern Cuboid *g_cuboids_l04[] __attribute__((sda));
extern CameraSystem g_camera_l04;
extern u8 g_saved_mission_flags[];
extern int g_current_map_index __attribute__((sda));
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);

/* Controls obj_a sequence of linked objects: waits for them to finish, plays obj_a camera move, then puts the player at obj_a saved spot (PAL build). */
void linked_sequence_controller_update_pal(Moby *moby)
{
    BarlowLinkedSequenceVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        break;
    case 1: {
        int i, busy;

        busy = 0;
        for (i = 0; i < 4; i++)
            if (moby_count_group_not_in_state(*(int *)((char *)vars + 4 * i), -1))
                busy = 1;
        if (!busy) {
            if (vars->kind == 0) {
                Moby *part_a;
                Moby *part_b;

                part_a = &g_moby_pool_start_l04[vars->first_actor];
                part_b = &g_moby_pool_start_l04[vars->second_actor];
                if (part_a->state == 1)
                    snd_play_from_class_bank(0, 0, part_a, 0xCE6);
                part_a->state = 2;
                part_b->state = 2;
                if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) &&
                    !MISSION_IS_DONE(moby->mission)) {
                    cam_start_path(vars->camera);
                    moby->state = 2;
                    part_a->state = 3;
                    part_b->state = 3;
                }
            } else if (vars->kind == 1) {
                Moby *part_a;
                Moby *part_b;

                if (!MISSION_IS_DONE(moby->mission)) {
                    cam_start_path(vars->camera);
                    moby->state = 4;
                    part_a = &g_moby_pool_start_l04[vars->first_actor];
                    part_b = &g_moby_pool_start_l04[vars->second_actor];
                    snd_play_from_class_bank(0, 0, part_a, 0xCE6);
                    part_a->state = 2;
                    part_b->state = 2;
                    if (!MISSION_IS_DONE(moby->mission)) {
                        mission_set_done(moby->mission);
                        level_capture_checkpoint_state(moby->position, moby->rot);
                    }
                }
            }
        } else if (vars->kind == 0 &&
                   IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) &&
                   !MISSION_IS_DONE(moby->mission)) {
            cam_start_path(vars->camera);
            moby->state = 2;
        }
        break;
    }
    case 2: {
        if (cam_is_trigger_ready(vars->camera)) {
            moby->behavior = snd_start_in_slot(23, 4, g_hero.moby);
            {
                Moby *moby_table = g_moby_pool_start_l04;
                int i;

                for (i = 0; i < 14; i++) {
                    Moby *part_a;
                    LinkedSequenceControllerVars *part_vars;
                    int part_id = *(int *)(((char *)&vars->first_part) + i * 4);

                    if (part_id != -1) {
                        part_a = (char *)&moby_table->bsphere[part_id * 64];
                        if (part_a) {
                            part_vars = part_a->pvars;
                            part_vars->unk_260 = part_vars->unk_264;
                            part_vars->unk_250 = part_vars->unk_254;
                            part_a->collision = part_a->pclass->collision;
                            part_a->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                        }
                    }
                }
            }
            {
                Cuboid *part_a = &g_cuboids_l04[0][vars->cuboid];

                qcopy(g_hero.motion.pos, part_a->position);
                qcopy(g_hero.motion.rot, part_a->rotation);
                moby_switch(moby, 1);
                moby->state_time = 0;
                moby->state = 5;
            }
        }
        break;
    }
    case 3: {
        Moby *part_a;
        Moby *part_b;

        if (cam_is_trigger_ready(vars->camera)) {
            {
                char *spot = &g_cuboids_l04[0][vars->cuboid];

                qcopy(g_hero.motion.pos, spot + 0x30);
                spot += 0x70;
                qcopy(g_hero.motion.rot, spot);
            }
            part_a = &g_moby_pool_start_l04[vars->first_part];
            part_b = &g_moby_pool_start_l04[vars->second_part];
            part_a->behavior = 4;
            part_a->state = 17;
            if (!g_camera_l04.follow.look_moby) {
                g_camera_l04.follow.look_moby = part_b;
                g_camera_l04.follow.look_frames = 0;
            }
            part_a->collision = part_a->pclass->collision;
            {
                LinkedSequenceControllerVars2 *part_b_vars = part_b->pvars;
                part_b_vars->unk_270 = part_b_vars->unk_274;
            }
            {
                LinkedSequenceControllerVars2_ *part_a_vars = part_a->pvars;
                part_a_vars->unk_270 = part_a_vars->unk_274;
            }
            moby->state = 5;
        }
        break;
    }
    case 4: {
        Cuboid *part_a;

        if (cam_is_trigger_ready(vars->camera)) {
            part_a = &g_cuboids_l04[0][vars->cuboid];
            hero_reset_position_and_direction_pal(part_a->position, part_a->rotation, 111, 1);
            moby->state = 5;
            moby_switch(moby, 1);
        }
        break;
    }
    case 5: {
        if (moby->state_time < 60)
            ++moby->state_time;
        else if (cam_is_trigger_ready(vars->camera)) {
            int i = (signed char)moby->behavior;

            if (i != -1) {
                Moby *part_a = VOICE_ROW(i);
                if (*(char * *)&part_a->unk_80[8] == g_hero.moby && *(u8 *)&part_a->height_max)
                    snd_stop_voice(i);
            }
            i = -1;
            moby->behavior = i;
        }
        break;
    }
    }
}
