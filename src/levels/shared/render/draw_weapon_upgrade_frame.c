#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "pvars/goal_controller.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/text.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawThreeObjectCountersVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x8];
    /* 0x70 */ s32 unk_70;
} DrawThreeObjectCountersVars;

extern unsigned int g_draw_enable_mask_l00;

extern short g_screen_overlay_active;

/* Clears the screen effects and sets the screen overlay colour from a flag, then applies it. */
void draw_weapon_upgrade_frame(void)
{
    clear_large_picture(0);
    gfx_set_clear_color_packet(0, 0, 0, 0x80);
    if (g_screen_overlay_active != 0)
        g_draw_enable_mask_l00 = 0x100FF;
    else
        g_draw_enable_mask_l00 = 0x70;
    RenderFrame();
}

extern void *part_spawn_hero_relative(void *, void *, int, float, int, int, int);
extern int g_burst_l00_particle_count __attribute__((sda));
extern int g_burst_color_pair[2];
extern float g_burst_y_velocity_range __attribute__((sda));
extern float g_burst_z_velocity_range;
extern float g_burst_speed_range[2];
extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;

/* Throws a burst of randomly aimed, randomly coloured particles from the controller's position. */
void part_l00_spawn_random_burst(Moby *object)
{
    union { VecQuad q; float f[4]; } vectors[2];
    GoalControllerVars *state=object->pvars;
    int saved=rand();
    int i=0;
    srand(state->random_seed);
    while(i<g_burst_l00_particle_count) {
        float speed,blend;
        int color;
        unsigned char random;
        vectors[1].q=0;
        vectors[1].f[0]=20.0f;
        i++;
        vectors[1].f[1]=math_random_signed_float_range(0.0f,g_burst_y_velocity_range);
        vectors[1].f[2]=math_random_signed_float_range(0.0f,g_burst_z_velocity_range);
        vectors[0].q=vectors[1].q;
        matrix_mul_vec3(vectors,vectors,(char *)g_camera_l00.matrix[0]);
        FastVecAdd(vectors,vectors,(char *)g_camera_l00.pos);
        speed=math_random_float_range(g_burst_speed_range[0],g_burst_speed_range[1]);
        blend=math_random_float_range(0.0f,1.0f);
        color=FastTweenColor(g_burst_color_pair[0],g_burst_color_pair[1],blend);
        random=math_random_int_below(255);
        part_spawn_hero_relative(vectors, &g_zero_vector_l00, color, speed, 2, random, 0);
    }
    srand(saved);
}

extern int sprintf(char *buffer, char *format, ...);

extern char g_str_burst_value_format[];

extern char g_str_burst_index_format[];

/* A six-word block of x/y pairs and a three-word block of colours. Retail reads
 * element 0 of each through $gp and the other elements as absolute macro loads at
 * an offset from the block, which keeps them out of the call delay slots
 * (docs/build/compiler-notes.md, "reorg: which global loads may fill a slot"). */
extern int g_burst_text_params_a[] MACRO_ADDR;

extern int g_burst_text_params_a_gp SDATA(D_L00_001AEE98);

extern int g_burst_text_params_b[] MACRO_ADDR;

extern int g_burst_text_params_b_gp SDATA(D_L00_001AEEB0);

/* Draws "Score: %d" (data+0x60), "Level: %d" (data+0x70 plus one) and "Score: %d"
 * (data+0x64) from the object's data (object+0x68), each at its own position and
 * colour. */
void DrawThreeObjectCounters(Moby *object)
{
    char buffer[0x100];
    DrawThreeObjectCountersVars *state = object->pvars;

    sprintf(buffer, g_str_burst_value_format, state->unk_60);
    text_draw_coloured(g_burst_text_params_a_gp, g_burst_text_params_a[1], g_burst_text_params_b[2], buffer, -1);
    sprintf(buffer, g_str_burst_index_format, state->unk_70 + 1);
    text_draw_coloured(g_burst_text_params_a[2], g_burst_text_params_a[3], g_burst_text_params_b[1], buffer, -1);
    sprintf(buffer, g_str_burst_value_format, state->unk_64);
    text_draw_coloured(g_burst_text_params_a[4], g_burst_text_params_a[5], g_burst_text_params_b_gp, buffer, -1);
}

