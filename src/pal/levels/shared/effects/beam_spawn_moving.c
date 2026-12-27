#include "common.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "game/save.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"

typedef struct {
    char pad00[0x10];
    short frames, mode;
    float rate;
    short slot, handle;
    char *target;
    VecQuad velocity, origin;
} BeamState;

extern unsigned char g_beam_weapon_index[];
extern unsigned int g_beam_spawn_slot_counter __attribute__((sda));
extern CameraSystem g_camera_l00;
extern void trail_store_sample_pal(void *);
extern int beam_test_segment_hit_pal(char *, void *);

/* Spawn and configure one moving beam effect. */
char *beam_spawn_moving_pal(void *position, void *velocity, int handle, int mode)
{
    float normal[4], previous[4];
    Moby *moby;
    BeamState *state;
    float speed;
    if (handle == -1 || !save_is_record_value(MOBY_CLASS_PULSE_RIFLE, handle))
        return 0;
    moby = CreateMoby(MOBY_CLASS_MOVING_BEAM);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        state = moby->pvars;
        qcopy(moby->position, position);
        moby->state = 0;
        state->mode = mode;
        vec_add_transformed_or_copy(state, velocity, position);
        speed = (&g_weapon_table_l00[g_beam_weapon_index[0]])->shot_speed * (0.020000001f);
        state->frames = PAL_FRAMES(FloatToInt(128.0f / speed));
        state->rate = 1.0f / IntToFloat(state->frames);
        state->handle = handle;
        state->target = level_get_slot_body(MOBY_CLASS_PULSE_RIFLE, handle);
        gravity_get_up_direction(moby->position, normal, 1);
        FastVecScale(normal, normal, -1.0f);
        moby_build_axis_vectors(moby, (char *)normal);
        if (g_beam_spawn_slot_counter >= 4)
            g_beam_spawn_slot_counter = 0;
        state->slot = g_beam_spawn_slot_counter;
        g_beam_spawn_slot_counter = (int)(g_beam_spawn_slot_counter + 1) % 3;
        trail_store_sample_pal(moby);
        if (mode == 1) {
            qcopy(&state->origin, g_camera_l00.pos);
            vec_scale_to_length(&state->velocity, g_camera_l00.matrix[0], FastVecLength(velocity));
        }
        if (mode == 2) {
            qcopy(previous, position);
            FastVecAdd(moby->position, position, velocity);
            if (beam_test_segment_hit_pal(moby, previous))
                moby->state = 2;
        }
    }
    return moby;
}
