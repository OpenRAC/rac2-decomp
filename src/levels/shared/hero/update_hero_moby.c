/* func_L00_002A9460: needs -frac2-sticky-volatile-refs (reorg stops at the second qcopy asm); see docs/build/compiler-notes.md. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* Its first two callees differ by level (ref_ names); func_L00_002ADF80 is C in
   L00_002A6420.c with the same 27 places. */

typedef int TI128 __attribute__((mode(TI)));


extern void hero_update_model_tilt(void);
extern void hero_update_model_wobble(void);
extern void mem_copy_aligned(void *, void *, int);
extern void func_002A0F48(void *);
extern void hero_apply_mode_transform_reversed(void *, void *, float);
extern void vec_store_transformed_entry(void *, int, void *, float, float);
extern int hero_is_in_special_kind_or_mode(void);


/* Copies the hero position and facing onto the hero object each frame. When it is on the ground it updates the two foot contact points. */
void update_hero_moby(void)
{
    float foot_pos[4] __attribute__((aligned(16)));
    float foot_height, foot_gap;
    unsigned char *moby_ptr;

    g_hero.moby->hit_slot = 0xFF;
    qcopy(g_hero.moby->position, (TI128 *)g_hero.motion.pos);
    hero_update_model_tilt();
    qcopy(g_hero.moby->rot, (TI128 *)g_hero.motion.rot);
    hero_update_model_wobble();
    mem_copy_aligned(g_hero.moby->rot_rows, &g_hero, 0x30);
    func_002A0F48(g_hero.moby);
    moby_ptr = g_hero.moby;
    if ((*(unsigned char **)(moby_ptr + 0x24))[6] != 0)
        moby_ptr[0x63] = 0x10;
    else
        moby_ptr[0x63] = 0x10;
    if (g_hero.collision_off_frames != 0 || g_hero.moby->collision == 0)
        return;
    qcopy(foot_pos, (TI128 *)g_hero.motion.pos);
    hero_apply_mode_transform_reversed(foot_pos, foot_pos, g_hero.capsule_bottom);
    foot_gap = g_hero.capsule_top - g_hero.capsule_bottom;
    if (foot_gap < 0.05f)
        foot_gap = 0.05f;
    vec_store_transformed_entry(g_hero.moby, 0, foot_pos, g_hero.capsule_radius, foot_gap);
    foot_height = g_hero.capsule_radius + 0.05f;
    if (g_hero.state.control_mode == HERO_MODE_JUMP)
        foot_height += 0.15f;
    if (hero_is_in_special_kind_or_mode() != 0)
        foot_height = g_hero.capsule_bottom;
    qcopy(foot_pos, (TI128 *)g_hero.motion.pos);
    hero_apply_mode_transform_reversed(foot_pos, foot_pos, foot_height);
    foot_gap = g_hero.capsule_top - foot_height;
    if (foot_gap < 0.05f)
        foot_gap = 0.05f;
    vec_store_transformed_entry(g_hero.moby, 1, foot_pos, g_hero.capsule_radius, foot_gap);
}
