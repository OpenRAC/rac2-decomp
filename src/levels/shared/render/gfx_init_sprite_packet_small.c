#include "include_asm.h"
#include "names.h"

typedef int TI128 __attribute__((mode(TI)));

extern int func_2DB350(TI128 *dst, float f);

extern void func_L00_0041AEF8_1(void *dst);

extern long long GetEffectTextureDescriptor(int id);

extern float mat_fast_helper_a(float x, float y);

extern float vec_length_xy(void *vec);

extern float vec_distance_xy(void *a, void *b);

extern void FastVecSub(void *dst, void *a, void *b);

extern void vec_scale_to_length(void *dst, void *src, float scale);

extern void euler_to_matrix(void *dst, void *src);

extern void FastVecScale(void *dst, void *src, float scale);

extern void draw_world_quad(void *dst, void *src, int flag);

extern float math_random_angle(void);

/* The parts of a moby that func_L00_004208C8 reads. */
typedef struct {
    char pad0[0x18];
    float height;                 /* 0x18 */
    char pad1C[0xAA - 0x1C];
    short type;                   /* 0xAA */
} GroundMoby;

/* The hero fields func_L00_004208C8 reads; ground is the moby the hero stands on. */
typedef struct {
    char pad0[0x33C];
    GroundMoby *ground;           /* 0x33C */
    char pad340[8];
    short flag348;                /* 0x348 */
    char pad34A[0x2294 - 0x34A];
    int state;                    /* 0x2294 */
} HeroMove;

/* The level object at D_L00_001B8E20, as func_L00_004208C8 reads it. */
typedef struct {
    char pad0[0x30];
    TI128 axis;                   /* 0x30 */
    char pad40[0x40];
    TI128 v80;                    /* 0x80 */
    char pad90[0x14];
    float fA4;                    /* 0xA4 */
} CamMove;

/* The view part of an object's state (state + 0x60). */
typedef struct {
    TI128 v00;                    /* 0x00 */
    TI128 v10;                    /* 0x10 */
    char pad20[0x10];
    TI128 v30;                    /* 0x30 */
    char pad40[0x20];
    TI128 v60;                    /* 0x60 */
    char pad70[0x20];
    TI128 v90;                    /* 0x90 */
    char padA0[0x58];
    GroundMoby *ground;           /* 0xF8 */
    float groundHeight;           /* 0xFC */
} MoveView;

/* The object's state (object + 0x70). */
typedef struct {
    TI128 v00;                    /* 0x00 */
    short h10;                    /* 0x10 */
    char pad12[0x60 - 0x12];
    MoveView view;                /* 0x60 */
    char pad160[0x1E0 - 0x160];
    float f1E0;                   /* 0x1E0 */
} MoveState;

/* The object whose position and state func_L00_004208C8 moves. */
typedef struct {
    char pad0[0x30];
    TI128 position;               /* 0x30 */
    char pad40[0x30];
    MoveState *state;             /* 0x70 */
} MoveObject;

extern HeroMove g_hero_state;

extern int g_hero_locked_flag[] __attribute__((sda));

extern CamMove g_camera_move_state;

extern int g_coll_grid_limit;

extern void FastVecAdd(void *dst, void *a, void *b);

extern float FastVecDot(void *a, void *b);

#ifndef RAC2_T_CAMERAPOSITION
#define RAC2_T_CAMERAPOSITION
/* The level's camera at D_L00_001B8C80 (its address differs per level); only its
   position at +0x140 is read here. */
typedef struct {
    char pad[0x140];
    float f140;
    float f144;
    float f148;
} CameraPosition;
#endif

extern CameraPosition g_scalar_transition_state;

#ifndef RAC2_T_BLOCK_F043C77A5
#define RAC2_T_BLOCK_F043C77A5
typedef struct { int q[4]; } BLOCK;
#endif

