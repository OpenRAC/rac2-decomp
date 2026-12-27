#include "common.h"
#include "globals/scene_playback_state.h"


extern ScenePlaybackState g_scene_playback_state_l08;
extern void level_apply_nearest_env_preset(s32);

/* hands the group's first member on, then copies its 8-byte word at +0x38 to every other member */
void moby_copy_group_word_to_members(void)
{
    s32 first = (s32)g_scene_playback_state_l08.objects[0];
    s32 i;

    level_apply_nearest_env_preset(first);
    for (i = 1; i < g_scene_playback_state_l08.count; i++)
        *(u64 *)((s32)g_scene_playback_state_l08.objects[i] + 0x38) = *(u64 *)(first + 0x38);
}
