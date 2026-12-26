#include "common.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "structs/checkpoint.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/moby.h"

extern CheckpointState g_level_l17_checkpoint;

#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct { int paths[5]; } PlatformPathRow;
typedef struct {
    u8 pad0[0x3E];
    u16 flags3E;
    u8 pad40[0x50 - 0x40];
    u8 motion[0x8C - 0x50];
    int flags8C;
    float progress;
    int point;
    float field98, pitch_speed, yaw_speed;
    int selection, sound, enabled;
    int triggers[5];
    int entry_paths[5];
    int middle_paths[5];
    int exit_paths[5];
    u8 pad100[0x114 - 0x100];
    int field114;
    float field118, field11C, field120, field124;
    int path128;
    float start_height;
} PlatformVars;
typedef struct {
    int count;
    u8 pad04[0xC];
    Vec4 points[2];
} PlatformPath;
extern PlatformPath *g_path_l17_table[];
extern int g_platform_l17_sound_flag __attribute__((sda));
extern float g_platform_stop_angle_rate __attribute__((sda));
extern float g_platform_turn_rate __attribute__((sda));
extern int g_current_map_index;
extern u8 g_moby_nibble_table[], g_moby_group_flags[];

extern u8 g_platform_l17_sound_flag_2[];
extern int ride_platform_is_carrying(void *);
extern void table_set_entry_field(void *, int);
extern void ride_platform_select_entry_pal(void *);
extern int ride_platform_move_along_path_pal(void *, int, void *);
extern int platform_move_along_path_with_sound_pal(void *, int, void *);
extern int platform_is_object_under_player(void *);
extern void platform_attach_path_to_transform(void *);
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern void platform_update_bob_sway_pal(void *);
static __inline__ void stopSound(u8 *object, PlatformVars *data)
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
    Vec4 old_position, old_rotation, delta;
    Moby *moby = (Moby *)object;
    PlatformVars *data = moby->pvars;

    u16 id;
    PlatformPathRow *exit_row;
    table_set_entry_field(object, ride_platform_is_carrying(object));
    data->flags8C |= 1;
    data->flags3E |= 8;
    if (g_platform_l17_sound_flag) {
        int i;
        for (i = 0; i < g_path_l17_table[data->entry_paths[0]]->count; i++)
            effect_create_timed(&g_path_l17_table[data->entry_paths[0]]->points[i],
                              object, 4, 0x800000FF, 0x7F, 2, 0xFF, 0.333f);
        for (i = 0; i < g_path_l17_table[data->middle_paths[0]]->count; i++)
            effect_create_timed(&g_path_l17_table[data->middle_paths[0]]->points[i],
                              object, 4, 0x8000FF00, 0x7F, 2, 0xFF, 0.333f);
        for (i = 0; i < g_path_l17_table[data->exit_paths[0]]->count; i++)
            effect_create_timed(&g_path_l17_table[data->exit_paths[0]]->points[i],
                              object, 4, 0x80FF0000, 0x7F, 2, 0xFF, 0.333f);
    }
    qcopy(&old_position, moby->position);
    qcopy(&old_rotation, moby->rot);
    switch (moby->state) {
    case 0:
        if (data->entry_paths[0] != -1) {
            PlatformPath *path = g_path_l17_table[data->entry_paths[0]];
            qcopy(moby->position, path->points);
            moby->rot[2] = fast_arc_tan(path->points[1].f[0] - moby->position[0],
                                           path->points[1].f[1] - moby->position[1]);
        } else if (data->middle_paths[0] != -1) {
            PlatformPath *path = g_path_l17_table[data->middle_paths[0]];
            qcopy(moby->position, path->points);
            moby->rot[2] = fast_arc_tan(path->points[1].f[0] - moby->position[0],
                                           path->points[1].f[1] - moby->position[1]);
        }
        moby->draw_dist = 0;
        moby->update_dist = 0xFF;
        data->selection = -1;
        data->sound = -1;
        moby->state = 1;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        id = moby->uid;
        if (g_level_l17_checkpoint.mobys.gone[(s16)id]) goto destroy;
        {
            int packed = g_moby_nibble_table[((s16)id >> 1) + (g_current_map_index << 10)];
            if ((id & 1) ? ((packed >> 4) & 7) : (packed & 7)) {
        destroy:
                DeleteMoby(object);
                return;
            }
        }
        break;
    case 1: {
        int i;
        if (data->enabled && (g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80)) {
            for (i = 0; i < 5; i++) {
                if (data->triggers[i] != -1 || data->selection == i)
                    ride_platform_select_entry_pal(object);
            }
        }
        break;
    }
    case 2:
        if (data->entry_paths[moby->command] == -1 ||
            ride_platform_move_along_path_pal(object, data->entry_paths[moby->command], &data->sound)) {
            moby->state = 3;
            data->field114 = -1;
            data->start_height = moby->position[2];
        }
        break;
    case 3:
        math_approach_target_with_direction_mode(&moby->rot[1], 0.0f, &data->pitch_speed,
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        math_approach_target_with_direction_mode(moby->rot, 0.0f, &data->yaw_speed,
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        if (g_hero.ground_moby == object && g_hero.air_frames == 0) {
            TryClaimNotice(10, 0x133F, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                data->progress = 0;
                moby->state = 4;
                data->point = 1;
            }
        } else ride_platform_select_entry_pal(object);
        goto update_sound;
    case 4:
        moby->state = 5;
        stopSound(object, data);
        break;
    case 5:
        if (platform_is_object_under_player(object)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
        }
        if (ride_platform_move_along_path_pal(object, data->middle_paths[moby->command], &data->sound))
            moby->state = 6;
        else platform_attach_path_to_transform(object);
        break;
    case 6:
        math_approach_target_with_direction_mode(&moby->rot[1], 0.0f, &data->pitch_speed,
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        math_approach_target_with_direction_mode(moby->rot, 0.0f, &data->yaw_speed,
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        exit_row = (PlatformPathRow *)data->exit_paths;
        if (exit_row->paths[moby->command] != -1 &&
            fast_vec_dist(moby->position, g_hero.motion.pos) > 15.0f) {
            moby->state = 7;
            data->point = 1;
        } else if (exit_row->paths[moby->command] == -1 && g_hero.ground_moby != (char *)object)
            moby->state = 1;
        goto update_sound;
    case 8:
        math_approach_target_with_direction_mode(&moby->rot[1], 0.0f, &data->pitch_speed,
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_stop_angle_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        math_approach_target_with_direction_mode(moby->rot, 0.0f, &data->yaw_speed,
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_platform_turn_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(DEG(720))), 0);
        if (g_hero.ground_moby == object && g_hero.air_frames == 0) {
            TryClaimNotice(10, 0x133F, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                data->progress = 0;
                moby->state = 9;
                data->point = g_path_l17_table[data->middle_paths[moby->command]]->count - 2;
            }
        }
update_sound:
        if (!snd_is_voice_playing_for_owner(object, data->sound) && g_platform_l17_sound_flag_2[0] != 0xFF)
            data->sound = snd_play_from_class_bank(1, 4, object, 0x922);
        break;
    case 9:
        moby->state = 10;
        stopSound(object, data);
        break;
    case 10:
        if (platform_is_object_under_player(object)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
        }
        if (platform_move_along_path_with_sound_pal(object, data->middle_paths[moby->command], &data->sound))
            moby->state = 6;
        break;
    case 7:
        if (ride_platform_move_along_path_pal(object, data->exit_paths[moby->command], &data->sound)) {
            moby->draw_dist = 0;
            moby->state = 1;
            moby->collision = 0;
        }
        break;
    }
    platform_update_bob_sway_pal(object);
    FastVecSub(&delta, moby->position, &old_position);
    moby_ride_from_poses(data->motion, &delta, &old_rotation, moby->rot);
}