#ifndef RAC2_T_LOC_F043C77A5
#define RAC2_T_LOC_F043C77A5
typedef struct {
    BLOCK b0;
    BLOCK b1;
    BLOCK b2;
    BLOCK b3;
    int   k0, k1, k2, k3;
    int   z80, z84, z88;
    float f92, f96;
    int   z100;
    float f104, f108;
    long long v112;
    long long v120;
    long long v128;
    long long v136;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float v192, v196, v200, v204;
    float v208, f212, f216, v220;
} LOC;
#endif

extern int moby_is_in_special_class_range(char *object);

extern float *moby_get_private_value_0(char *object);

extern float func_002702C8_1(int *dst, float a, float b, float c, float d, float e);



/* shared native body of family 5a97ab89858c */
/* Fills a sprite packet with default corner positions, colors and draw settings. */
void gfx_init_sprite_packet_small(char *packet)
{
    *(long long *)(packet + 112) = 0;
    *(float *)(packet + 8) = -1.0f;
    *(float *)(packet + 24) = 1.0f;
    *(float *)(packet + 40) = -1.0f;
    *(float *)(packet + 56) = 1.0f;
    *(float *)(packet + 4) = -1.0f;
    *(float *)(packet + 36) = 1.0f;
    *(float *)(packet + 52) = 1.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 20) = -1.0f;
    *(float *)(packet + 60) = 1.0f;
}

/* shared native body of family 9a8a2404 */
/* Fills a sprite packet like the one before, but with a wider (double size) shape. */
void gfx_init_sprite_packet_large(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 8) = 0;
    *(float *)(packet + 24) = 2.0f;
    *(int *)(packet + 40) = 0;
    *(float *)(packet + 4) = -1.0f;
    *(float *)(packet + 36) = 1.0f;
    *(float *)(packet + 52) = 1.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 56) = 2.0f;
    *(float *)(packet + 20) = -1.0f;
    *(float *)(packet + 60) = 1.0f;
}


/* The Lava Gun's muzzle glow (class 1481, drawn twice by func_L00_0041AE28).
   Draws a camera-facing sprite (texture 44) at A: fills a local record with the level's
   fixed fields, turns it to face the camera position at D_L00_001B8C80 + 0x140, moves it
   a quarter of the way from A toward the camera, and hands the quad to func_00280B90
   to draw. */
void lava_gun_draw_glow_sprite(void *unused, float *position, int color, float scale)
{
    LOC packet;
    float to_camera[3];
    float flat_distance;

    func_L00_0041AEF8_1(&packet);
    packet.z80 = 0;
    packet.f92 = 1.0f;
    packet.f96 = 1.0f;
    packet.f104 = 1.0f;
    packet.f108 = 1.0f;
    packet.z84 = 0;
    packet.z88 = 0;
    packet.z100 = 0;
    packet.v120 = GetEffectTextureDescriptor(44);
    packet.v128 = 0x0000FF9000000260LL;
    packet.v136 = 0x0000008000000048LL;
    packet.k3 = color;
    packet.k2 = color;
    packet.k1 = color;
    packet.k0 = color;
    packet.v112 = 0;
    packet.v220 = 0.0f;
    packet.f216 = mat_fast_helper_a(g_scalar_transition_state.f140 - position[0], g_scalar_transition_state.f144 - position[1]);
    flat_distance = vec_distance_xy(position, &g_scalar_transition_state.f140);
    packet.f212 = -mat_fast_helper_a(flat_distance, g_scalar_transition_state.f148 - position[2]);
    packet.v208 = math_random_angle();
    euler_to_matrix(&packet.m00, &packet.v208);
    FastVecSub(to_camera, &g_scalar_transition_state.f140, position);
    vec_scale_to_length(to_camera, to_camera, 0.25f);
    packet.v192 = position[0] + to_camera[0];
    packet.v196 = position[1] + to_camera[1];
    packet.v200 = position[2] + to_camera[2];
    packet.v204 = 1.0f;
    FastVecScale(&packet.b0, &packet.b0, scale);
    FastVecScale(&packet.b1, &packet.b1, scale);
    FastVecScale(&packet.b2, &packet.b2, scale);
    FastVecScale(&packet.b3, &packet.b3, scale);
    draw_world_quad(&packet, &packet.m00, 0);
}

