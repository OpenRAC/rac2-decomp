#include "include_asm.h"
#include "common.h"

typedef struct {
    char pad00[0x5C];
    int flags;
    int proximity;
    int contact;
    int mobIndex;
    unsigned char *linked;
    int openTime;
    int activeTime;
    int closeTime;
    int timer;
    int requested;
    int color;
    int emitTimer;
} FieldState;

typedef struct {
    char pad00[0x10];
    float position[4];
    unsigned char state;
    char pad21[3];
    char *model;
    char pad28[9];
    unsigned char active;
    char pad32[2];
    unsigned short flags;
    char pad36[0x32];
    FieldState *data;
    char pad6C[0xC];
    int color;
    char pad7C[0x1C];
    int animation;
} FieldMob;

typedef struct {
    float pos[4][4];
    u32 color[4];
    float uv[4][2];
    char tail[24];
    u64 regs;
} DrawPacket;

extern void get_moby_color(void *, int *, int *, int *);
extern void set_moby_color(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern int fast_dec_word_timer(int *);
extern int FastTweenColor(int, int, float);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern int hero_is_current_selected_id(void *);
extern void moby_copy_pos_rot(void *, void *, void *);
extern void moby_pass_pos_rot_to_helper(void *, void *, void *);
extern void moby_rebuild_matrix_scaled(void *);
extern float moby_get_state_progress(void *);
extern void DrawFadingField(char *self);
extern void gfx_calc_wobble_quad_corner(void *, void *, int, void *, void *, void *, int, int);
extern void part_l14_spawn_flash(void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void VU1_addGSregister(int, u64);

/* The level's entity array, read as a bare symbol (lui/lw) as in the level's other units. */
extern unsigned char *D_L14_001B259C_base[3] __asm__("D_L14_001B259C") __attribute__((sda));
extern float g_hero_height_limit NOT_SDA;
extern FieldMob *g_field_mob_contact NOT_SDA;
extern char g_hero_state_block[];
extern char g_tether_l14_origin_vec[];
/* sda keeps the 64-byte corner table one `la` macro at -G8. */
extern float g_particle_corner_offsets[4][4] __attribute__((sda));
extern float g_flash_spread __attribute__((sda));
extern float g_spark_offset_scale __attribute__((sda));
extern int g_emitter_color_blue __attribute__((sda));
extern int g_emitter_color_green __attribute__((sda));
extern int g_emitter_color_red __attribute__((sda));
extern int g_emitter_emit_timer __attribute__((sda));

/* A field that cycles off (1) -> rising (2) -> on (3) -> falling (4) -> off. Rising and
   falling run the same emitter, colour fade and draw (written out in both cases; the compiler
   cross-jumps the copies into one tail, as in retail); the on state can pass a request on to
   the linked entity when that is another field (class 0xAFE). */
/* Draws the field: a quad of four corners scaled by the fade, then an 8 x 8 grid of cells. */
void DrawFadingField(char *self) {
    DrawPacket packet __attribute__((aligned(16)));
    float forward[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float corners[4][4] __attribute__((aligned(16)));
    float column_edge[4] __attribute__((aligned(16)));
    float row_edge[4] __attribute__((aligned(16)));
    float depth_offset[4] __attribute__((aligned(16)));
    int i, row, column;

    qcopy(center, self + 0x10);
    FastVecSub(forward, g_tether_l14_origin_vec, center);
    vec_scale_to_length(forward, forward, 1.0f);
    FastVecCross(side, forward, g_hero_state_block);
    vec_scale_to_length(side, side, 1.0f);
    FastVecCross(up, side, forward);
    FastVecScale(depth_offset, forward, g_spark_offset_scale);
    FastVecAdd(center, center, depth_offset);
    for (i = 0; i < 4; i++) {
        FastVecScale(packet.pos[i], g_particle_corner_offsets[i], g_flash_spread * moby_get_state_progress(self));
        /* The four vectors starting at this one are adjacent on the stack and are read as one
           matrix. */
        transform_vector(packet.pos[i], packet.pos[i], forward);
        qcopy(corners[i], packet.pos[i]);
    }
    gfx_init_quad_packet_state(&packet, 0x3C, 1, 0x80);
    packet.regs = 0x800000004AULL;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x80808080;
    packet.uv[0][0] = 0;
    packet.uv[0][1] = 0;
    packet.uv[1][0] = 0;
    packet.uv[1][1] = 1;
    packet.uv[2][0] = 1;
    packet.uv[2][1] = 0;
    packet.uv[3][0] = 1;
    packet.uv[3][1] = 1;
    VU1_addGSregister(0x47, 0x31001);
    draw_world_quad(&packet, 0, 0);
    gfx_init_quad_packet_state(&packet, -1, 2, 0x80);
    packet.regs = 0x8000000054ULL;
    VU1_addGSregister(0x47, 0x53001);
    FastVecSub(column_edge, corners[2], corners[0]);
    FastVecSub(row_edge, corners[1], corners[0]);
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 8; column++) {
            gfx_calc_wobble_quad_corner(self, &packet, 0, corners, column_edge, row_edge, row, column);
            gfx_calc_wobble_quad_corner(self, &packet, 1, corners, column_edge, row_edge, row, column + 1);
            gfx_calc_wobble_quad_corner(self, &packet, 2, corners, column_edge, row_edge, row + 1, column);
            gfx_calc_wobble_quad_corner(self, &packet, 3, corners, column_edge, row_edge, row + 1, column + 1);
            draw_world_quad(&packet, 0, 0);
        }
    }
    VU1_addGSregister(0x47, 0x5360B);
}
