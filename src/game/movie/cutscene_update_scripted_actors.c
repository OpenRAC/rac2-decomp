#include "common.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* func_002EB1E0 (cutscene_update_scripted_actors), split from 002E7018.c: this unit needs
   -frac2-gcse-unsplit-edges for the skip test's branch layout. */


typedef struct {
    char pad0[0x30];
    int selected;                   /* 0x30 */
    int frame;                      /* 0x34 */
    int tick;                       /* 0x38: two ticks per key */
    int chunk;                      /* 0x3C */
    short end;                      /* 0x40 */
    short pad42;
    short count;                    /* 0x44 */
    short pad46;
    short wait;                     /* 0x48 */
    char pad4A[0x0E];
    int done;                       /* 0x58 */
    char pad5C[0x10];
    int start;                      /* 0x6C */
    int destination;                /* 0x70 */
    char pad74[0x118];
    Moby *actors[17];         /* 0x18C */
} Scene;


typedef struct {
    char pad0[0x1A0];
    union {
        unsigned long long held;
        unsigned int words[2];
    } buttons;                      /* 0x1A0 */
} Input;

/* Player state: the word at 0x08 holds both flags, so their test reads it once. */
typedef struct {
    unsigned char pad0[0x0A];
    unsigned char x0A;
    unsigned char x0B;
    unsigned char pad0C[0x08];
    int x14;
} Global;

extern Scene g_scene_playback_state;
extern PadState g_pad_state;
#define INPUT ((Input *)D_00138180)
extern char g_scene_music_state[];
extern Moby *g_transition_effect_list;
extern Global g_player_stats MACRO_ADDR;
extern int g_loader_state_word MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern int g_is_pal_video MACRO_ADDR;
extern int g_requested_game_mode MACRO_ADDR;
extern float g_screen_fade MACRO_ADDR;

extern void game_reset_frame_counters(void);
extern void scene_update_backdrop_quads(void);
extern int snd_resume_music_stream(void);
extern s16 snd_pump_music_and_disc_read(int);
extern void moby_spawn_model_parts(void);
extern int scene_load_chunk_data(int);
extern int cutscene_apply_camera_key(void);
extern void update_moby_animation_state(void *);
extern float IntToFloat(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void UpdateEquipmentPieces(void *);
extern void render_environment_mapped_object(void);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern void func_002A0F48(void *);
extern void stub_empty_16(void *, int);
extern s32 UpdateSoundVoices(void);
extern void UpdateLightingEnvironment(void);
extern void game_update_idle_frame_counters(void);

/* Advances the scripted scene one frame: fades in, lets the player skip once the fade is
   done, pages in the next chunk every 80 or 96 ticks and poses each actor between its two
   current keys. Returns 1 when the player skipped. */
int cutscene_update_scripted_actors(void)
{
    Moby *actor;
    float first[4], last[4];
    float fade;
    int skip, done, camera, i;

    if (g_scene_playback_state.done)
        return 0;
    if (g_scene_playback_state.frame + 1 >= g_scene_playback_state.end) {
        g_requested_game_mode = 0;
        g_scene_playback_state.done = 1;
        return 0;
    }
    game_reset_frame_counters();
    scene_update_backdrop_quads();
    fade = g_screen_fade - 0.34f;
    g_scene_playback_state.tick++;
    g_scene_playback_state.frame++;
    g_screen_fade = fade;
    if (fade < 0.0f)
        g_screen_fade = 0.0f;
    if (g_scene_playback_state.frame >= g_scene_playback_state.wait)
        snd_resume_music_stream();

    skip = 0;
    done = g_scene_playback_state.frame >= g_scene_playback_state.end;
    if (g_scene_playback_state.frame >= 18 && g_screen_fade == 0.0f) {
        if ((g_player_stats.x0A || g_player_stats.x0B || g_loader_state_word || g_current_map_index <= 0)
            && (g_pad_state.pressed & PAD_START))
            skip = 1;
        else if ((((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & 0x8000000000FULL) == 0x8000000000FULL)
            skip = 1;
    }

    if (skip || done) {
        g_scene_playback_state.done = 1;
        g_requested_game_mode = 0;
    } else {
        int ticks = g_is_pal_video ? 80 : 96;
        if (g_scene_playback_state.tick >= ticks) {
            g_scene_playback_state.chunk++;
            if (*(short *)(g_scene_music_state + 4))
                snd_pump_music_and_disc_read(1);
            moby_spawn_model_parts();
            scene_load_chunk_data(g_scene_playback_state.chunk + 1);
        }
        camera = cutscene_apply_camera_key();
        for (i = 0; i < g_scene_playback_state.count; i++) {
            char *keys;
            int key, type;

            actor = g_scene_playback_state.actors[i];
            key = g_scene_playback_state.tick >> 1;
            actor->next_frame = key + 1;
            actor->frame = key;
            update_moby_animation_state(actor);
            actor->anim_time = IntToFloat(g_scene_playback_state.tick & 1) * 0.5f;
            if (camera && (g_scene_playback_state.tick & 1))
                actor->anim_time = 1.0f;
            keys = actor->pvars;
            FastVecScale(first, keys + actor->frame * 16, 1.0f - actor->anim_time);
            FastVecScale(last, keys + actor->next_frame * 16, actor->anim_time);
            FastVecAdd(actor->position, first, last);
            type = actor->oclass;
            if (type == 0xD54 /* moby class 3412 */) {
                actor->metal_dist = 8;
                UpdateEquipmentPieces(actor);
                if (!g_transition_effect_list || g_transition_effect_list->oclass == type)
                    gfx_register_overlay_draw_callback(render_environment_mapped_object, actor);
            }
            actor->bounds_frame = 255;
            func_002A0F48(actor);
            if (actor->oclass == 0) {
                g_hero.moby = actor;
                stub_empty_16(actor, 1);
            }
        }
    }
    UpdateSoundVoices();
    UpdateLightingEnvironment();
    game_update_idle_frame_counters();
    return skip;
}
