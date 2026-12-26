#include "common.h"
#include "pvars/moving_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int part_alloc_effect_slot(void *a0, void *a1, float f12, float f13, float f14);
extern int part_l00_alloc_effect_slot_2(void *a0, float f12, float f13, float f14, float f15, float f16);
extern float math_random_angle(void);
extern void euler_rotation_basis(void *a0, void *a1);
extern unsigned int g_effect_moby_count __attribute__((sda));

/* Creates the level's own object, fills the header the object carries, copies the two
   16-byte records it is given into it, and lets the shared helpers set the rest up.
   The object is returned; a null one is returned unchanged. */
void *effect_spawn_moby_pal(Moby *owner, char *param, char *position, char *vector)
{
    Moby *new_moby;
    MovingEffectVars *vars;
    char *position_ptr;
    unsigned short flags;

    new_moby = (char *)CreateMoby(0x9A9 /* moby class 2473 */);
    if (new_moby != 0) {
        flags = new_moby->flags;
        new_moby->update_dist = 0xFF;
        new_moby->draw_dist = 0x1FF;
        new_moby->flags = flags | 0x100;

        vars = new_moby->pvars;
        position_ptr = new_moby->position;
        vars->owner_class = owner->oclass;
        vars->unk_34 = 0x64;
        vars->radius = 0.01f;
        vars->kind = (int)param;

        *(VecQuad *)position_ptr = *(VecQuad *)position;
        *(VecQuad *)vars->offset = *(VecQuad *)vector;
        *(VecQuad *)vars->velocity = *(VecQuad *)vector;

        vars->effect_slot = part_alloc_effect_slot(new_moby, 0, 1.0f, 1.0f, 1.0f);
        vars->delay = 0;
        vars->trail_count = 0;
        new_moby->state = 0;
        g_effect_moby_count = g_effect_moby_count + 1;
        vars->light_index = part_l00_alloc_effect_slot_2(position_ptr, 0.0f, 0.0f, 0.25f, 0.14f, 1.0f);
        new_moby->rot[0] = math_random_angle();
        new_moby->rot[1] = math_random_angle();
        new_moby->rot[2] = math_random_angle();
        new_moby->rot[3] = 0.0f;
        euler_rotation_basis(new_moby->rot_rows, new_moby->rot);
    }
    return new_moby;
}
