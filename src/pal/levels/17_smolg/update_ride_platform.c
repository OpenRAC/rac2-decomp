#include "common.h"
#include "enums/text_id_pal.h"
#include "kill_counts.h"
#include "missions.h"
#include "pvars/ride_platform.h"
#include "structs/path.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "structs/checkpoint.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/moby.h"

extern CheckpointState g_level_checkpoint_l17;

#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern LevelPath *g_paths_l17[];
extern int g_platform_sound_flag_l17 __attribute__((sda));
extern float g_platform_stop_angle_rate __attribute__((sda));
extern float g_platform_turn_rate __attribute__((sda));
extern int g_current_map_index;
extern u8 g_moby_kill_counts[], g_saved_mission_flags[];

extern u8 g_platform_sound_flag_2_l17[];
extern int ride_platform_is_carrying(void *);
extern void ride_platform_select_entry_pal(void *);
extern int ride_platform_move_along_path_pal(void *, int, void *);
extern int platform_move_along_path_with_sound_pal(void *, int, void *);
extern int hero_is_on_moby_l17(void *);
extern void platform_attach_path_to_transform(void *);
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern void platform_update_bob_sway_pal(void *);
static __inline__ void stopSound(u8 *object, RidePlatformVars *data)
{
    VoicePoolRow *sound;

    if (data->sound != -1) {
        sound = VOICE_ROW(data->sound);
        if ((u8 *)sound->voice.moby == object && sound->voice.state)
            snd_stop_voice(data->sound);
    }
    data->sound = -1;
}

/* Updates a ride platform. State 1 idles until triggered; states 3 and 8 wait for input bit 0x10
   from the player standing on it; the others follow its entry, middle or exit path, chosen by
   moby->choice, forwards or back, and stop its sound on the way. */
