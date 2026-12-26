#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/particles.h"
#include "pvars/path_hazard.h"

/* A path of g_path_l17_table. */
typedef struct {
    int count;                  /* 0x00 */
    u8 pad04[0x10 - 0x04];
    float start[3];             /* 0x10 */
    float length;               /* 0x1C */
    float end[4];               /* 0x20 */
} HazardPath;

/* The instance data of the path-linked hazard. */
typedef struct {
    int path;                   /* 0x00: index into the path table, or -1 */
    int next;                   /* 0x04: uid-table index of the next link in the chain, or -1 */
    float chainSpan;            /* 0x08 */
    float chainTime;            /* 0x0C */
    float x10;                  /* 0x10 */
    int x14;                    /* 0x14 */
    int x18;                    /* 0x18 */
    Moby *parent;               /* 0x1C */
    float x20;                  /* 0x20 */
    float x24;                  /* 0x24 */
    float x28;                  /* 0x28 */
    int sound;                  /* 0x2C */
    int timer;                  /* 0x30 */
    int isLinked;               /* 0x34 */
} HazardVars;


extern HazardPath *g_path_l17_table[];
extern Moby *g_moby_l17_pool;
extern Moby *D_L17_001B2C1C_1[] __attribute__((sda));
extern int g_flash_frame_counter MACRO_ADDR;
extern float g_hazard_var24_a __attribute__((sda)), g_hazard_var20_a __attribute__((sda));
extern float g_hazard_var28_a __attribute__((sda)), g_hazard_var10_a __attribute__((sda));
extern float g_hazard_var24_b __attribute__((sda)), g_hazard_var20_b __attribute__((sda));
extern float g_hazard_var28_b __attribute__((sda)), g_hazard_var10_b __attribute__((sda));
extern int g_hazard_linked_flag __attribute__((sda));
extern char g_effect_color_params[] MACRO_ADDR;
extern char g_str_hazard_debug_a[], g_str_hazard_debug_b[];

extern void STUB_printf(const char *, ...);
extern int PlacePathFollowerChainAtStart(void *);
extern int UpdatePathFollowerChain(void *);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int,
                          int, int, int, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);

/* Updates a path-linked hazard, its movement sound and its destruction effects. */
void UpdatePathHazard(Moby *moby)
{
    PathHazardVars *vars = moby->pvars;
    int flash;
    int color;

    vars->radius = moby->oclass == 0x8AD ? g_hazard_var20_a : g_hazard_var20_b;
    vars->shorten = moby->oclass == 0x8AD ? g_hazard_var24_a : g_hazard_var24_b;
    vars->phase_offset = moby->oclass == 0x8AD ? g_hazard_var28_a : g_hazard_var28_b;
    vars->phase_speed = moby->oclass == 0x8AD ? g_hazard_var10_a : g_hazard_var10_b;

    flash = (g_flash_frame_counter + moby->uid) % 60 < 15;
    color = flash ? 0x80FFFFFF : 0x80404040;
    moby->glow_color = color;

    if (moby->oclass == 0x8D8 || moby->oclass == 0x8AD) {
        if (moby->state == 2 && vec_distance_xy(moby->position, g_hero.motion.pos) < 80.0f) {
            VoicePoolRow *voice = VOICE_ROW(vars->sound);
            if (voice->voice.moby != moby || !voice->voice.state)
                vars->sound = PlayMobySound(0, 4, moby);
        } else {
            int sound = vars->sound;
            if (sound != -1) {
                VoicePoolRow *voice = VOICE_ROW(sound);
                if (voice->voice.moby == moby && voice->voice.state)
                    snd_stop_voice(sound);
            }
            vars->sound = -1;
        }
    }

    switch (moby->state) {
    case 0:
        vars->sound = -1;
        vars->is_linked = 0;
        if (vars->path == -1 || g_path_l17_table[vars->path]->count < 2) {
            STUB_printf(g_str_hazard_debug_a, moby->oclass, moby->uid);
            STUB_printf(g_str_hazard_debug_b);
            DeleteMoby(moby);
            break;
        }
        moby->draw_dist = 0x180;
        moby->update_dist = 0xFF;
        {
            int index = vars->next;
            if (index == -1) {
                vars->chain_span = 0.0f;
            } else {
                int count = 0;
                do {
                    index = ((HazardVars *)g_moby_l17_pool[index].pvars)->next;
                    count++;
                } while (index != -1);
                vars->chain_span = IntToFloat(count);
            }
        }
        vars->phase = vars->chain_span * 4.0f;
        {
            HazardPath *path = g_path_l17_table[vars->path];
            path->length = fast_vec_dist(path->start, path->end);
        }
        vars->pitch_velocity = 0;
        vars->yaw_velocity = 0;
        if (vars->next != -1) {
            ((HazardVars *)D_L17_001B2C1C_1[0][vars->next].pvars)->parent = moby;
            vars->is_linked = 1;
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 2, -1);
        }
        moby->state = 1;
        break;
    case 1:
        PlacePathFollowerChainAtStart(moby);
        if (g_hazard_linked_flag && !vars->is_linked)
            moby->state = 2;
        else
            moby->state = 3;
        break;
    case 2:
        if (g_hazard_linked_flag)
            UpdatePathFollowerChain(moby);
        if (moby_get_hit(moby, 0x4010000, 1))
            moby_set_state(moby, 5, -1);
        moby->hit_slot = 0xFF;
        break;
    case 3:
        if (vars->next != -1) {
            Moby *other = g_moby_l17_pool + vars->next;
            if (!other || other->state == 0xFE || other->state == 0xFD)
                moby_set_state(moby, 4, -1);
        }
        if (moby_get_hit(moby, 0x4010000, 1))
            moby_set_state(moby, 5, -1);
        moby->hit_slot = 0xFF;
        break;
    case 4:
        if (flag_set_first_pending(moby))
            vars->unk_30 = 5;
        if (fast_dec_word_timer(&vars->unk_30))
            moby_set_state(moby, 5, -1);
        break;
    case 5:
        if (moby->oclass == 0x8AD) {
            float *pos = moby->position;
            float *rot;
            float a, b;
            Moby *created;
            moby->position[3] = 1000000.0f;
            SpawnExplosion(pos, 10.0f, 0, 10, 10, 10, 10, 20, 0, 1, 0, 0, 0, 20.0f);
            rot = moby->rot;
            part_spawn_masked_debris(moby, 11, g_effect_color_params, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            a = math_random_float_range(-10.0f, 10.0f);
            b = math_random_float_range(20.0f, 30.0f);
            created = cam_moby_create(moby, 2, 0x8AD, 2, pos, rot, g_effect_color_params, 255, a, b);
            if (created)
                ((HazardVars *)created->pvars)->sound = 0;
            part_spawn_scaled_bolts(moby, 1, 0.0f);
            DeleteMoby(moby);
        } else {
            moby->position[3] = 1000000.0f;
            SpawnExplosion(moby->position, 3.0f, 0, 10, 10, 10, 10, 20, 0, 1, 0, 0, 0, 20.0f);
            part_spawn_masked_debris(moby, 31, g_effect_color_params, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            part_spawn_scaled_bolts(moby, 1, 0.0f);
            DeleteMoby(moby);
        }
        break;
    }
}
