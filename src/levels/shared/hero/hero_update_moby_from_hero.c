#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_L00_002A9600 in its own unit for the grouped lq/sq profile. Its first two
   callees differ by level (ref_ names). */

typedef int TI128 __attribute__((mode(TI)));


extern void ref_L00_002A9600_00(void);
extern void ref_L00_002A9600_01(void);
extern void hero_set_objects_flag_bit(void);
extern void mem_copy_aligned(void *, void *, int);
extern void func_002A0F48(void *);
extern void hero_apply_mode_transform_reversed(void *, void *, float);
extern void vec_store_transformed_entry(void *, int, void *, float, float);

/* Places the hero's moby at the hero and, when it is standing on something,
   updates its two foot contacts. */
void hero_update_moby_from_hero(void)
{
    float footPos[4] __attribute__((aligned(16)));
    float footHeight;
    unsigned char *mobyPtr;

    if (g_hero.hide_hero != 0)
        ref_L00_002A9600_00();
    else
        ref_L00_002A9600_01();
    if (g_hero.vehicle_mode != 4)
        hero_set_objects_flag_bit();
    g_hero.moby->hit_slot = 0xFF;
    mobyPtr = g_hero.moby;
    *(TI128 *)(mobyPtr + 0x10) = *(TI128 *)&g_hero.motion;
    *(TI128 *)(mobyPtr + 0xF0) = *(TI128 *)g_hero.motion.rot;
    mem_copy_aligned(mobyPtr + 0xC0, &g_hero, 0x30);
    func_002A0F48(g_hero.moby);
    if (g_hero.collision_off_frames != 0 || g_hero.moby->collision == 0)
        return;
    *(TI128 *)footPos = *(TI128 *)&g_hero.motion;
    hero_apply_mode_transform_reversed(footPos, footPos, g_hero.capsule_bottom);
    vec_store_transformed_entry(g_hero.moby, 0, footPos, g_hero.capsule_radius, g_hero.capsule_top - g_hero.capsule_bottom);
    footHeight = g_hero.capsule_radius + 0.05f;
    *(TI128 *)footPos = *(TI128 *)&g_hero.motion;
    hero_apply_mode_transform_reversed(footPos, footPos, footHeight);
    vec_store_transformed_entry(g_hero.moby, 1, footPos, g_hero.capsule_radius, g_hero.capsule_top - footHeight);
}
