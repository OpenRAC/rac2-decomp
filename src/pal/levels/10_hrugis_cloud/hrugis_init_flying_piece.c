#include "common.h"
#include "pvars/hanging_object.h"
#include "structs/voice.h"
#include "structs/vector.h"


extern u8 *moby_get_motion_data(u8 *);
extern f32 FastCos(f32);
extern void FastVecAdd(void *, void *, void *);


extern u32 *func_0037BA88(u8 *arg0);
extern void func_0037CCB0(u8 *arg0, s32 a1);
extern void hrugis_init_flying_piece_pal(u8 *arg0);

extern u8 g_mission_state[];


/* func_L10_003170D0 is in L10_003170D0-scene-g8.c. */

/* func_L10_00317528 is in L10_003170D0-scene.c. */

#define NOT_SDA __attribute__((section(".data")))

extern void *r1_D_0012F86C_0037CC20 NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* func_L10_003F61C8 is in L10_003170D0-beam.c. */

/* func_L10_00415A50 is in L10_003170D0-f7-g8.c. */

/* func_L10_004166E8 is in L10_004166E8-g8-dbg.c. */

/* func_L10_004170F8 is in L10_003170D0-path-g8.c. */

/* func_L10_004174C8 is in L10_003170D0-g8.c: it only comes out right with -G8. */

/* func_L10_00417A38 uses the profile in L10_003170D0-qcopy.c. */

/* Sets the cloud puff up: the builder's record gets state 2, the effect is
   started, the object's own state and flags are written and its timer is set. */
/* func_L10_00418768 is in L10_00418768.c. */


extern f32 math_random_float_range(f32, f32);
extern f32 math_random_angle(void);
extern void vec_build_spherical_offset(void *, f32, f32, f32);
extern void FastVecAdd(void *, void *, void *);
extern u8 *g_spot_record_table __attribute__((sda));

/* Sets up a small flying piece: puts it at a random spot around the chosen marker. */
void hrugis_init_flying_piece_pal(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *spot;
    f32 distance, angle_a, angle_b;

    moby[0x20] = 1;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(s32 *)((u8 *)func_0037BA88(moby) + 0x148) = 10;
    func_0037CCB0(moby, 1);
    spot = g_spot_record_table + *(s32 *)g_mission_state * 128;
    *(s32 *)(vars + 0x26C) = -1;
    *(f32 *)(vars + 0x180) = 10.0f;
    *(s32 *)(vars + 0x268) = 0;
    *(f32 *)(moby + 0x2C) = 0.04f;
    distance = math_random_float_range(0.0f, *(f32 *)spot);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby + 0x10, distance, angle_a, angle_b);
    FastVecAdd(moby + 0x10, spot + 0x30, moby + 0x10);
}


extern void pulsing_light_init_pal(u8 *arg0);
extern void pulsing_light_draw_group_glows(u8 *arg0);
extern void moby_noop_callback(void);
extern u8 *moby_get_motion_data(u8 *arg0);
extern f32 math_random_angle(void);
extern f32 FastCos(f32 f12);
extern s32 FastTweenColor(s32 a0, s32 a1, f32 f12);

/* State 0 waits for func_L00_00367720, then sets the object up (with an optional
   callback pair); state 1 sets flag 0x1000 only in level 10 while
   func_L00_0042C818 is 2, advances the phase at +0x268 by pi/30 and pulses the
   colour at +0x78 with it.  D_001A79F0 is the current level number. */
extern void pulsing_light_init_pal(u8 *arg0);
extern s32 FastTweenColor(s32 a0, s32 a1, f32 f12);
extern void moby_noop_callback(void);
extern void pulsing_light_draw_group_glows(u8 *arg0);

/* func_L10_00421288 is in L10_003170D0-state-g8.c. */

/* func_L10_00421790 is in L10_00421790-g8.c. */

/* func_L10_004227A0 is defined in L10_004227A0-g8.c. */

/* func_L10_00423500 is in L10_003170D0-g8.c. */

/* func_L10_00423788 is in L10_003170D0-collision.c. */

/* func_L10_004239A0 lives in L10_004239A0-g8.c. */

/* func_L10_00423DC8 is in L10_00423DC8-g8.c. */
