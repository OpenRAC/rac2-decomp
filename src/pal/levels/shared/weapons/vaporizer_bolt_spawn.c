#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
/* vaporizer_bolt_spawn_pal, the PAL copy of vaporizer_bolt_spawn: the same C, with the frame rate 50 Hz
   (0.02f), and the bolt and fade frame counts scaled 5/6. */
/* Spawns a bolt effect moby (class 0xCF7) from a position and velocity: the state block holds its
   frame count and rate, its fade, and a slot from a three-way counter; mode 1 aims it at the camera,
   mode 2 first steps it once and flags a hit. Needs -g (pre-div.s nop pair). */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"

typedef struct { char prefix[0x30]; unsigned char stamp,enabled; short tag; } HeaderView;

typedef struct {
    char pad00[0x10];
    int frames;
    float rate;
    short slot, id;
    char *target;
    short age, fadeFrames;
    float fadeRate;
    int mode;
    char pad2C[4];
    VecQuad velocity, origin;
} BoltState;

extern void vaporizer_bolt_start_trail_sample_pal(char *);
extern int vaporizer_bolt_test_hit_pal(char *,char *);
extern unsigned char g_beam_weapon_index[];
extern int g_vaporizer_bolt_fade_frames __attribute__((sda));
extern unsigned int g_vaporizer_bolt_slot_counter __attribute__((sda));
extern CameraSystem g_camera_l00;
/* Only the measured header fields are viewed; this is not a whole-object size. */

char *vaporizer_bolt_spawn_pal(char *position,char *velocity,int id,int mode)
{
    VecQuad direction, previous;
    Moby *object;
    char *location;
    BoltState *state;
    float frames;
    HeaderView *header;
    unsigned char stamp;
    int next;
    if (id == -1 || save_is_record_value(MOBY_CLASS_VAPORIZER,id) == 0) return 0;
    object=CreateMoby(0xcf7 /* moby class 3319 */);
    if (object != 0) {
        object->update_dist = 0xFF;
        object->draw_dist = 0xFF;
        object->in_view = 1;
        location=object->position;
        state=object->pvars;
        qcopy(location,position);
        object->state=0;
        vec_add_transformed_or_copy(state,velocity,position);
        frames=PAL_SPEED(PER_SEC(1)) * (&g_weapon_table_l00[g_beam_weapon_index[0]])->shot_speed;
        state->frames=PAL_FRAMES(FloatToInt(128.0f / frames));
        /* Call and division in one statement: retail has no line label between them,
           so no division padding (docs/build/compiler-notes.md). */
        state->rate=1.0f/IntToFloat(state->frames);
        state->id=id;
        state->target=level_get_slot_body(MOBY_CLASS_VAPORIZER,id);
        state->age=0;
        state->fadeFrames=PAL_FRAMES(g_vaporizer_bolt_fade_frames);
        state->fadeRate=1.0f/IntToFloat(state->fadeFrames);
        state->mode=mode;
        gravity_get_up_direction(location,&direction,1);
        FastVecScale(&direction,&direction,-1.0f);
        moby_build_axes(object,(char *)&direction);
        if (g_vaporizer_bolt_slot_counter > 3) g_vaporizer_bolt_slot_counter=0;
        state->slot=g_vaporizer_bolt_slot_counter;
        g_vaporizer_bolt_slot_counter=((int)(g_vaporizer_bolt_slot_counter+1))%3;
        vaporizer_bolt_start_trail_sample_pal(object);
        if (mode == 1) {
            qcopy(&state->origin,(char *)g_camera_l00.pos);
            vec_scale_to_length(&state->velocity,(char *)g_camera_l00.matrix[0],FastVecLength(velocity));
        }
        if (mode == 2) {
            qcopy(&previous,position);
            FastVecAdd(location,position,velocity);
            if (vaporizer_bolt_test_hit_pal(object,(char *)&previous) != 0) object->state=2;
        }
    }
    return object;
}
