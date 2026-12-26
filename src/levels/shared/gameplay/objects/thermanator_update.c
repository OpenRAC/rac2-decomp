#include "common.h"

/* The game's input and level state, reached through their absolute names. */
extern struct {
    char pad0[0x1230];
    int input;
    char pad1234[0x10];
    int mode;
    char pad1248[0x104C];
    int planet;
} D_00189E20;
extern int g_pad_pressed_flags;

/* Both differ per level. The colours are one block: element 0 is the one-instruction
 * load the delay slot can take, while +4/+8/+12 are the backend's two-instruction form. */
extern int g_thermanator_game_time[] __attribute__((sda));
extern int g_thermanator_level_beam_colors[] __attribute__((sda));

extern void moby_transform_joint_to_world(void *, int, void *);
extern float game_get_override_value(float);
extern void CalculateAimedLaunchVelocity(void *, void *, char *, float, float, float, float, char *);
extern int coll_trace_projectile_to_impact(float *, float *, float *, float *, void *, void *, int *, float);
extern void moby_set_entry_list_flag_byte(int, int);
extern float IntToFloat(int);
extern void start_equipped_item_animation(void);
extern void cancel_hero_item_animation(void);
extern char *part_spawn_flying_chunk_b(int, void *, void *);
extern char *part_spawn_flying_chunk_a(int, void *, void *);
extern int fast_dec_word_timer(void *);
extern float FastVecLength(void *);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int gfx_blend_colors_by_cycle(int, int, int, int);
extern void gauge_popup_show(int, int, int, float);
extern void gfx_add_draw_callback_third(void *, void *);
extern void moby_update_attached_effect_by_state(char *);

typedef struct TargetClass {
    char pad0[0x46];
    s16 type;
} TargetClass;

typedef struct Target {
    char pad0[0x20];
    u8 state;
    u8 slot;
    char pad22[2];
    TargetClass *class;
    char pad28[0x40];
    void *vars;
    char pad6C[0x50];
    u8 progress;
} Target;

typedef struct TargetVars {
    char pad0[0x14];
    u8 reverse;
    u8 maximum;
    s16 disabled;
} TargetVars;

typedef struct BeamVars {
    float unknown0[4];
    float endpoint[4];
    float normal[4];
    float position[4];
    int valid;
    int unknown44;
    float smoothed;
    float fraction;
    float fade;
    Target *hit;
    int countdown;
    int reverse;
    int disabled;
} BeamVars;

