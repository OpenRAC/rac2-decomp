#include "include_asm.h"
#include "common.h"
#include "pvars/spray_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern s32 g_spray_piece_table_a __attribute__((sda));
extern s32 g_spray_piece_table_b __attribute__((sda));
extern s32 g_spray_piece_table_c __attribute__((sda));
extern s32 g_spray_piece_param __attribute__((sda));
extern void moby_set_state(char *, s32, s32);
extern void *moby_get_hit(char *, s32, s32);
extern void vec_local_to_world(char *, void *, float, float, float);
extern void *part_spawn_object_following_effect(void *, char *, s32, s32, float, float, s32, s32, s32, s32);
extern void part_explode_object_into_pieces_pal(char *, s32 *, s32 *, s32 *, s32, s32, s32, s32, s32, s32, s32);
extern void vec_local_offset_to_world(char *, void *, float, float, float);
extern char *SpawnExplosion_pal(void *, s32, s32, s32, float, float, s32, s32, s32, s32, s32, s32, s32, s32);
extern void DeleteMoby(char *);

/* The func_L20_00449178 three-state effect for level 17: the start point is taken from the
   object (func_L17_00326F38) and the closing spray is sized by the object's scale.
   func_L00_0032A258 is void here: a value-returning prototype moves the 0xFFFF
   argument's load. */
/* Runs a three-step effect: starts a glow, waits for it to finish, then sprays a burst and removes the object. */
void spray_effect_update_pal(Moby *object)
{
    Vec4 origin;
    SprayEffectVars *vars = object->pvars;

    origin.q = 0;
    switch (object->state) {
    case 0:
        vec_local_to_world(object, &origin, 0.0f, 0.0f, 20.0f);
        part_spawn_object_following_effect(&origin, object, 0x10008080, -1, 336000.0f, 0.75f, 1, -1, 0, 0x60);
        moby_set_state(object, 1, -1);
        return;
    case 1:
        if (moby_get_hit(object, 0x04010000, 0) != 0 && vars->unbreakable == 0)
            moby_set_state(object, 2, -1);
        object->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        part_explode_object_into_pieces_pal(object, &g_spray_piece_table_c, &g_spray_piece_table_b, &g_spray_piece_table_a, 0xFFFF, 0, g_spray_piece_param, 0, 0xFFFF, 0xFF, 0);
        vec_local_offset_to_world(object, &origin, 0.0f, 0.0f, 20.0f);
        SpawnExplosion_pal(&origin, 0, 0xC, 0xA, object->scale * 10.0f, 20.0f, 0xA, 0xA, 0, 0, 1, 0, 0, 0);
        DeleteMoby(object);
        return;
    }
}
