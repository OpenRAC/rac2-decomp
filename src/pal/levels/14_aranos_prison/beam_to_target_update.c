#include "common.h"
#include "pvars/beam_to_target.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void *moby_get_hit(char *a0, int a1, int a2);
extern char g_beam_piece_data_a[8] __attribute__((sda));
extern char g_beam_piece_data_b[8] __attribute__((sda));
extern int g_beam_piece_param __attribute__((sda));
extern void moby_set_state(char *a0, int a1, int a2);
extern void vec_scale_to_length(void *out, void *in, float scale);
extern void FastVecSub(void *out, void *in1, void *in2);
extern void FastVecAdd(void *out, void *in1, void *in2);
extern void part_explode_object_into_pieces_pal(char *, void *, void *, void *, int, int, int, int, int, int, int);
extern int PlayMobySound(int, int, char *);
extern void DeleteMoby(char *a0);

/* Finds a nearby object, fires a beam toward it with a sound, then removes itself. (PAL) */
void beam_to_target_update_pal(Moby *moby) {
    float pts[2][4] __attribute__((aligned(16)));
    BeamToTargetVars *vars = moby->pvars;
    char *effect_slot;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        effect_slot = (char *)moby_get_hit(moby, 0x4010000, 0);
        if (effect_slot != 0 && vars->unk_00 == 0) {
            float off[4] __attribute__((aligned(16)));
            *(VecQuad *)off = 0;
            off[0] = 3.0f;
            off[1] = 3.0f;
            vec_scale_to_length(pts[0], effect_slot + 0x10, 8.0f);
            vec_scale_to_length(pts[1], effect_slot + 0x10, 18.0f);
            FastVecSub(pts[0], pts[0], off);
            FastVecAdd(pts[1], pts[1], off);
            part_explode_object_into_pieces_pal(moby, pts, g_beam_piece_data_b, g_beam_piece_data_a, 0xFFFF, 0, g_beam_piece_param, 8, 0xFFFF, 0xFF, 0);
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        DeleteMoby(moby);
        break;
    }
}
