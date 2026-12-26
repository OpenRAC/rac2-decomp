#include "include_asm.h"

#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HeroCheckVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0xC];
    /* 0x38 */ s32 lock_mode;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ void *player;
    /* 0x4C */ u8 pad_4C[0x8];
    /* 0x54 */ s32 unk_54;
} HeroCheckVars;

extern float math_random_angle(void);
extern float math_random_float_range(float angle, float speed);
extern float FastCos(float angle);
extern float FastSin(float angle);
extern int math_random_int_range(int angle, int speed);
extern int math_random_int_below(int angle);
extern void *part_spawn_water_drop_pal(char *p, float *q, int angle, int speed);

/* func_00329768 uses small data in 00329768-g8.c. */



/* Per frame: scales the value one helper returns by the factor another helper returns, stores both scaled samples and a third sample into a three-float record, and hands the record to a setter with two selector results. */
void part_emit_spark_burst_pal(char *self)
{
    float velocity[3];
    float angle;
    float speed;
    int i;
    int life;
    int kind;

    for (i = 47; i >= 0; i--) {
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, 0.060000002f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = math_random_float_range(0.060000002f, 0.13000001f);
        life = math_random_int_range(90, 120);
        kind = math_random_int_below(2);
        part_spawn_water_drop_pal(self + 16, velocity, kind, life);
    }
}


extern unsigned char *g_hit_result[];
extern MusicStreamState g_music_state;
extern int snd_resume_music_stream(void);
extern void moby_set_byte_on_group(int, int);
extern void STUB_printf(const char *, ...);
extern char g_str_hero_under_falling_debug[];
extern int g_surface_height_tiles[] __attribute__((sda));
extern int g_surface_box_count[] __attribute__((sda));
extern int SampleSurfaceHeightMap(float *, float *, float, float, float);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern int stub_empty_30(void);

/* Checks whether a falling chunk is over the hero: the chunk lands on the hero, ripples the
   water, counts the hit and may resume the music (PAL: same as USA v1.01). */
void hero_check_under_falling_object_pal(Moby *self)
{
    unsigned char *target = g_hit_result[0];
    HeroCheckVars *state = self->pvars;
    Moby *object;
    unsigned char *obj_state;
    char *object_vars;
    float unused_hit[4];
    float surface_point[4];
    MusicStreamState *music;
    int mode;

    if (target == 0) {
        if (state->lock_mode != 2)
            return;
    }
    mode = state->lock_mode;
    object = target;
    if (mode == 2)
        object = state->player;
    if (object->pclass->type == 18) {
        obj_state = object->pvars;
        if (obj_state != 0) {
            if (*(short *)(obj_state + 0x16) == 0) {
                *(int *)surface_point = 0;
                if (mode != 2)
                    SampleSurfaceHeightMap(surface_point, unused_hit, self->position[0], self->position[1], self->position[2]);
                else
                    SampleSurfaceHeightMap(surface_point, unused_hit, state->unk_20, state->unk_24, state->unk_28);
                object_vars = object->pvars;
                if (self->position[2] > surface_point[0] && *(float *)(object_vars + 0xC) == 0.0f) {
                    state->player = object;
                    state->lock_mode = 2;
                    return;
                }
                if (obj_state[0x14] == 0) {
                    RippleDisturb(g_surface_height_tiles[0], g_surface_box_count[0], 1, self->position[0], self->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        object->unk_BC += 1;
                        if (object->unk_BC >= 25) {
                            music = &g_music_state;
                            if (music->secondary.state == STREAM_READY && music->secondary.track < 6000)
                                snd_resume_music_stream();
                        }
                        if (object->group != MOBY_NO_GROUP)
                            moby_set_byte_on_group(object->group, object->unk_BC);
                    }
                }
                state->unk_44 = 0;
            } else {
                state->unk_44 = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, object->oclass);
        }
        state->lock_mode = 1;
    } else {
        state->lock_mode = 0;
    }
}

