#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    short fade;
    unsigned char kind;
    unsigned char unk03;
} ParticleMotion;
typedef struct {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    int colour;
    unsigned char unk08;
    unsigned char unk09;
    short life;
    float unk0C;
    TI128 position;
    ParticleMotion motion;
} Particle;

extern Particle *part_alloc(int);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern int math_random_int_below(int);
extern unsigned char *g_part_tex_bluish_fade_table;

/* Creates a bluish particle that fades out over the given life. */
Particle *part_spawn_bluish_fade(TI128 *position, int life, int kind, int extra)
{
    Particle *p = part_alloc(0x3E);

    if (p != 0) {
        ParticleMotion *m = &p->motion;

        p->position = *position;
        p->colour = 0x7F7F4040;
        p->unk09 = FloatToInt(4.0f) + 0x40;
        p->unk01 = 0;
        p->unk03 = 0x48;
        p->unk0C = 30000.0f;
        p->unk08 = math_random_int_below(0xFF);
        m->kind = kind;
        m->unk03 = extra;
        if (kind >= 2) {
            kind = 0;
        }
        p->unk02 = g_part_tex_bluish_fade_table[kind];
        m->fade = FloatToInt(127.0f / IntToFloat(life));
        p->life = life;
    }
    return p;
}
