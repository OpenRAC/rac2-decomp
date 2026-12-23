#include "common.h"

typedef int Quad __attribute__((mode(TI)));

extern char g_hero_position[];
extern int g_hero_locked_flag __attribute__((sda));
extern char g_hero_state_block[];
extern char *g_hero_moby;
extern void vec_scale_to_length(char *, void *, float);
extern void FastVecAdd(char *, char *, char *);
extern void coll_push_vector_from_negative_axes(char *, char *);

/* Builds two points offset from the hero's position, first_height and second_height units up.
   With mode set they are measured along the hero's up axis (the surface's when the hero is
   locked to it) and a collision helper then adjusts them; otherwise they are measured along the
   world's vertical and the second is kept at or above zero. */
void BuildOffsetVectorPair(char *first_point, char *second_point, float first_height, float second_height, int along_hero_up)
{
    char offset[16] __attribute__((aligned(16)));
    Quad first_copy;
    char *hero_position;
    float raised_z;

    if (along_hero_up) {
        if (g_hero_locked_flag)
            vec_scale_to_length(offset, g_hero_state_block, -second_height);
        else
            vec_scale_to_length(offset, g_hero_moby + 0xe0, second_height);
        hero_position = (char *)&g_hero_position;
        FastVecAdd(second_point, hero_position, offset);
        if (g_hero_locked_flag)
            vec_scale_to_length(offset, hero_position + 0x240, -first_height);
        else
            vec_scale_to_length(offset, *(char **)(hero_position + 0x2210) + 0xe0, first_height);
        FastVecAdd(first_point, (char *)&g_hero_position, offset);
        first_copy = *(Quad *)first_point;
        coll_push_vector_from_negative_axes((char *)&first_copy, second_point);
    } else {
        qcopy(offset, &g_hero_position);
        qcopy(second_point, offset);
        raised_z = *(float *)(second_point + 8) + second_height;
        *(float *)(second_point + 8) = raised_z;
        if (raised_z < 0.0f)
            *(float *)(second_point + 8) = 0.0f;
        qcopy(first_point, offset);
        *(float *)(first_point + 8) += first_height;
    }
}
