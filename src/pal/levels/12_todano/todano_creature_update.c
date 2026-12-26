#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern float g_creature_float_param __attribute__((sda));
extern int g_tourist_wait_counter __attribute__((sda));
extern u8 *g_path_waypoint_table[] __attribute__((sda));
extern u8 g_hero_prev_position[];
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void FastVecSub(void *, void *, void *), matrix_mul_vec3(void *, void *, void *);
extern int path_build_route_nodes(void *, int, void *, int);
extern void anim_start_blended_pal(void *, int, int, int), moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
extern void gfx_add_draw_callback_third(void (*)(u8 *), void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gfx_add_two_glow_sprites(u8 *);
typedef struct TodanoInitState {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[0x47];
    u8 f70;
    u8 f71;
    u8 f72;
    u8 pad73[0x3];
    u8 f76;
    u8 f77;
    u8 pad78[0x4];
    float f7C;
    float f80;
    float f84;
    float f88;
    float f8C;
    float f90;
    float f94;
    u8 pad98[0x4];
    float f9C;
    u8 padA0[0x8];
    int fA8;
    u8 padAC[0x20];
    u8 fCC;
    u8 fCD;
    u8 fCE;
    u8 fCF;
    u8 padD0[0x2];
    u8 fD2;
    u8 fD3;
    u8 padD4[0x43C];
    int f510;
    u8 pad514[0x4];
    int f518;
    u8 pad51C[0x34];
    float f550;
    float f554;
    float f558;
    float f55C;
    float f560;
    u8 pad564[0x18];
    float f57C;
    float f580;
    float f584;
    int f588;
    int f58C;
    u8 pad590[8];
    u8 *f598, *f59C;
    u8 pad5A0[0x1F0];
    int f790;
} TodanoInitState;

/* Updates a Todano creature: on the first frame sets up its movement tuning, path route and timers, then keeps it near the hero and draws its glow sprites. */
void todano_creature_update_pal(Moby *moby) {
    TodanoInitState *vars = moby->pvars;
    if (!moby->state) {
        int kind;
        moby->parts_left = 1 << math_random_int_below(6);
        kind = 3;
        vars->fCC = kind;
        vars->fCE = kind;
        vars->fA8 = kind;
        vars->f70 = 9;
        vars->f71 = 8;
        vars->f72 = 8;
        vars->f76 = 9;
        vars->f77 = 10;
        vars->f7C = 0.120000005f;
        vars->f80 = 0.080000006f;
        vars->f84 = 0.006f;
        vars->f88 = 0.012f;
        vars->f8C = 0.006f;
        vars->f90 = 0.5f;
        vars->f94 = 0.5f;
        vars->f9C = 0.4f;
        vars->fCD = 6;
        vars->fCF = 6;
        vars->fD2 = 13;
        vars->fD3 = 26;
        vars->f28 = kind;
        moby->update_dist = 200;
        moby->draw_dist = 200;
        vars->f584 = 0.25f;
        vars->f554 = g_creature_float_param;
        vars->f550 = 0.3f;
        vars->f558 = 1;
        vars->f55C = 1;
        vars->f580 = 0.261799425f;
        vars->f57C = 0.008f;
        vars->f58C = -1;
        vars->f560 = 3.14159012f;
        vars->f588 |= 1;
        moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.005026549f, 0.25132746f);
        qcopy((u8 *)vars + 0x760, (u8 *)moby + 0x10);
        FastVecSub((u8 *)vars + 0x770, (u8 *)moby + 0x10, g_path_waypoint_table[0] + (vars->f518 << 7) + 0x30);
        matrix_mul_vec3((u8 *)vars + 0x770, (u8 *)vars + 0x770, g_path_waypoint_table[0] + (vars->f518 << 7) + 0x40);
        vars->f598 = (u8 *)vars + 0x6C0;
        vars->f59C = (u8 *)vars + 0x640;
        vars->f790 = path_build_route_nodes(moby, vars->f510, (u8 *)vars + 0x110, 32);
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, 1, 0);
        if (moby->next_seq)anim_start_blended_pal(moby, 0, 0, 0);
        g_tourist_wait_counter = 0;
    }
    if (moby->in_view && fast_vec_dist((u8 *)moby + 0x10, g_hero_prev_position) < 24) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    moby_apply_damage_to_object_pal(moby, (u8 *)vars + 0x60, 0);
    if (moby->state != 8 && moby->state != 1)gfx_add_draw_callback_third(gfx_add_two_glow_sprites, moby);
}
