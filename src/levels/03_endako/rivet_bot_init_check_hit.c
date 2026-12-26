#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoRivetBotVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x64];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0xC];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ u8 pad_12C[0x4];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x9C];
    /* 0x1D8 */ s32 unk_1D8;
    /* 0x1DC */ u8 pad_1DC[0x34];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ u8 pad_218[0x138];
    /* 0x350 */ s32 unk_350;
} EndakoRivetBotVars;

extern int FloatToInt(float);
extern void moby_set_state(void *, int, int);
extern float g_rivet_bot_rate_c __attribute__((sda));
extern float g_rivet_bot_rate_a __attribute__((sda));
extern float g_rivet_bot_rate_b __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern void DeleteMoby(void *);
extern void anim_start_blended(void *, int, int, int);
extern void moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void rivet_bot_mark_stream(u8 *);


/* Sets up the path robot on its first frame and checks if it was hit. */
void rivet_bot_init_check_hit(Moby *self) {
    EndakoRivetBotVars *st = self->pvars;

    if (self->state == 0) {
        ((u8 *)st)[0x48] = FloatToInt(20.0f);
        ((u8 *)st)[0x4A] = FloatToInt(14.399999618530273f);
        ((u8 *)st)[0x60] = 7;
        st->unk_8C = 0.4000000059604645f;
        st->unk_98 = 3;
        st->unk_80 = 0.5f;
        st->unk_84 = 0.5f;
        st->unk_90 = self->position[2] - 2.0f;
        st->unk_138 |= 0x15;
        st->unk_134 = 0.05000000074505806f;
        st->unk_104 = 0.25f;
        st->unk_100 = 0.5f;
        st->unk_108 = 0.75f;
        st->unk_10C = 0.75f;
        st->unk_110 = 0.7853982448577881f;
        st->unk_130 = 0.523598849773407f;
        ((u8 *)st)[0x28] = 3;
        st->unk_1D8 = -1;
        st->unk_350 = -1;
        if (st->unk_210 == -1) {
            DeleteMoby(self);
            return;
        }
        moby_set_state(self, 1, 0);
        if (self->next_seq != 0)
            anim_start_blended(self, 0, 0, 0);
    }
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_pose_buffer) < 48.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x2D;
        }
    }
    st->unk_128 = g_rivet_bot_rate_c * 0.01666666753590107f;
    st->unk_120 = g_rivet_bot_rate_a * 0.00027777778450399637f;
    st->unk_124 = g_rivet_bot_rate_b * 0.00027777778450399637f;
    if (moby_apply_damage_to_object(self, (u8 *)st + 0x50, 0))
        rivet_bot_mark_stream(self);
    weapon_select_aim_target(self, st->unk_214, 0, 0, 16.0f, 0.0f);
}
