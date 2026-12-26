#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/clank_scene.h"

extern u8 *g_moby_record_base[] __attribute__((sda));
extern f32  FastAddRotations(f32 moby, f32 a1);
extern void hero_reset_position_and_direction(char *moby, char *a1, s32 a2, s32 a3);
extern void SetHeroMode(s32 moby, s32 a1, char *a2);
extern void cam_reset_entry(s32 moby);
extern void script_queue_keyed_request(s32 moby, s32 a1);
extern u8   g_clank_scene_done_flag;

typedef int TI128 __attribute__((mode(TI)));

/* The actor's per-frame update: the entry's flags are cleared, its record is copied
   and rotated by pi/3, and the resident block's float is turned the other way. */
void clank_scene_finish(Moby *moby)
{
    ClankSceneVars *vars = moby->pvars;
    Moby *entry = g_moby_record_base[0] + *(s32 *)vars * 0x100;
    u16 flags = entry->flags;
    char *record_ptr = entry->rot;
    s32 class_data = (s32)entry->pclass;
    TI128 copy;
    f32 *z_value;
    Hero *base;

    flags = (flags & 0xFFBE) | 0x1000;
    entry->flags = flags;
    entry->collision = *(s32 *)(class_data + 0x10);
    qcopy(&copy, record_ptr);
    z_value = (f32 *)((char *)&copy + 8);
    *z_value = FastAddRotations(*z_value, -1.0471977f);
    hero_reset_position_and_direction(entry->position, (char *)&copy, 0, 1);
    SetHeroMode(1, 0x3F, entry);
    base = &g_hero;
    base->motion.rot[2] = FastAddRotations(base->motion.rot[2], 1.0471977f);
    cam_reset_entry(vars->unk_28);
    script_queue_keyed_request(vars->request_key, -1);
    g_clank_scene_done_flag = 1;
}
