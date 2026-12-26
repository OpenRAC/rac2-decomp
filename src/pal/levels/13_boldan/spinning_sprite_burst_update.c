#include "include_asm.h"

#include "common.h"
#include "pvars/spinning_sprite_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float g_default_l13_effect_vector;
extern void moby_set_state(char *, s32, s32);
extern void *moby_get_hit(char *, s32, s32);
extern void *part_spawn_object_following_effect(void *, char *, s32, s32, float, float, s32, s32, s32, s32);
extern int PlayMobySound(s32, s32, char *);
extern void part_spawn_scaled_bolts_pal(char *, s32, float);
extern char *SpawnExplosion_pal(void *, s32, s32, s32, float, float, s32, s32, s32, s32, s32, s32, s32, s32);
extern float FastAddRotations(float, float);
extern void euler_rotation_basis(void *, void *);
extern void part_spawn_masked_debris_pal(char *, s32, float *, float, float, float, float, s32);
extern void DeleteMoby(char *);

/* Three-state effect object: arms its emitter, waits for the trigger, then spins a burst of four sprites and retires. */
void spinning_sprite_burst_update_pal(Moby *obj)
{
    Vec4 v;
    SpinningSpriteBurstVars *rec = obj->pvars;
    s32 i;
    char *pos, *rot;

    switch (obj->state) {
    case 0:
        v.q = 0;
        v.f[2] = 2.0f;
        part_spawn_object_following_effect(&v, obj, 0x40204080, -1, 420000.0f, 1.0f, 1, -1, 0, -1);
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (moby_get_hit(obj, 0x04010000, 0) != 0 && rec->unbreakable == 0)
            moby_set_state(obj, 2, -1);
        obj->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        PlayMobySound(0, 0, obj);
        part_spawn_scaled_bolts_pal(obj, 4, 0.0f);
        pos = obj->rot_rows;
        rot = obj->rot;
        SpawnExplosion_pal(obj->position, 0, 0x19, 0x14, 0.5f, 20.0f, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0);
        i = 3;
        do {
            i--;
            obj->rot[2] = FastAddRotations(obj->rot[2], 1.5707964f);
            euler_rotation_basis(pos, rot);
            part_spawn_masked_debris_pal(obj, 0xF, &g_default_l13_effect_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
            obj->parts_left = 0;
        } while (i >= 0);
        DeleteMoby(obj);
        return;
    }
}
