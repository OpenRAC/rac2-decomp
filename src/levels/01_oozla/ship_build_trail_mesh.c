#include "common.h"
#include "structs/particle.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/moby.h"

extern CameraSystem g_camera_l01;

extern char *g_trail_flag_byte;

typedef struct {
    /* Retail stores and then reloads this pointer before querying the joint. */
    void *volatile f20;
    char pad3[2];
    short f26;
    void *f28;
} Tail;

typedef struct {
    char pad0[1];
    char f01;
    char f02;
    char f03;
    int f04;
    char f08;
    char f09;
    char pad2[2];
    float f0C;
    VecQuad f10;
    Tail tail;
} ObjectView;

extern int g_level_group_index __attribute__((sda));

extern int g_text_pulse_counter_l01;

extern ScenePlaybackState g_scene_playback_state_l01;

/* Builds the four-slice trail mesh for the ship's current colour. */
void ship_build_trail_mesh(char *trail_source) {
    char buffer[0x40];
    char end[0x10];
    int kind;
    int i;
    int offset;
    char *dest;
    ScenePlaybackState *state;

    if (g_level_group_index != 1)
        return;
    kind = -1;
    if ((unsigned)(g_text_pulse_counter_l01 - 0x2A0) < 0xB5)
        kind = 0x44;
    else if ((unsigned)(g_text_pulse_counter_l01 - 0x355) <= 0xBC)
        kind = 0x43;
    if (kind == -1)
        return;
    vec_scale_to_length(end, trail_source + 0xC0, 0.05f);
    offset = 0x30;
    dest = buffer;
    state = &g_scene_playback_state_l01;
    for (i = 3; i >= 0; i--) {
        qcopy(dest, (void *)(offset + (int)state->capture + 0x20));
        FastVecAdd(dest, dest, end);
        offset -= 16;
        dest += 16;
    }
    DrawQuadWithRotatedUVs(buffer, kind, 2, 0xFF808080, 0);
}

ASM_FUNC("asm/levels", oozla_run_asm_routine);

/* Spawns a small effect object tied to a parent object and places it at the parent or at one of its joints. */
void *CreateAttachedType57Effect(Moby *parent, void *owner, int joint_index, float size)
{
    Particle *obj;
    char buf0[16];
    char buf1[16];
    Tail *tail_part;
    int random_value;
    int group_bits;

    obj = part_alloc(0x57);
    if (obj != 0) {
        tail_part = obj->data;
        tail_part->f20 = parent;
        tail_part->f26 = joint_index;
        tail_part->f28 = owner;
        if ((short)joint_index == -1) {
            qcopy(obj->position, (char *)parent + 0x10);
        } else {
            moby_transform_joint_to_world(*(void *volatile *)&obj->data[0], (short)joint_index, buf0);
            FastVecSub(buf1, g_camera_l01.pos, buf0);
            vec_scale_to_length(buf1, buf1, 0.4f);
            FastVecAdd(obj->position, buf0, buf1);
        }
        obj->spin = (char)rand();
        obj->color = (int)owner;
        random_value = FloatToInt(4.0f);
        group_bits = ((short)parent->draw_dist >> 5) * 16;
        obj->blend = 0x48;
        obj->shape = 0;
        *(float *)((u8 *)obj + 0xC) = size;
        obj->draw_range = (char)(group_bits + random_value);
        obj->texture = *g_trail_flag_byte;
    }
    return obj;
}
