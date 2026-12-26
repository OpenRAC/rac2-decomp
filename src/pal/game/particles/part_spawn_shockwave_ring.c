#include "include_asm.h"

#include "common.h"
#include "pvars/debris_shrinking_spinning.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float math_random_float_range(float low, float high);
extern void set_moby_color(void *moby, u8 r, u8 g, u8 b);
extern float IntToFloat(s32 value);
extern void func_002A0F48(void *moby);

/* Creates a ring-shaped shockwave effect at a position. The ring starts with a random spin and grows in size (PAL copy). */
char *part_spawn_shockwave_ring_pal(char *parent, char *position, char *child_pos, s32 index, u8 r, u8 g, u8 b, u8 a, f32 scale)
{
    Moby *moby;
    DebrisShrinkingSpinningVars *child_vars;
    char spin_vec[16];
    float angles[3];

    moby = CreateMoby(0x70);
    if (moby != 0) {
        child_vars = moby->pvars;
        *(VecQuad *)angles = 0;
        angles[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        angles[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        angles[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        *(VecQuad *)spin_vec = *(VecQuad *)angles;
        moby->state = 0;
        moby->alpha = a;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        set_moby_color(moby, r, g, b);
        child_vars->full_size = moby->scale * scale;
        *(s32 *)&moby->scale = 0;
        child_vars->parent = parent;
        qcopy(moby->position, position);
        qcopy(child_vars, child_pos);
        qcopy(moby->rot, spin_vec);
        child_vars->duration = index;
        child_vars->timer = *(u16 *)&child_vars->duration - 3;
        moby->scale = IntToFloat(index - (short)(*(u16 *)&child_vars->duration - 3))
                * child_vars->full_size / IntToFloat(child_vars->duration);
        child_vars->full_alpha = a;
        func_002A0F48(moby);
    }
    return moby;
}
