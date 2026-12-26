#include "include_asm.h"
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateSnivelakContactSparks2Vars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ s32 loop_handle;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} UpdateSnivelakContactSparks2Vars;

/* func_PAL_L16_0041D030, the PAL copy of func_L16_00417DB0: the same C, where both spin steps
   scale by 1.2 for 50 Hz and the second func_002C2210 argument 15 becomes 12. */

typedef struct {
    VecQuad player, velocity, previous, point;
} SparkWorkspace;

extern char *g_moby_instance_table MACRO_ADDR;
/* Resident position and collision pointer, at +0 and +0x2210. */
extern struct {
    float position[4];
    char pad[0x2200];
    char *collision;
} g_hero_position;
extern struct {
    char pad[0x18];
    char *owner;
    char pad1[4];
    VecQuad point;
} D_L16_001BFF40;
/* These offsets are relative to a 0x70-stride sound anchor, not an array element extent. */
typedef struct SoundAnchor {
    char pad[0x74];
    unsigned char active;
    char pad1[0x13];
    char *owner;
} SoundAnchor;
extern SoundVoices g_sound_state;

extern int IsPointInCuboid(void *, int);
extern float math_random_float_range(float, float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void moby_bind_small_data_words(void *);
extern int moby_count_group_not_in_state(int, int);
extern int coll_test_point(void *, int, void *, float);
extern int PlayMobySound(int, int, char *);
extern int math_random_int_below(int);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(float *, float, float, float);
extern float math_random_signed_float_range(float, float);
/* The integer and FP argument banks retain their independent EE ABI order. */
extern void *part_spawn_ground_effect(void *, int, unsigned int, float, float, int, int, void *, float, int);
extern void snd_stop_voice(int);

/* Animate the emitter and spawn three sparks at the qualifying collision point. */
void update_snivelak_contact_sparks_pal(Moby *object)
{
    SparkWorkspace local;
    UpdateSnivelakContactSparks2Vars *state = object->pvars;
    char *target;
    VoicePoolRow *sound;
    float speed, first_angle, second_angle, magnitude;
    int i, index, handle;

    if (object->state == 0) {
        object->state = 1;
        object->collision = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    }
    if (object->state == 1) {
        target = g_moby_instance_table + *(int *)state*0x100;
        if (target == 0 || *(unsigned char *)(target + 0x20) == 0xfe || *(unsigned char *)(target + 0x20) == 0xfd) {
            if (IsPointInCuboid(&g_hero_position, state->cuboid_index) != 0) {
                int snapshot = object->pclass->collision;
                object->state = 2;
                object->collision = snapshot;
            }
        }
    }
    if (object->state != 2)
        return;
    state->unk_10 += state->unk_14 * 1.2f;
    state->unk_18 += state->unk_1C * 1.2f;
    if (state->unk_10 >= 8.0f)
        state->unk_10 -= 8.0f;
    if (state->unk_18 >= 8.0f)
        state->unk_18 -= 8.0f;
    state->unk_14 = math_random_float_range(0.003f, 0.005f);
    state->unk_1C = math_random_float_range(0.001f, 0.0025f);
    gfx_add_draw_callback_third(moby_bind_small_data_words, object);
    if (moby_count_group_not_in_state(state->unk_04, -1) == 0) {
        object->collision = 0;
        object->state = 3;
    }
    qcopy(&local.player, &g_hero_position);
    ((float *)&local.player)[2] = ((float *)&local.player)[2] + 0.75f;
    if (coll_test_point(&local.player, 0, g_hero_position.collision, 0.5f) != 0 && g_coll_hit_result.owner != 0 && *(short *)(g_coll_hit_result.owner + 0xaa) == 0x10fb) {
        qcopy(&local.point, &g_coll_hit_result.point);
        {
            char *audio_bank = &g_sound_state;
            for (i = 2; i >= 0; i--) {
                int loop_handle = state->loop_handle;
                SoundAnchor *loop_sound = (SoundAnchor *)(audio_bank + 0x70*loop_handle);
                if (loop_sound->owner != object || loop_sound->active == 0)
                    state->loop_handle = PlayMobySound(1, 4, object);
                speed = math_random_float_range(1.0f, 2.0f);
                index = math_random_int_below(2);
                if (index == 0)
                    index--;
                first_angle = math_random_angle();
                second_angle = math_random_float_range(0.3490658998f, 1.535889864f);
                magnitude = math_random_float_range(0.05f, 0.1f);
                vec_build_spherical_offset((float *)&local.velocity, magnitude, first_angle, second_angle);
                qcopy(&local.previous, &local.point);
                ((float *)&local.point)[0] += math_random_signed_float_range(0.0f, 0.15f);
                ((float *)&local.point)[1] += math_random_signed_float_range(0.0f, 0.15f);
                ((float *)&local.point)[2] += math_random_signed_float_range(0.0f, 0.15f);
                part_spawn_ground_effect(&local.point, 12, 0xff803040u, speed*0.1f, speed, 0, index, &local.velocity, 0.006f, 0);
            }
        }
        return;
    }
    handle = state->loop_handle;
    if (handle != -1) {
        sound = VOICE_ROW(handle);
        if ((char *)sound->voice.moby == object && sound->voice.state != VOICE_FREE)
            snd_stop_voice(handle);
    }
    state->loop_handle = -1;
}
