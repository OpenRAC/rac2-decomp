#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTodanoPathMoverVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0x7C];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ u8 pad_E4[0x8];
    /* 0xEC */ s32 extent;
    /* 0xF0 */ f32 unk_F0;
} UpdateTodanoPathMoverVars;

extern u8 g_moby_nibble_table[];
typedef struct { u8 pad[0x74]; u8 active; u8 pad75[0x13]; s32 owner; } SoundAnchor;
extern u8 g_sound_state[];
extern struct { u8 pad[0x464]; u8 flags[0]; } g_object_flags;
extern s32 g_current_map_index;
extern s32 g_debris_sound_handle MACRO_ADDR;
extern s32 g_debris_sound_owner MACRO_ADDR;
extern s32 g_frame_l12_counter;
typedef struct { u8 pad[0x30]; f32 position[4]; u8 pad40[0x40]; } PathNode;
extern PathNode *g_path_waypoint_table MACRO_ADDR;
extern s32 D_L12_001B29C8_gp SDATA(D_L12_001B29C8);
extern s32 D_L12_001B1E00_gp SDATA(D_L12_001B1E00);
extern s32 D_L12_001B1E08_gp SDATA(D_L12_001B1E08);
extern s32 D_L12_001B1E10_gp SDATA(D_L12_001B1E10);
extern s32 g_pulse_color_a0, g_pulse_color_a1, g_pulse_color_b0, g_pulse_color_b1, g_pulse_color_c0, g_pulse_color_c1;
extern void DeleteMoby(void *);
/* Typed interleaving preserves the three GPR and three FP inputs. */
extern void pushable_moby_update(void *, void *, f32, f32, f32, s32);
extern f32 vec_distance_xy(void *, void *), FastVecLength(void *), IntToFloat(s32);
extern void FastVecSub(void *, void *, void *), FastVecAdd(void *, void *, void *), vec_scale_to_length(void *, void *, f32);
/* The pointer and four FP inputs retain their physical EE ABI slots. */
extern void math_approach_target_with_braking(f32, f32, f32, f32, void *);
extern void moby_set_state(void *, s32, s32), mat_combine_and_store(void *, void *, void *, void *);
extern s32 flag_set_first_pending(void *), snd_play_from_class_bank(s32, s32, void *, s32);
extern u32 PulseColor(u32, u32, f32);
typedef struct { u8 pad[0x78]; u32 color; } ColorActor;
/* Moves a platform along its path towards a node, pulses its colour, and carries the hero with it. */
void UpdateTodanoPathMover(Moby *self) {
    f32 oldpos[4], oldrot[4], temp[4], delta[4];
    UpdateTodanoPathMoverVars *st = self->pvars;
    u16 flag = (u16)self->uid;
    s32 saved_bits;
    if (g_object_flags.flags[(s16)flag] ||
        ((saved_bits = g_moby_nibble_table[((s16)flag >> 1) + (g_current_map_index << 10)]),
         (flag & 1) ? ((saved_bits >> 4) & 7) : (saved_bits & 7))) {
        DeleteMoby(self);
        return;
    }
    qcopy(oldpos, self->position);
    qcopy(oldrot, self->rot);
    switch (self->state) {
    case 0:
        self->flags |= MOBY_IS_TARGET;
        st->unk_DC |= 1;
        self->state = 1;
        g_debris_sound_handle = 0;
        break;
    case 1:
        pushable_moby_update(self, st->unk_50, 1.5f, 1.5f, 0.1f, st->extent);
        if (st->unk_E0 != -1) {
            qcopy(temp, g_path_waypoint_table[st->unk_E0].position);
            if (vec_distance_xy(self->position, temp) < 1.0f) {
                self->flags &= ~MOBY_IS_TARGET;
                st->unk_F0 = FastVecLength(st->unk_50);
                self->state = 2;
            }
        }
        break;
    case 2: {
        f32 angle;
        FastVecSub(delta, g_path_waypoint_table[st->unk_E0].position, self->position);
        angle = FastVecLength(delta);
        math_approach_target_with_braking(angle, 0.0055555557f, 0.0055555557f, 0.06666667f, &st->unk_F0);
        vec_scale_to_length(temp, delta, st->unk_F0);
        FastVecAdd(self->position, self->position, temp);
        if (angle < 0.001f) moby_set_state(self, 3, -1);
        break;
    }
    case 3:
        if (flag_set_first_pending(self)) snd_play_from_class_bank(2, 0, self, 0x10e9);
        break;
    }
    if (self->in_view && self->state != 3 && self->state != 4) {
        f32 phase = IntToFloat(D_L12_001B29C8_gp % 60);
        f32 period = IntToFloat(60);
        phase *= 6.28318548f;
        phase /= period;
        ((ColorActor *)self)->color = PulseColor(D_L12_001B1E00_gp, g_pulse_color_a1, phase - 3.14159274f);
    }
    if (self->in_view && self->state == 3) {
        f32 phase = IntToFloat(g_frame_l12_counter % 60);
        f32 period = IntToFloat(60);
        phase *= 6.28318548f;
        phase /= period;
        ((ColorActor *)self)->color = PulseColor(D_L12_001B1E08_gp, g_pulse_color_b1, phase - 3.14159274f);
    }
    if (self->in_view && self->state == 4) {
        f32 phase = IntToFloat(g_frame_l12_counter % 60);
        f32 period = IntToFloat(60);
        phase *= 6.28318548f;
        phase /= period;
        ((ColorActor *)self)->color = PulseColor(D_L12_001B1E10_gp, g_pulse_color_c1, phase - 3.14159274f);
        {
        SoundAnchor *sound = (SoundAnchor *)(g_debris_sound_handle * 112 + (s32)g_sound_state);
        if (sound->owner != g_debris_sound_owner || !sound->active) {
            g_debris_sound_handle = snd_play_from_class_bank(2, 0, self, 0x10e9);
            g_debris_sound_owner = (s32)self;
        }
        }
    }
    FastVecSub(temp, self->position, oldpos);
    mat_combine_and_store((u8 *)st + 0xa0, temp, oldrot, self->rot);
}
