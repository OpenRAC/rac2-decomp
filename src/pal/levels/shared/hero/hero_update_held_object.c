#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern u8 g_attachment_records[];
extern void vec_clear_128(void *);
typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    u8 pad000[0x80];
    TI128 q080;
    TI128 q090;
    u8 pad0a0[0x1860 - 0xa0];
    u8 *p1860;
    u8 pad1864[0x2290 - 0x1864];
    u8 *p2290;
    s32 f2294;
} HeroView;
extern void moby_transform_joint_point(void *, s32, void *);
extern void func_002A0F48(u8 *);
extern void copy_matrix3x4(u8 *, void *);
extern void anim_start_blended_pal(u8 *, s32, s32, s32);
extern void euler_to_matrix(void *, void *);
extern void multiply_matrix(void *, void *, void *);
typedef struct {
    float matrix[4][4];
    float euler[4];
    float rotation[4][4];
} Scratch;

/* Keeps the hero's held object: creates it at the hero's position the first time,
   then poses it on the hand joint and picks its animation from the hero's state. */
void hero_update_held_object_pal(void) {
    Scratch s;
    Moby *obj;
    u8 *p;

    if (((HeroView *)&g_hero)->p1860 == 0) {
        obj = CreateMoby(0x47A);
        *(u8 * *)((char *)&g_hero + 0x1860) = obj;
        if (obj == 0) {
            return;
        }
        p = obj->position;
        qcopy(p, (TI128 *)g_hero.motion.pos);
        qcopy(obj->rot, (TI128 *)g_hero.motion.rot);
        obj->draw_dist = 0x40;
        *(u8 *)(*(u8 * *)((char *)&g_hero + 0x1860) + 0x31) = 1;
        *(u8 *)(*(u8 * *)((char *)&g_hero + 0x1860) + 0x30) = 0;
        *(u16 *)(*(u8 * *)((char *)&g_hero + 0x1860) + 0x34) = 0;
        func_002A0F48(*(u8 * *)((char *)&g_hero + 0x1860));
        if (*(u8 * *)((char *)&g_hero + 0x1860) == 0) {
            return;
        }
    }
    {
        u8 *held;

        moby_transform_joint_point(g_hero.moby, 5, s.matrix);
        held = *(u8 * *)((char *)&g_hero + 0x1860);
        qcopy(held + 0x10, s.matrix[3]);
        func_002A0F48(held);
        vec_clear_128(s.euler);
        s.euler[2] = -((float *)(TI128 *)g_hero.motion.rot)[2];
        euler_to_matrix(s.rotation, s.euler);
        multiply_matrix(s.matrix, s.matrix, s.rotation);
        copy_matrix3x4(*(u8 * *)((char *)&g_hero + 0x1860) + 0xC0, s.matrix);
        *(u64 *)(*(u8 * *)((char *)&g_hero + 0x1860) + 0x38) = g_hero.moby->light;
        if (g_hero.state.current == HERO_STATE_CLANK_GLIDE) {
            if (*(u8 *)(*(u8 * *)((char *)&g_hero + 0x1860) + 0x43) != 1) {
                anim_start_blended_pal(*(u8 * *)((char *)&g_hero + 0x1860), 1, 0, 0x8);
            }
        } else {
            p = *(u8 * *)((char *)&g_hero + 0x1860);
            if (*(u8 *)(p + 0x43) != 0) {
                anim_start_blended_pal(*(u8 * *)((char *)&g_hero + 0x1860), 0, 0, 0xE);
            }
        }
    }
}

extern void hero_play_footstep_sound_dust_pal(u64, s64, s64, s32);
extern void hero_queue_delayed_event(short, short, short);

/* passes the measured byte and constants to two callees */
void hero_play_footstep_effect_pal(void) {
 hero_play_footstep_sound_dust_pal(g_hero.ground_sound_class,0,1,0x32);
 hero_queue_delayed_event(0x16,6,0);
}
