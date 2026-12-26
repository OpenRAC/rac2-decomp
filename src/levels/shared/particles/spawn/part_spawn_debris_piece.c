#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/damosel_lava_gun.h"

typedef struct __attribute__((packed)) {
    int values[2];
} Pair;

/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x50];
    /* 0x50 */ f32 scale;
} DebrisVars;

/* KEPT: an array, because retail builds its address in a register of its own. */
extern Pair g_debris_choice_pair[];
extern int g_debris_piece_counter __attribute__((sda));
/* Spawns a PARTICLE_SWIRLING; blend is its Particle.blend. */
extern void *CreateType6DObject(void *position, void *velocity, int blend, float size);

/* Creates a small piece that flies from a position in a direction. The pieces are drawn in two ways in turn. */
void part_spawn_debris_piece(Moby *moby, void *position, VecQuad *direction)
{
    struct {
        VecQuad velocity;
        Pair choices;
    } temp;
    DamoselLavaGunVars *vars = moby->pvars;
    float size;
    int *blend;

    temp.velocity = *direction;
    vec_scale_to_length(&temp.velocity, &temp.velocity, 0.05f);
    temp.choices = g_debris_choice_pair[0];
    blend = temp.choices.values;
    size = math_random_float_range(0.05f, 0.1f);
    blend += g_debris_piece_counter % 2;
    CreateType6DObject(position, &temp.velocity, *blend, size * vars->stream_speed * 0.1f);
    g_debris_piece_counter += 1;
}
