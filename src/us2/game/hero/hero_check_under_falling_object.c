#include "include_asm.h"

#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HeroCheckVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0xC];
    /* 0x38 */ s32 lock_mode;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ void *player;
    /* 0x4C */ u8 pad_4C[0x8];
    /* 0x54 */ s32 unk_54;
} HeroCheckVars;

extern unsigned char *g_hit_result[];
extern MusicStreamState g_music_state;
extern int snd_resume_music_stream(void);
extern void moby_set_byte_on_group(int, int);
extern void STUB_printf(const char *, ...);
extern char g_str_hero_under_falling_debug[];
extern int g_surface_height_tiles[] __attribute__((sda));
extern int g_surface_box_count[] __attribute__((sda));
extern int SampleSurfaceHeightMap(float *, float *, float, float, float);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern int stub_empty_30(void);

/* Checks whether a falling object is above a surface-grid object and records on it whether it landed, sinking or was over water (v2.00 copy). */
void hero_check_under_falling_object_us2(Moby *moby)
{
    unsigned char *target = g_hit_result[0];
    HeroCheckVars *state = moby->pvars;
    Moby *object;
    unsigned char *object_vars;
    char *probe;
    float aux[4];
    float result[4];
    MusicStreamState *context;
    int mode;

    if (target == 0) {
        if (state->lock_mode != 2)
            return;
    }
    mode = state->lock_mode;
    object = target;
    if (mode == 2)
        object = state->player;
    if (object->pclass->type == 18) {
        object_vars = object->pvars;
        if (object_vars != 0) {
            if (*(short *)(object_vars + 0x16) == 0) {
                *(int *)result = 0;
                if (mode != 2)
                    SampleSurfaceHeightMap(result, aux, moby->position[0], moby->position[1], moby->position[2]);
                else
                    SampleSurfaceHeightMap(result, aux, state->unk_20, state->unk_24, state->unk_28);
                probe = object->pvars;
                if (moby->position[2] > result[0] && *(float *)(probe + 0xC) == 0.0f) {
                    state->player = object;
                    state->lock_mode = 2;
                    return;
                }
                if (object_vars[0x14] == 0) {
                    RippleDisturb(g_surface_height_tiles[0], g_surface_box_count[0], 1, moby->position[0], moby->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        object->unk_BC += 1;
                        if (object->unk_BC >= 25) {
                            context = &g_music_state;
                            if (context->secondary.state == STREAM_READY && context->secondary.track < 6000)
                                snd_resume_music_stream();
                        }
                        if (object->group != MOBY_NO_GROUP)
                            moby_set_byte_on_group(object->group, object->unk_BC);
                    }
                }
                state->unk_44 = 0;
            } else {
                state->unk_44 = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, object->oclass);
        }
        state->lock_mode = 1;
    } else {
        state->lock_mode = 0;
    }
}

