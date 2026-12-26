#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    int colour;
    unsigned char unk08;
    unsigned char unk09;
    short life;
    float size;
    TI128 position;
    struct {
        float velocity[3];
        float scale;
        float floor;
        float angle;
        float spin;
        float drift;
    } motion;
} Particle;
extern Particle *part_alloc(int);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern float math_random_angle(void);
extern unsigned char *g_part_tex_bubble;

/* Spawns a bubble particle at position with velocity; a floor of -1 follows
   the hero (just above it while swimming, else the water level). */
Particle *part_spawn_bubble_pal(TI128 *position, float *velocity, float scale, float floor)
{
    Particle *p = part_alloc(0x22);
    typeof(p->motion) *m = &p->motion;

    if (p != 0) {
        p->colour = 0x88A0A0A0;
        p->unk09 = FloatToInt(4.0f) + 0x40;
        p->unk01 = 0;
        p->unk03 = 0x44;
        m->scale = math_random_float_range(0.75f, 1.25f) * scale;
        p->size = 5.25e+03f;
        p->unk08 = math_random_int_range(-10, 10) - 0x80;
        p->unk02 = *g_part_tex_bubble;
        p->life = math_random_int_range(0x3A, 0x75);
        if (floor == -1.0f) {
            Hero *hero = &g_hero;

            if (hero->state.current == HERO_STATE_SLIDE)
                m->floor = hero->motion.pos[2] + 0.4f;
            else
                m->floor = hero->water_surface_z;
        } else {
            m->floor = floor;
        }
        m->angle = math_random_angle();
        m->spin = math_random_float_range(0.03490659f, 0.13962635f);
        m->drift = math_random_float_range(0.010000001f, 0.028f);
        m->velocity[0] = velocity[0];
        m->velocity[1] = velocity[1];
        m->velocity[2] = velocity[2];
        p->position = *position;
    }
    return p;
}
