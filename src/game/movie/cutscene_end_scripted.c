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
extern float g_screen_fade __attribute__((sda));
extern int sceGsSyncV(int);

/* Scene teardown: puts the transition word back to 5 unless it is 6 or 7,
   calls FadeToBlack(12) and waits until the transition is idle with
   nothing pending, then until snd_Pump returns 0; sets the fade to
   0.63, clears the control words, releases every scene object (dropping its
   model's use count and entry) and the object held at g_hero+0x12C0,
   and clears bit 0 of flags34 on the objects held at g_dialogue_talk_state+4 and
   g_menu_system+0xFC. */
/* Ends a scripted scene: waits for loading to finish and frees all of its objects. */
void cutscene_end_scripted(void)
{
    int i;
    Moby *obj;
    SceneMusicState *context = &g_scene_music_state;
    unsigned short state = context->state;
    if ((unsigned int)(state - 6) >= 2) context->state = 5;
    FadeToBlack(12);
    while (g_scene_music_state.busy || g_scene_music_state.pending != -1) {
        UpdateSoundVoices(); sceGsSyncV(0);
    }
    while (snd_Pump()) {}
    g_view_params.fov = 0.63f;
    g_cutscene_active_flag = 0;
    g_cutscene_letterbox_progress = 0;
    g_screen_fade = 0.0f;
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
    { SceneEndRoot *owner = ((SceneEndRoot *)&g_hero);
    if (owner->object) { DeleteMoby(owner->object); owner->object = 0; } }
    if (g_dialogue_talk_state.moby) g_dialogue_talk_state.moby->flags &= ~1;
    obj = g_menu_system.scene_moby;
    if (obj) { obj->flags &= ~1; g_menu_system.scene_moby = 0; }
}