void UpdateRidePlatform_pal(u8 *object)
{
    Vec4 oldPosition, oldRotation, delta;
    Moby *moby = (Moby *)object;
    RidePlatformVars *data = moby->pvars;

    u16 id;
    RidePlatformPaths *exitRow;
    table_set_entry_field(object, ride_platform_is_carrying(object));
    data->flags_8C |= 1;
    data->info.flags |= 8;
    if (g_platform_sound_flag_l17) {
        int i;
        for (i = 0; i < g_paths_l17[data->entry_paths[0]]->count; i++)
            effect_create_timed(&g_paths_l17[data->entry_paths[0]]->points[i].x,
                              object, 4, 0x800000FF, 0x7F, 2, 0xFF, 0.333f);
        for (i = 0; i < g_paths_l17[data->middle_paths[0]]->count; i++)
            effect_create_timed(&g_paths_l17[data->middle_paths[0]]->points[i].x,
                              object, 4, 0x8000FF00, 0x7F, 2, 0xFF, 0.333f);
        for (i = 0; i < g_paths_l17[data->exit_paths[0]]->count; i++)
            effect_create_timed(&g_paths_l17[data->exit_paths[0]]->points[i].x,
                              object, 4, 0x80FF0000, 0x7F, 2, 0xFF, 0.333f);
    }
    qcopy(&oldPosition, moby->position);
    qcopy(&oldRotation, moby->rot);
    switch (moby->state) {
    case 0:
        if (data->entry_paths[0] != -1) {
            LevelPath *path = g_paths_l17[data->entry_paths[0]];
            qcopy(moby->position, path->points);
            moby->rot[2] = fast_arc_tan(path->points[1].x - moby->position[0],
                                           path->points[1].y - moby->position[1]);
        } else if (data->middle_paths[0] != -1) {
            LevelPath *path = g_paths_l17[data->middle_paths[0]];
            qcopy(moby->position, path->points);
            moby->rot[2] = fast_arc_tan(path->points[1].x - moby->position[0],
                                           path->points[1].y - moby->position[1]);
        }
        moby->draw_dist = 0;
        moby->update_dist = 0xFF;
        data->selection = -1;
        data->sound = -1;
        moby->state = RIDE_PLATFORM_IS_AWAY;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        id = moby->uid;
        if (g_level_checkpoint_l17.mobys.gone[(s16)id]) goto destroy;
        {
            int packed = KILL_COUNT_BYTE(id);
            if KILL_COUNT_IN(packed, id) {
        destroy:
                DeleteMoby(object);
                return;
            }
        }
        break;
    case RIDE_PLATFORM_IS_AWAY: {
        int i;
        if (data->enabled && MISSION_IS_DONE(moby->mission)) {
            for (i = 0; i < 5; i++) {
                if (data->triggers[i] != -1 || data->selection == i)
                    ride_platform_select_entry_pal(object);
            }
        }
        break;
    }
    case RIDE_PLATFORM_COMES:
        if (data->entry_paths[moby->command] == -1 ||
            ride_platform_move_along_path_pal(object, data->entry_paths[moby->command], &data->sound)) {
            moby->state = RIDE_PLATFORM_WAITS;
            data->unk_114 = -1;
            data->base_height = moby->position[2];
        }
        break;
    case RIDE_PLATFORM_WAITS:
        math_approach_target_with_direction_mode(&moby->rot[1], 0.0f, &data->pitch_velocity,
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        math_approach_target_with_direction_mode(moby->rot, 0.0f, &data->roll_velocity,
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        if (g_hero.ground_moby == object && g_hero.air_frames == 0) {
            TryClaimNotice(10, TEXT_TO_ACTIVATE, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                data->speed_squared = 0;
                moby->state = RIDE_PLATFORM_STARTS;
                data->path_point = 1;
            }
        } else ride_platform_select_entry_pal(object);
        goto update_sound;
    case RIDE_PLATFORM_STARTS:
        moby->state = RIDE_PLATFORM_CARRIES_HERO;
        stopSound(object, data);
        break;
    case RIDE_PLATFORM_CARRIES_HERO:
        if (hero_is_on_moby_l17(object)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
        }
        if (ride_platform_move_along_path_pal(object, data->middle_paths[moby->command], &data->sound))
            moby->state = RIDE_PLATFORM_HAS_ARRIVED;
        else platform_attach_path_to_transform(object);
        break;
    case RIDE_PLATFORM_HAS_ARRIVED:
        math_approach_target_with_direction_mode(&moby->rot[1], 0.0f, &data->pitch_velocity,
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        math_approach_target_with_direction_mode(moby->rot, 0.0f, &data->roll_velocity,
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        exitRow = (RidePlatformPaths *)data->exit_paths;
        if (exitRow->paths[moby->command] != -1 &&
            fast_vec_dist(moby->position, g_hero.motion.pos) > 15.0f) {
            moby->state = RIDE_PLATFORM_LEAVES;
            data->path_point = 1;
        } else if (exitRow->paths[moby->command] == -1 && g_hero.ground_moby != object)
            moby->state = RIDE_PLATFORM_IS_AWAY;
        goto update_sound;
    case RIDE_PLATFORM_WAITS_AT_END:
        math_approach_target_with_direction_mode(&moby->rot[1], 0.0f, &data->pitch_velocity,
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        math_approach_target_with_direction_mode(moby->rot, 0.0f, &data->roll_velocity,
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        if (g_hero.ground_moby == object && g_hero.air_frames == 0) {
            TryClaimNotice(10, TEXT_TO_ACTIVATE, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                data->speed_squared = 0;
                moby->state = RIDE_PLATFORM_STARTS_BACK;
                data->path_point = g_paths_l17[data->middle_paths[moby->command]]->count - 2;
            }
        }
update_sound:
        if (!snd_is_voice_playing_for_owner(object, data->sound) && g_platform_sound_flag_2_l17[0] != 0xFF)
            data->sound = snd_play_from_class_bank(1, 4, object, 0x922);
        break;
    case RIDE_PLATFORM_STARTS_BACK:
        moby->state = RIDE_PLATFORM_CARRIES_HERO_BACK;
        stopSound(object, data);
        break;
    case RIDE_PLATFORM_CARRIES_HERO_BACK:
        if (hero_is_on_moby_l17(object)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
        }
        if (platform_move_along_path_with_sound_pal(object, data->middle_paths[moby->command], &data->sound))
            moby->state = RIDE_PLATFORM_HAS_ARRIVED;
        break;
    case RIDE_PLATFORM_LEAVES:
        if (ride_platform_move_along_path_pal(object, data->exit_paths[moby->command], &data->sound)) {
            moby->draw_dist = 0;
            moby->state = RIDE_PLATFORM_IS_AWAY;
            moby->collision = 0;
        }
        break;
    }
    platform_update_bob_sway_pal(object);
    FastVecSub(&delta, moby->position, &oldPosition);
    moby_ride_from_poses(data->motion, &delta, &oldRotation, moby->rot);
}
