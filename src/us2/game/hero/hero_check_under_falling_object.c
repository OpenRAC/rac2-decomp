#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern unsigned char *g_hit_result[];
extern char g_music_state[];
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
    char *state = moby->pvars;
    Moby *object;
    unsigned char *object_vars;
    char *probe;
    float aux[4];
    float result[4];
    char *context;
    int mode;

    if (target == 0) {
        if (*(int *)(state + 0x38) != 2)
            return;
    }
    mode = *(int *)(state + 0x38);
    object = target;
    if (mode == 2)
        object = *(unsigned char **)(state + 0x48);
    if (*(short *)(object->pclass + 0x46) == 18) {
        object_vars = object->pvars;
        if (object_vars != 0) {
            if (*(short *)(object_vars + 0x16) == 0) {
                *(int *)&result[0] = 0;
                if (mode != 2)
                    SampleSurfaceHeightMap(result, aux, moby->position[0], moby->position[1], moby->position[2]);
                else
                    SampleSurfaceHeightMap(result, aux, *(float *)(state + 0x20), *(float *)(state + 0x24), *(float *)(state + 0x28));
                probe = object->pvars;
                if (moby->position[2] > result[0] && *(float *)(probe + 0xC) == 0.0f) {
                    *(unsigned char **)(state + 0x48) = object;
                    *(int *)(state + 0x38) = 2;
                    return;
                }
                if (object_vars[0x14] == 0) {
                    RippleDisturb(g_surface_height_tiles[0], g_surface_box_count[0], 1, moby->position[0], moby->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        object->unk_BC += 1;
                        if (object->unk_BC >= 25) {
                            context = g_music_state;
                            if (*(short *)(context + 0x72) == 3 && *(short *)(context + 0x6C) < 6000)
                                snd_resume_music_stream();
                        }
                        if (object->group != 255)
                            moby_set_byte_on_group(object->group, object->unk_BC);
                    }
                }
                *(int *)(state + 0x44) = 0;
            } else {
                *(int *)(state + 0x44) = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, object->oclass);
        }
        *(int *)(state + 0x38) = 1;
    } else {
        *(int *)(state + 0x38) = 0;
    }
}