typedef struct {
    Moby *target;
    int active;
    float intensity;
    int pad;
    short alpha[16];
    short texture[16];
    unsigned int color[16];
    float offset[16];
    float scale[16];
} FlareState;
extern FlareState g_lens_flare_state_l00;
extern int g_reticle_screen_params[] __attribute__((sda));
/* Effect texture base (.bss, set by lens_flare_update); read as retail's tied lui/lw. */
extern int g_lens_flare_textures[] __attribute__((sda));
/* Base sprite size, 64. */
extern int g_burst_base_size[];

/* Projects the flare target to the screen and draws its 14 sprites along the line
   through the screen centre, faded by distance and by how far off-centre it is
   (RAC1 draw_lens_flare; func_L08_003F7A48 draws 12). Both table bases are read
   through pointers set before the loop: reload rematerializes them inside it. */
void DrawLevelLensFlare(Moby *object)
{
    char *work = object->pvars;
    Vec4 screen;
    float center[4], delta[4], offset[4], location[4];
    float distance, fade, horizontal, vertical;
    unsigned long texture;
    int color;
    int i, size, left, top;
    int *baseSize;
    int *texBase;

    if (g_lens_flare_state_l00.active != 1 || (g_lens_flare_state_l00.target->state & 0x80)) {
        g_lens_flare_state_l00.active = 0;
        return;
    }
    if (g_lens_flare_state_l00.intensity <= 0.0f)
        return;
    distance = fast_vec_dist((char *)g_camera_l00.pos, work);
    baseSize = g_burst_base_size;
    center[0] = IntToFloat(g_reticle_screen_params[0]);
    center[1] = IntToFloat(g_reticle_screen_params[1]);
    gfx_project_world_point_to_screen(&screen, work);
    screen.f[0] = (screen.f[0] - IntToFloat(g_reticle_screen_params[2])) * 0.0625f;
    screen.f[1] = (screen.f[1] - IntToFloat(g_reticle_screen_params[3])) * 0.0625f;
    delta[0] = center[0] - screen.f[0];
    delta[1] = center[1] - screen.f[1];
    for (i = 0, texBase = g_lens_flare_textures; i < 14; ++i) {
        texture = GetEffectTextureDescriptor(*texBase + g_lens_flare_state_l00.texture[i]);
        offset[0] = delta[0] * g_lens_flare_state_l00.offset[i];
        offset[1] = delta[1] * g_lens_flare_state_l00.offset[i];
        location[0] = center[0] + offset[0];
        location[1] = center[1] + offset[1];
        fade = distance - 5.0f;
        if (fade > 1.0f)
            fade = 1.0f;
        else if (fade < 0.0f)
            fade = 0.0f;
        horizontal = math_fabs(delta[0]) / center[0] * -5.0f + 5.5f;
        if (horizontal > 1.0f)
            horizontal = 1.0f;
        else if (horizontal < 0.0f)
            horizontal = 0.0f;
        vertical = math_fabs(delta[1]) / center[1] * -5.0f + 5.5f;
        if (vertical > 1.0f)
            vertical = 1.0f;
        else if (vertical < 0.0f)
            vertical = 0.0f;
        fade *= horizontal * vertical * g_lens_flare_state_l00.intensity;
        color = (int)(((unsigned int)FloatToInt(fade * g_lens_flare_state_l00.alpha[i]) << 24)
                      | (g_lens_flare_state_l00.color[i] & 0xFFFFFF));
        size = FloatToInt(*baseSize * g_lens_flare_state_l00.scale[i]);
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
        left = FloatToInt(location[0] - (float)(size >> 1));
        top = FloatToInt(location[1] - (float)(size >> 1));
        DrawTexturedQuad(left, top, size, size, 0, 0, 64, 64, color, texture);
    }
    g_lens_flare_state_l00.intensity = 0.0f;
}
