#include "common.h"
#include "structs/menu.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "globals/scene_playback_state.h"
#include "globals/view_params.h"
#include "globals/dialogue_talk_state.h"
#include "globals/scene_music_state.h"

extern ScenePlaybackState g_scene_playback_state;

extern SceneMusicState g_scene_music_state;
typedef struct { char pad[0x12C0]; Moby *object; } SceneEndRoot;
extern ViewParams g_view_params;
extern MenuSystem g_menu_system;
extern DialogueTalkState g_dialogue_talk_state MACRO_ADDR;
extern int g_cutscene_active_flag __attribute__((section(".sdata")));
extern int g_cutscene_letterbox_progress __attribute__((section(".sdata")));
extern float g_black_fade __attribute__((sda));
extern int sceGsSyncV(int);

/* Ends a scripted scene: waits for loading to finish and frees all of its objects. */
void cutscene_end_scripted(void)
{
    int i;
    Moby *obj;
    unsigned short state = g_scene_music_state.state;
    if ((unsigned int)(state - 6) >= 2) g_scene_music_state.state = 5;
    FadeToBlack(12);
    while (g_scene_music_state.busy || g_scene_music_state.pending != -1) {
        UpdateSoundVoices(); sceGsSyncV(0);
    }
    while (snd_Pump()) {}
    g_view_params.fov = 0.63f;
    g_cutscene_active_flag = 0;
    g_cutscene_letterbox_progress = 0;
    g_black_fade = 0.0f;
    UpdateViewContext();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        obj = g_scene_playback_state.objects[i];
        if (obj) {
            ((unsigned char *)obj->pclass)[12]--;
            { unsigned char *model = obj->pclass;
            model += model[12] * 4;
            *(int *)(model + 0x48) = 0; }
            DeleteMoby(obj);
        }
    }
    { Hero *owner = ((SceneEndRoot *)&g_hero);
    if (owner->items[2].moby) { DeleteMoby(owner->items[2].moby); owner->items[2].moby = 0; } }
    if (g_dialogue_talk_state.moby) g_dialogue_talk_state.moby->flags &= ~1;
    obj = g_menu_system.scene_moby;
    if (obj) { obj->flags &= ~MOBY_HIDDEN; g_menu_system.scene_moby = 0; }
}
