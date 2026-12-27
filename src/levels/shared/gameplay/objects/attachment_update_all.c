#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/hero.h"
extern u8 g_hero_joint_eases_l24[];
extern void hero_ease_update(u8 *);
/* Measured partial layouts; original type and game roles are unknown. */

extern void hero_queue_delayed_event(short, short, short);

/* calls the measured element helper over a 0x1b80-byte array in 0xb0-byte steps */
void attachment_update_all(void) {
 u8 *p=g_hero_joint_eases_l24;
 u8 *end=p+0x1b80;
 do {hero_ease_update(p);p+=0xb0;}while((s32)p<(s32)end);
}
/* walks the 0x1b80-byte array in 0xb0-byte steps: a per-element callback, three
   sub-object walks and a 1.0f stamp (near miss: nonmatching/levels/func_L00_002A53B8.c) */
/* hero_update_effect_delay_timer is built in its G8 unit. */

typedef struct {
    float matrix[4][4];
    float euler[4];
    float rotation[4][4];
} Scratch;
/* Keeps the hero's held object: creates it at the hero's position the first time,
   then poses it on the hand joint and picks its animation from the hero's state. */
void hero_update_held_object(void) {
    Scratch s;
    Moby *obj;
    u8 *p;
    if (g_hero.clank_pack_moby == 0) {
        obj = CreateMoby(0x47A /* moby class 1146 */);
        g_hero.clank_pack_moby = obj;
        if (obj == 0) {
            return;
        }
        p = obj->position;
        qcopy(p, g_hero.motion.pos);
        qcopy(obj->rot, g_hero.motion.rot);
        obj->draw_dist = 0x40;
        g_hero.clank_pack_moby->in_view = 1;
        g_hero.clank_pack_moby->update_dist = 0;
        g_hero.clank_pack_moby->flags = 0;
        refresh_moby_spatial_bounds(g_hero.clank_pack_moby);
        if (g_hero.clank_pack_moby == 0) {
            return;
        }
    }
    {
        Moby *held;
        moby_transform_joint_point(g_hero.moby, 5, s.matrix);
        held = g_hero.clank_pack_moby;
        qcopy((unsigned char *)held->position, s.matrix[3]);
        refresh_moby_spatial_bounds(held);
        vec_clear_128(s.euler);
        s.euler[2] = -((float *)(VecQuad *)g_hero.motion.rot)[2];
        euler_to_matrix(s.rotation, s.euler);
        multiply_matrix(s.matrix, s.matrix, s.rotation);
        copy_matrix3x4(g_hero.clank_pack_moby->rot_rows, s.matrix);
        g_hero.clank_pack_moby->light = g_hero.moby->light;
        if (g_hero.state.current == HERO_STATE_CLANK_GLIDE) {
            if (g_hero.clank_pack_moby->next_seq != 1) {
                anim_start_blended(g_hero.clank_pack_moby, 1, 0, 0xA);
            }
        } else {
            p = g_hero.clank_pack_moby;
            if (*(u8 *)(p + 0x43) != 0) {
                anim_start_blended(g_hero.clank_pack_moby, 0, 0, 0x11);
            }
        }
    }
}
/* passes the measured byte and constants to two callees */
void hero_play_footstep_effect(void) {
 hero_play_footstep_sound_dust(g_hero.ground_sound_class,0,1,0x32);
 hero_queue_delayed_event(0x16,7,0);
}
