#include "names.h"
/* SpawnLineParticles_pal, the PAL copy of SpawnLineParticles: the same C, where rename part_spawn_cloud becomes part_spawn_cloud_pal; wrap life PAL_FRAMES({e}). */
#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "pvars/homing_shot3799.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/part_tex_by_type.h"
#include "pal_units.h"

extern PartTexByType g_particle_texture_table_l00;
extern u8 *part_spawn_cloud_pal(f32 *pos, f32 *sym, s32 a2, s32 a3, u32 color, s32 alpha, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16);

/* Lays a line of grey particles from ORIGIN towards the object's position (+0x10), about
   0.4 units apart over the length at +0x18 of the object's state, each with a random spin,
   size, lifetime and a small velocity against g_hero.gravity_dir. The velocity's scale is computed in
   its own statement, so the vector's address is formed after that call and stays a plain
   stack address there, while the emitter's copy of it is kept in a saved register. */
void SpawnLineParticles_pal(Moby *self, Vec4 *origin)
{
    Vec4 start;
    Vec4 velocity;
    Vec4 position;
    Vec4 step;
    Vec4 *from = &start;
    float length;
    float size;
    float speed;
    int count;
    int i;
    int life;
    int spin;
    int alpha;
    u32 color;
    Particle *part;

    start.q = (VecQuad)origin->q;
    length = ((HomingShot3799Vars *)self->pvars)->length;
    count = FloatToInt(length * 10.0f) / 4;
    qcopy(position.f, from);
    FastVecSub(step.f, self->position, start.f);
    size = IntToFloat(count);
    vec_scale_to_length(step.f, step.f, length / size);
    for (i = 0; i < count; i++) {
        spin = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
        speed = -(math_random_float_range(0.2f, 1.0f) * PAL_SPEED(PER_SEC(1)));
        FastVecScale((float *)&velocity, g_hero.gravity_dir, speed);
        life = math_random_int_range(30, 50);
        size = math_random_float_range(200.0f, 1000.0f);
        if (rand() & 2) {
            color = 0x404040;
            alpha = 0x50;
        } else {
            color = 0x7F7F7F;
            alpha = 0x50;
        }
        part = part_spawn_cloud_pal(position.f, velocity.f, PAL_FRAMES(life), alpha, color, spin, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        FastVecAdd(position.f, position.f, step.f);
        if (part != 0) {
            part->texture = *g_particle_texture_table_l00.texture;
            part->blend = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
}