/* func_L00_0041B1B8 is in L00_0041ABB8-trail-g8.c. */

/* func_L00_0041B840 is in L00_0041ABB8-ring-g8.c. */

/* func_L00_0041BCC8 is in L00_0041ABB8-beam-g8.c. */

/* Draws a sprite with effect texture 11 at `position`, rotated to point along `direction`, in
   the given color and with its corners scaled by `scale`. */
void gfx_draw_directional_glow_sprite(void *unused, float *position, float *direction, int color, float scale)
{
    LOC packet;
    float x;

    func_L00_0041AEF8_1(&packet);
    packet.z80 = 0;
    packet.f92 = 1.0f;
    packet.f96 = 1.0f;
    packet.f104 = 1.0f;
    packet.f108 = 1.0f;
    packet.z84 = 0;
    packet.z88 = 0;
    packet.z100 = 0;
    packet.v120 = GetEffectTextureDescriptor(11);
    packet.v128 = 0xFF9000000260LL;
    packet.v136 = 0x0000008000000048LL;
    packet.k3 = color;
    packet.k2 = color;
    packet.k1 = color;
    packet.k0 = color;
    packet.v112 = 0;
    packet.v220 = 0.0f;
    packet.f216 = mat_fast_helper_a(direction[0], direction[1]);
    x = mat_fast_helper_a(vec_length_xy(direction), direction[2]);
    packet.f212 = -x;
    packet.v208 = 0.0f;
    euler_to_matrix(&packet.m00, &packet.v208);
    packet.v192 = position[0];
    packet.v196 = position[1];
    packet.v200 = position[2];
    packet.v204 = 1.0f;
    FastVecScale(&packet.b0, &packet.b0, scale);
    FastVecScale(&packet.b1, &packet.b1, scale);
    FastVecScale(&packet.b2, &packet.b2, scale);
    FastVecScale(&packet.b3, &packet.b3, scale);
    draw_world_quad(&packet, &packet.m00, 0);
}




extern unsigned char *level_get_slot_body(int id, int index);

extern void table_clear_entry_flag(int index);

extern void moby_mark_spawned(void *object);

extern int *level_get_slot_header(int id, int index);

extern float math_random_float_range(float a, float b);

extern int FloatToInt(float value);

extern void DrawTwoLayerPolylineRibbon(int a0, int a1, int a2, int a3, int a4, int a5,
                              float f12, float f13, float f14);

extern void rocket_draw_ribbon_strip(void *self, int flags, int mode);

extern unsigned char g_item_slot_to_record[];

extern unsigned char g_weapon_l00_table[];

#ifndef RAC2_T_ENTRY_262570
#define RAC2_T_ENTRY_262570
/* one 224-byte record of the level's table: the flag byte sits at +4 */
typedef struct {
    unsigned char pad000[4];
    unsigned char flag;
} Entry;
#endif

/* Draws the guided rocket's trail ribbon in colors that depend on whether the weapon is upgraded
   (probably what the flag at +4 of its record means); when it is, also draws a flickering
   two-layer ribbon. Removes the rocket if its trail data is gone. */
