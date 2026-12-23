#include "include_asm.h"
#include "names.h"

extern float IntToFloat(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void part_kill(void *);
extern int math_lerp_int_fraction(int, int, float);
extern int FastDecTimer(short *);
extern int g_hero_mode_state[] __attribute__((sda));
#define FI(p,o) (*(int *)((char *)(p)+(o)))
#define FF(p,o) (*(float *)((char *)(p)+(o)))
#define FS(p,o) (*(short *)((char *)(p)+(o)))
#define FB(p,o) (*(unsigned char *)((char *)(p)+(o)))

/* Damps motion, updates an optional parent-relative position, and tweens the
 * particle's size and color over its remaining lifetime. */
/* Slows a particle down, keeps it following its parent object, and fades its size and color over its life. It removes the particle when the parent is gone or time runs out. */
void part_update_parent_following_fade(char *particle)
{
    float velocity[3], local_offset[3], world_offset[3];
    char *payload = particle + 32;
    char *desc = *(char **)(payload + 28);

    FF(particle, 12) = IntToFloat(FS(desc, 8) * (FI(desc, 12) - FS(particle, 10)) /
                             FI(desc, 12) + FS(desc, 10)) * 1000.0f;
    velocity[0] = FF(particle, 32);
    velocity[1] = FF(payload, 4);
    velocity[2] = FF(payload, 8);
    FastVecScale(velocity, velocity, 0.98f);
    FF(particle, 32) = velocity[0];
    FF(payload, 4) = velocity[1];
    FF(payload, 8) = velocity[2];
    if (!g_hero_mode_state[0]) {
        char *parent = *(char **)(payload + 12);

        if (!parent)
            goto kill_parent;
        if (FB(parent, 32) == 254)
            goto kill_parent;
        if (FB(parent, 32) != 253) {
            local_offset[0] = FF(payload, 16);
            local_offset[1] = FF(payload, 20);
            local_offset[2] = FF(payload, 24);
            FastVecAdd(local_offset, local_offset, velocity);
            FF(payload, 16) = local_offset[0];
            FF(payload, 20) = local_offset[1];
            FF(payload, 24) = local_offset[2];
            matrix_mul_vec3(world_offset, local_offset, *(char **)(payload + 12) + 192);
            FastVecAdd(particle + 16, *(char **)(payload + 12) + 16, world_offset);
        } else {
kill_parent:
            part_kill(particle);
            return;
        }
    } else {
        FastVecAdd(particle + 16, particle + 16, velocity);
    }
    FB(particle, 8)++;
    FI(particle, 4) = math_lerp_int_fraction(FI(desc, 4), FI(desc, 0),
                                (float)FS(particle, 10) / IntToFloat(FI(desc, 12)));
    if (FastDecTimer((short *)(particle + 10)))
        part_kill(particle);
}