/* Per-frame update of a Thermanator moby (class 4016): it fires a beam at a target in front of it while the player holds the button, and shows the target progress on the HUD. */
void thermanator_l24_update(Target *moby)
{
    BeamVars *pvars = moby->vars;
    Target *hit;
    float *beam_start;
    float velocity[4] __attribute__((aligned(16)));
    float jittered_velocity[4] __attribute__((aligned(16)));
    float range, ratio, speed;
    int color_a, color_b;

    beam_start = pvars->position;
    moby_transform_joint_to_world(moby, 0, beam_start);
    range = game_get_override_value(4.5f);
    if (g_hero_state.planet == 29) {
        range += 6.5f;
    }
    pvars->hit = 0;
    pvars->valid = 0;
    CalculateAimedLaunchVelocity(velocity, beam_start, 0, 0.00001f, range, 0.25f, 0.0030555558f, 0);
    coll_trace_projectile_to_impact(beam_start, velocity, pvars->endpoint, pvars->normal, moby, &pvars->hit, 0, 0.0030555558f);
    hit = pvars->hit;
    if (hit != 0) {
        if (hit->class->type == 18) {
            TargetVars *target = hit->vars;
            target->maximum = 25;
            if (pvars->hit->slot != 255) {
                moby_set_entry_list_flag_byte(pvars->hit->slot, 25);
            }
            ratio = IntToFloat(pvars->hit->progress);
            ratio /= IntToFloat(target->maximum);
            pvars->fraction = ratio;
            if (target->reverse) {
                pvars->fraction = 1.0f - ratio;
                if (pvars->fraction == 0.0f) {
                    pvars->fraction = -0.001f;
                }
            }
            pvars->reverse = target->reverse;
            pvars->disabled = target->disabled != 0;
            pvars->valid = 1;
        }
    } else {
        pvars->fraction = -1000.0f;
    }

    switch (moby->state) {
    case 0:
        moby->state = 1;
        /* fall through: retail's table sends state 0 into state 1's store */
    case 1:
        moby->state = 2;
        break;
    case 2:
        if ((g_pad_pressed_flags & g_hero_state.input) && pvars->hit && pvars->valid && !pvars->disabled) {
            start_equipped_item_animation();
            moby->state = 3;
            if (!pvars->reverse) {
                part_spawn_flying_chunk_b((int)moby, pvars->position, velocity);
            } else {
                part_spawn_flying_chunk_a((int)moby, pvars->position, velocity);
            }
            snd_play_from_class_bank(1, 0, (char *)moby, 0xFB0);
            if (pvars->reverse) {
                pvars->countdown = 14;
            } else {
                pvars->countdown = 7;
            }
        }
        break;
    case 3:
        if (!(g_pad_pressed_flags & g_hero_state.input) || !pvars->hit || !pvars->valid || pvars->disabled) {
            cancel_hero_item_animation();
            moby->state = 2;
        } else if (fast_dec_word_timer(&pvars->countdown)) {
            qcopy(jittered_velocity, velocity);
            speed = FastVecLength(jittered_velocity);
            jittered_velocity[0] += math_random_float_range(-0.005f, 0.005f);
            jittered_velocity[1] += math_random_float_range(-0.005f, 0.005f);
            jittered_velocity[2] += math_random_float_range(-0.005f, 0.005f);
            vec_scale_to_length(jittered_velocity, jittered_velocity, speed);
            if (!pvars->reverse) {
                part_spawn_flying_chunk_b((int)moby, pvars->position, jittered_velocity);
            } else {
                part_spawn_flying_chunk_a((int)moby, pvars->position, jittered_velocity);
            }
            snd_play_from_class_bank(1, 0, (char *)moby, 0xFB0);
            if (pvars->reverse) {
                pvars->countdown = 14;
            } else {
                pvars->countdown = 7;
            }
        }
        break;
    case 4:
        break;
    }

    if (g_hero_state.mode == 3) {
        moby->state = 4;
        pvars->fade -= 0.02f;
    } else {
        pvars->fade += 0.01f;
    }
    if (pvars->fade > 1.0f) {
        pvars->fade = 1.0f;
    } else if (pvars->fade < 0.0f) {
        pvars->fade = 0.0f;
    }

    if (pvars->fraction > -100.0f) {
        if (pvars->smoothed < -100.0f) {
            pvars->smoothed = pvars->fraction;
        } else if (pvars->fraction < pvars->smoothed - 0.01f) {
            pvars->smoothed -= 0.01f;
        } else if (pvars->smoothed + 0.01f < pvars->fraction) {
            pvars->smoothed += 0.01f;
        } else {
            pvars->smoothed = pvars->fraction;
        }
    } else {
        pvars->smoothed = pvars->fraction;
    }

    color_a = gfx_blend_colors_by_cycle(g_thermanator_game_time[0], 90, g_thermanator_level_beam_colors[0], g_thermanator_level_beam_colors[1]);
    color_b = gfx_blend_colors_by_cycle(g_thermanator_game_time[0], 90, g_thermanator_level_beam_colors[2], g_thermanator_level_beam_colors[3]);
    if (pvars->smoothed >= 0.0f && pvars->smoothed <= 1.0f) {
        gauge_popup_show(0, color_a, color_b, pvars->smoothed);
    }
    gfx_add_draw_callback_third(moby_update_attached_effect_by_state, moby);
}