void rocket_draw_trail(void *moby)
{
    unsigned char *self = moby;
    unsigned char *vars;
    int trail_data;
    int color;
    int alpha;
    int points;
    float flicker;
    unsigned int inner_color;
    unsigned int outer_color;

    vars = *(unsigned char **)(self + 0x68);
    trail_data = level_get_slot_body(*(int *)(vars + 0x50), *(int *)(vars + 0x3C));
    if (trail_data == 0) {
        table_clear_entry_flag(*(int *)(vars + 0x6C));
        moby_mark_spawned(self);
    } else {
        if (((Entry *)(g_weapon_l00_table + g_item_slot_to_record[0x16] * 224))->flag != 0) {
            color = 0x802080;
            if (*(int *)(vars + 0x68) != 0)
                color = 0x802020;
            alpha = 0x7F;
        } else {
            color = 0x202080;
            alpha = 0x50;
        }
        rocket_draw_ribbon_strip(self, color, alpha);
        if (((Entry *)(g_weapon_l00_table + g_item_slot_to_record[0x16] * 224))->flag == 0)
            return;
        points = trail_data + level_get_slot_header(*(int *)(vars + 0x50), *(int *)(vars + 0x3C))[2];
        flicker = math_random_float_range(0.5f, 1.0f);
        inner_color = (unsigned int)FloatToInt(flicker * 127.0f) << 24;
        outer_color = (unsigned int)FloatToInt(flicker * 48.0f) << 24;
        DrawTwoLayerPolylineRibbon(*(int *)((char *)points + *(int *)(vars + 0x30) * 4),
                          0x17, 0xE, 0x7,
                          0xFF5050 | inner_color, 0xFF1010 | outer_color,
                          0.0f, 3.0f, 0.0f);
    }
}


/* func_L00_0041EB38 is in L00_0041ABB8-shot-g8.c. */

/* func_L00_0041EE58 is in L00_0041ABB8-homing.c. */



/* func_L00_0041FC20 is defined in L00_0041FC20.c. */

extern float g_camera_l00_position[];

extern float math_random_float_range(float a, float b);

extern float math_random_signed_float_range(float a, float b);

extern int FloatToInt(float a);

extern float FastAddRotations(float a, float b);

extern void vec_build_spherical_offset(float *p, float a, float b, float c);

extern void *part_spawn_burst(float *out, float *in, int a2, int a3, unsigned int a4, int a5,
                           float f1, float f2, float f3, float f4, float f5);

/* Points the level's fixed vector at the given position, then spawns twenty
   particles around it, each one a random offset along the fixed vector.
   `size` is written but never read: that second reference to 210000.0f is what
   makes the compiler hold the constant in a saved float register ($f29) instead
   of rematerialising it at the call, which is what the retail does. */
void rocket_spawn_smoke_burst(float *position)
{
    float to_camera[4];
    float velocity[4];
    float spawn_point[4];
    float elevation;
    float speed_scale;
    float camera_yaw;
    float size;
    float r;
    int particles_left;
    int id;

    FastVecSub(to_camera, g_camera_l00_position, position);
    camera_yaw = mat_fast_helper_a(to_camera[0], to_camera[1]);
    particles_left = 19;
    do {
        particles_left--;
        speed_scale = math_random_float_range(0.5f, 1.0f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.05f, 0.2f) * 210000.0f;
        elevation = math_random_float_range(0.0f, 1.3962636f);
        r = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, 1.3962636f));
        vec_build_spherical_offset(velocity, speed_scale * (1.0f / 60.0f), r, elevation);
        r = math_random_signed_float_range(0.0f, 0.1f);
        spawn_point[0] = position[0] + r;
        r = math_random_signed_float_range(0.0f, 0.1f);
        spawn_point[1] = position[1] + r;
        r = math_random_signed_float_range(0.0f, 0.1f);
        spawn_point[2] = position[2] + r;
        part_spawn_burst(spawn_point, velocity, 30, 127, 0x7F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    } while (particles_left >= 0);
}

/* Returns 1 if the moby has private data whose first float (its health) is zero or less. Returns
   0 for mobys in the special class range and for those without private data. */
int moby_is_target_dead(char *moby)
{
    float *health;

    if (moby_is_in_special_class_range(moby) != 0)
        return 0;
    health = moby_get_private_value_0(moby);
    if (health == 0)
        return 0;
    if (0.0f < *health)
        return 0;
    return 1;
}


