#include "common.h"
#include "pvars/sheep_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L00_00403D58 and func_L00_00404DD8 are a unit of their own: both need the opt-in
   quadword-copy profile and its scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier,
   config/cflags.txt), which give retail's grouped `lq`/`sq` with register addresses and
   keep the instructions around the copy on their own side of it. */


extern void FastVecAdd(char *a, int *b, char *c);
extern void vec_transform_or_copy(char *a, char *b);
extern void part_steer_effect_direction(int a, int *b, int c);
extern int fast_dec_word_timer(char *a);
/* The callback dispatcher differs from the catalogue pairing in four levels. */
extern void ref_L00_00403D58_00(void (*f)(char *), char *arg);
extern void smoky_spark_effect_update(char *arg);
extern void sheep_shot_resolve_hit(char *arg, void *p);
extern void table_clear_entry_flag(int a);
extern void DeleteMoby(char *arg);

/* Per-frame update of a flying shot: it moves along its velocity until a timer ends, then removes itself. */
void flying_l00_shot_update(Moby *arg)
{
    SheepShotVars *o = arg->pvars;
    unsigned char state = arg->state;
    VecQuad tmp;
    char *p;

    switch (state) {
    case 0:
        arg->state = 1;
    case 1:
        p = ((char *)arg->position);
        *(VecQuad *)&tmp = *(VecQuad *)p;
        FastVecAdd(p, o, p);
        vec_transform_or_copy(p, p);
        part_steer_effect_direction(o->effect_slot, o, 0);
        sheep_shot_resolve_hit(arg, &tmp);
        if (fast_dec_word_timer((char *)o + 0x10) != 0)
            arg->state = 2;
        break;
    case 2:
        table_clear_entry_flag(o->effect_slot);
        DeleteMoby(arg);
        return;
    default:
        break;
    }
    ref_L00_00403D58_00(smoky_spark_effect_update, arg);
}

extern int snd_play_from_class_bank(int a, int b, void *c, int d);
extern int CollLine(void *a, void *b, int c, void *d, int e);
extern void DeleteMoby(char *arg);
extern VecQuad g_hero_l00_position;

/* Removes the object if it leaves the map; if it hits something it snaps to a saved spot, plays a sound and enters its end state. */
void shot_handle_impact(Moby *arg, void *a1)
{
    char *p;

    if (arg->position[0] < 2.0f || arg->position[0] > 1021.0f ||
        arg->position[1] < 2.0f || arg->position[1] > 1021.0f ||
        arg->position[2] < 2.0f || arg->position[2] > 1021.0f) {
        DeleteMoby(arg);
        return;
    }
    p = ((char *)arg->position);
    if (CollLine(a1, p, 0, arg, 0) != 0) {
        *(VecQuad *)p = g_hero_l00_position;
        arg->state = 2;
        snd_play_from_class_bank(5, 0, arg, 3705);
    }
}
