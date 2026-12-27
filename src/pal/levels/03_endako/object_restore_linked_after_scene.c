#include "common.h"
#include "units.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/save.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/clank_scene.h"
#include "structs/vector.h"

extern void part_start_record_effect_by_index_pal(s32 a0, s32 a1);

/* Restores the linked object after the scene: puts the hero state back, shows the object again
   and clears its timer. */
void object_restore_linked_after_scene_pal(Moby *moby)
{
    ClankSceneVars *vars = moby->pvars;

    part_start_record_effect_by_index_pal(vars->first_target, vars->second_target);
    MemcardSave(0, -1);
    vars->spawned->flags |= 0x41;
    vars->spawned->flags &= ~0x1000;
    vars->spawned->collision = 0;
    vars->spawned->state_time = 0;
}

extern Moby *g_moby_pool_start_l03[] __attribute__((sda));
extern void hero_reset_position_and_direction_pal(char *moby, char *a1, s32 a2, s32 a3);
extern void SetHeroMode_pal(s32 moby, s32 a1, char *a2);
extern u8   g_clank_scene_done_flag;

/* The actor's per-frame update: the entry's flags are cleared, its record is copied
   and rotated by pi/3, and the resident block's float is turned the other way. */
void clank_scene_finish_pal(Moby *moby)
{
    ClankSceneVars *vars = moby->pvars;
    Moby *entry = &g_moby_pool_start_l03[0][vars->linked_moby];
    u16 flags = entry->flags;
    char *record_ptr = entry->rot;
    MobyClass *class_data = entry->pclass;
    VecQuad copy;
    f32 *z_value;

    flags = (flags & 0xFFBE) | 0x1000;
    entry->flags = flags;
    entry->collision = class_data->collision;
    qcopy(&copy, record_ptr);
    z_value = (f32 *)((char *)&copy + 8);
    *z_value = FastAddRotations(*z_value, -1.0471977f);
    hero_reset_position_and_direction_pal(entry->position, (char *)&copy, 0, 1);
    SetHeroMode_pal(1, 0x3F, entry);
    g_hero.motion.rot[2] = FastAddRotations(g_hero.motion.rot[2], DEG(60));
    cam_reset_entry(vars->camera);
    script_queue_keyed_request(vars->request_key_20, -1);
    g_clank_scene_done_flag = 1;
}
