#include "include_asm.h"
/* func_0030C440: the resident copy of func_L00_00396288 (beam actor), over the boot's own
   light table, matrix and flags. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad quad; float f[4]; } Vector;
typedef struct {
    Vector start, end;
    void *target;
    float length;
    int unknown28, timer, light, fade;
    short cooldown;
    char unknown3A[6];
    int sound;
} BeamState;
extern char g_pad_state[] NOT_SDA;
extern u8 g_sound_state[] NOT_SDA;
extern float g_beam_scale_factor NOT_SDA;
extern float g_camera_basis_vectors[4][4];
typedef struct { float color[4]; float pos[3]; float radius; } Light;
extern Light g_dynamic_lights[];
extern int g_beam_reset_flag __attribute__((sda));
extern int gfx_add_point_light(void *, int, float, float);
extern int fast_dec_word_timer(void *);
extern void beam_draw_ribbons_level(void *);
extern void stub_empty_10(void);
extern void SpawnEffectBurst(void *, int);
extern void gfx_free_point_light(int), matrix_mul_vec3(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *), InitializeBoltPointChain(void *), beam_update_chain_points(void *);
extern void stub_empty_11(void);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern float IntToFloat(int);
/* Maintains the beam's endpoint, light fade and looping sound state. */
void beam_actor_update(Moby *actor) {
    Vector offset;
    BeamState *beam = actor->pvars;
    float fade;
    int stopping = g_hero.items[0].state == HERO_ITEM_RELEASED;
    int active;
    if ((((HeroWords *)g_pad_state)->u[0x1A4 / 4] & g_hero.items[0].button_mask) && !g_hero.item_use_locked)
        beam->length = 0.8f;
    g_beam_scale_factor = 0.9f;
    active = 0;
    if ((s32)g_hero.lock_moby && actor->state != 4 && actor->state && !g_hero.item_use_locked && g_hero.state.current != HERO_STATE_STAND_STILL) {
      if (!beam->timer) {
        if (beam->light == -1) beam->light = gfx_add_point_light(actor->position, 0, 7.5f, 0);
        else if (beam->fade < 10) beam->fade++;
        active = 1;
        qcopy(&beam->start, actor->position);
        beam->start.f[2] += 0.7f;
        qcopy(&beam->end, &beam->start);
        beam->length += (12.0f - beam->length) * 0.07f;
        if (g_hero.state.current == HERO_STATE_LOOK) {
            offset.f[0] = 1.2f; offset.f[1] = 0; offset.f[2] = 0;
            matrix_mul_vec3(&offset, &offset, g_camera_basis_vectors);
            beam->start.f[2] = offset.f[2] + actor->position[2];
            beam->start.f[0] = offset.f[0] + g_hero.motion.pos[0];
            beam->start.f[1] = offset.f[1] + g_hero.motion.pos[1];
            offset.f[0] = beam->length; offset.f[1] = 0; offset.f[2] = 0;
            matrix_mul_vec3(&offset, &offset, g_camera_basis_vectors);
            FastVecAdd(&beam->end, &beam->start, &offset);
        } else if (g_hero.item_near_wall == 1) {
            moby_transform_joint_to_world(actor, 0, (char *)&beam->start);
            offset.f[0] = 0; offset.f[1] = -beam->length; offset.f[2] = 0;
            matrix_mul_vec3(&offset, &offset, actor->rot_rows);
            FastVecAdd(&beam->end, &beam->start, &offset);
        } else {
            moby_transform_joint_to_world(actor, 0, (char *)&beam->start);
            vec_scale_to_length(&beam->end, g_hero.basis, beam->length);
            FastVecAdd(&beam->end, &beam->start, &beam->end);
        }
        InitializeBoltPointChain(actor); beam_update_chain_points(actor);
        gfx_register_overlay_draw_callback(beam_draw_ribbons_level, actor);
      }
    } else
        beam->target = 0;
    if (!active) {
        g_beam_reset_flag = 1;
        if (beam->fade > 0) beam->fade--;
    }
    switch (actor->state) {
    case 0:
        beam->timer = 16;
        beam->light = gfx_add_point_light(&beam->start, 0, 0, 0);
        g_beam_reset_flag = 1;
        actor->state = 1;
        beam->cooldown = 20; beam->target = 0; beam->sound = -1;
        PlayMobySound(1, 0, actor);
        break;
    case 1:
        fast_dec_word_timer(&beam->timer);
        if (beam->sound != -1) {
            u8 *sound = g_sound_state + beam->sound * 0x70;
            if (*(u8 **)(sound + 0x88) == actor && sound[0x74])
                snd_stop_voice(beam->sound);
        }
        beam->sound = -1;
        if (active) { stub_empty_10(); actor->state = 3; }
        if ((((HeroWords *)g_pad_state)->u[0x1A4 / 4] & g_hero.items[0].button_mask) && !g_hero.item_use_locked) {
            SpawnEffectBurst(actor, 20);
            if (active) { stub_empty_10(); actor->state = 3; }
            else { PlayMobySound(2, 0, actor); beam->target = 0; actor->state = 1; stub_empty_11(); }
        }
        break;
    case 3:
        {
            u8 *sound = g_sound_state + beam->sound * 0x70;
            if (*(u8 **)(sound + 0x88) != actor || !sound[0x74]) beam->sound = PlayMobySound(0, 4, actor);
        }
        if ((((HeroWords *)g_pad_state)->u[0x1A8 / 4] & g_hero.items[0].button_mask) || !active || g_hero.item_use_locked) {
            beam->target = 0; beam->length = 0;
            stub_empty_11(); actor->state = 1;
        }
        break;
    case 2: case 4: case 5: default: break;
    }
    if (beam->light != -1) {
        Light *lights;
        qzero_nc(&offset);
        offset.f[0] = 2; offset.f[2] = 2;
        matrix_mul_vec3(&offset, &offset, g_hero.basis);
        lights = g_dynamic_lights;
        lights[beam->light].pos[0] = g_hero.motion.pos[0] + offset.f[0];
        lights[beam->light].pos[1] = g_hero.motion.pos[1] + offset.f[1];
        lights[beam->light].pos[2] = g_hero.motion.pos[2] + offset.f[2];
        lights[beam->light].radius = 7.5f;
        fade = IntToFloat(beam->fade) * 0.1f;
        lights[beam->light].color[2] = fade;
        lights[beam->light].color[1] = fade * 0.7f;
        lights[beam->light].color[0] = lights[beam->light].color[1];
        if (!stopping) return;
        if (beam->light != -1) { gfx_free_point_light(beam->light); beam->light = -1; }
    }
    if (stopping && beam->light == -1) actor->state = 4;
}

