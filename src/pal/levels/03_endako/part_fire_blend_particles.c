#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "structs/particle.h"

typedef struct {
    s32 a;
    s32 b;
    f32 c;
    f32 d;
} ParticleSetup;

extern Moby *g_moby_pool_start_l03 __attribute__((sda));
extern u8 *SpawnSpinningSparkParticle_pal(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern void value_set_and_smooth_pal(void *entity, float *target, float f, int a, int b);
extern float g_particle_fire_blend_scale __attribute__((sda));
extern u8 *g_moby_group_lists_l03[];

/* Sets the entity's two blend channels up, then fires two particles: the engine builds
 * each one from the state's direction, a random count and a colour, and the caller fills
 * the record's own fields in.  The two blocks fill the FIRST particle's header again, and
 * the second one keeps its own pointer to the sub-record: both are the original's own
 * wording, and the compiler's schedule depends on it. */
void part_fire_blend_particles_pal(Moby *moby) {
    EndakoPathActorVars *vars = moby->pvars;
    float buf[4];
    ParticleSetup setup;
    float spawn_pos[4];
    u16 timer;
    s32 spin;
    f32 f;
    Particle *particle;
    Particle *particle2;
    u8 *particle_data;
    u8 *particle2_data;

    fast_dec_word_timer(&vars->attack_delay);
    FastDecTimer(&vars->look_delay);
    FastDecTimer(&vars->timer);
    joint_turn_update(moby, &vars->joint0_turn, 0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    joint_turn_update(moby, &vars->joint1_turn, 1, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    timer = moby->state_time;
    if (timer <= 0xFFFE)
        moby->state_time = timer + 1;
    vec_transform_by_object_or_given(moby, buf, vars->move.velocity, 0);
    f = buf[1] * g_particle_fire_blend_scale;
    moby->rot[0] = f;
    /* The four words the engine reads the particle's setup from, in the order the
     * original stores them. */
    setup.a = 0;
    setup.c = -0.02f;
    setup.d = 1.0f;
    setup.b = 0;
    spin = math_random_int_below(16);
    if (math_random_int_below(2))
        spin = -spin;
    moby_transform_joint_to_world(moby, 4, spawn_pos);
    spawn_pos[2] += 0.1f;
    particle = SpawnSpinningSparkParticle_pal(spawn_pos, 0.1f, 1.0f, 0.9f, spin, &setup,
                             105000.0f, 0xDF204080, 0);
    if (particle != 0) {
        particle_data = particle->data;
        particle->timer = 4;
        particle->draw_range = FloatToInt(4.0f) + 0x70;
        *(u32 *)(particle_data + 4) = 2;
        particle_data[0xA] = 0xDF;
        particle_data[0xB] = particle->timer;
    }
    particle2 = SpawnSpinningSparkParticle_pal(spawn_pos, 0.1f, 1.0f, 0.9f, spin, &setup,
                              105000.0f, 0xDF204080, 0);
    particle2_data = (unsigned char *)particle2;
    if (particle2_data != 0) {
        particle->timer = 4;
        particle2_data += 0x20;
        particle->draw_range = FloatToInt(4.0f) + 0x70;
        *(u32 *)(particle2_data + 4) = 2;
        particle2_data[0xA] = 0xDF;
        particle2_data[0xB] = particle->timer;
    }
    if (moby->in_view != 0)
        value_set_and_smooth_pal(moby, (float *)(&vars->joint5_turn), 2.5f, 5, 1);
}

/* Same walk as sweeper_bot_mark_stream after seeding two state halfwords. */
void rivet_bot_mark_stream_pal(Moby *moby) {
    EndakoPathActorVars *vars = moby->pvars;
    u8 *id_list;
    u8 *id_cursor;
    Moby *moby_table;

    vars->was_hit = 1;
    vars->look_delay = 0xC8;
    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_moby_group_lists_l03[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_table = g_moby_pool_start_l03;
    for (;;) {
        Moby *record = (unsigned char *)&moby_table->bsphere[((*(unsigned short *)id_cursor & 0x7FFF)) * 64];

        if ((signed char)record->state >= 0) {
            if (record->oclass == MOBY_CLASS_MEGACORP_RIVET_BOT) {
                ((EndakoPathActorVars *)record->pvars)->was_hit = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}
