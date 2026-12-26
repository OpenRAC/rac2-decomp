#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LightSpotVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
} LightSpotVars;

extern void FastVecAdd(void *a, void *b, void *c);

extern float fast_vec_dist(char *a, char *b);

extern char g_light_spot_position[];

extern char g_light_spot_sum[];

extern float g_light_spot_count;

/* Adds this object's position to the shared light spot when the object it belongs to is of a certain kind and is close enough. */
void light_spot_add_nearby_object(Moby *object)
{
    LightSpotVars *state = object->pvars;
    Moby *owner = state->unk_04;
    char *position;

    if (owner->oclass != 0x957 /* moby class 2391 */)
        return;
    position = object->position;
    if (fast_vec_dist(position, g_light_spot_position) > 15.0f)
        return;
    FastVecAdd(g_light_spot_sum, g_light_spot_sum, position);
    g_light_spot_count = g_light_spot_count + 1.0f;
}