/* Tells whether a point touches the level collision grid. */
int coll_is_point_in_grid(TI128 *point)
{
    TI128 point_copy;

    point_copy = *point;
    return func_2DB350(&point_copy, 0.0f) != 0;
}

/* Moves the object, its state's vectors and the view by the input step. While the hero
   stands on the same moby (hero +0x33C), a rise of that moby's height (+0x18) since the
   last frame raises the step's height. Then the step's component along the axis at
   D_L00_001B8E20 + 0x30 goes to the view's vector at +0x10, and in hero states 11 and 12
   the off-axis part is cancelled again with the vector at +0x80 scaled by +0xA4. */
void TranslateObjectAndView(MoveObject *camera, TI128 *movement)
{
    TI128 delta, projected, correction, remainder;
    TI128 *step = &delta;
    CamMove *camera_state = &g_camera_move_state;
    MoveState *vars = camera->state;
    MoveView *view = &vars->view;
    GroundMoby *ground;
    float height, along;

    delta = *movement;
    ground = g_hero_state.ground;
    if (ground != 0) {
        if (g_hero_locked_flag[0] == 0) {
            if (g_hero_state.flag348 == 0) {
                if (ground == view->ground) {
                    height = ground->height - view->groundHeight;
                    if (height > 0.0f && ((float *)step)[2] < height)
                        ((float *)step)[2] = height;
                    view->groundHeight = g_hero_state.ground->height;
                } else {
                    view->ground = ground;
                    view->groundHeight = g_hero_state.ground->height;
                }
            } else
                view->ground = 0;
        } else
            view->ground = 0;
    } else
        view->ground = 0;

    FastVecAdd(&camera->position, step, &camera->position);
    FastVecAdd(&view->v60, step, &view->v60);
    FastVecAdd(&view->v00, step, &view->v00);
    FastVecAdd(&view->v90, step, &view->v90);
    FastVecAdd(&view->v30, step, &view->v30);
    FastVecAdd(&vars->v00, step, &vars->v00);
    along = FastVecDot(step, &camera_state->axis);
    FastVecScale(&projected, &camera_state->axis, along);
    FastVecAdd(&view->v10, &view->v10, &projected);
    if (g_hero_state.flag348 == 0 &&
        !(g_hero_state.ground != 0 && g_hero_state.ground->type == 0x22D &&
          g_coll_grid_limit < 31))
        camera->state->f1E0 = ((float *)step)[3];
    if ((unsigned int)(g_hero_state.state - 11) < 2) {
        MoveState *next = camera->state;

        next->h10 = 0;
        FastVecScale(&correction, &camera_state->v80, camera_state->fA4);
        along = FastVecDot(&camera_state->axis, step);
        FastVecScale(&remainder, &camera_state->axis, along);
        FastVecSub(&remainder, step, &remainder);
        FastVecSub(&correction, &correction, &remainder);
        FastVecAdd(&camera->position, &correction, &camera->position);
        FastVecAdd(&view->v60, &correction, &view->v60);
        FastVecAdd(&view->v00, &correction, &view->v00);
        FastVecAdd(&view->v90, &correction, &view->v90);
        FastVecAdd(&next->v00, &correction, &next->v00);
    }
}

/* func_L00_00420C38 is built from L00_0041ABB8-anim-g8.c. */

/* Eases each of the three components of `value` toward `goal` with a spring-damper step, keeping
   the three velocities in the camera's private data at +0x100. `limit` caps the step when it is
   not zero. */
void cam_ease_vector_toward(char *camera, float *value, float *goal,
                                        float spring, float damping, float limit)
{
    int *vars = *(int **)(camera + 112);

    value[0] = func_002702C8_1(vars + 64, value[0], goal[0], spring, damping, limit);
    value[1] = func_002702C8_1(vars + 65, value[1], goal[1], spring, damping, limit);
    value[2] = func_002702C8_1(vars + 66, value[2], goal[2], spring, damping, limit);
}



/* func_L00_00422268 is in L00_0041ABB8-g8.c. */
