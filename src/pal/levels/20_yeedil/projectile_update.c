#include "include_asm.h"

#include "common.h"
#include "pvars/projectile4850.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void FastVecAdd(char *, char *, char *);
extern void make_hit_descriptor(char *, int, int, void *, float);
extern int CollLine(void *, void *, int, int, void *);
extern int fast_dec_word_timer(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void gfx_add_draw_callback_third(void *, int);
extern void EmitJitteredParticleTrail_pal(char *);
extern void part_l20_spawn_spark_burst_pal(char *, int, int);
extern void gfx_draw_projectile_trail(void);
extern void DeleteMoby(int);
extern char g_spark_position[];

/* Flies a shot forward each frame, checks what it hits, and on a hit makes sparks and removes the shot. (PAL version) */
void projectile_l20_update_pal(Moby *moby) {
    char *position = moby->position;
    Projectile4850Vars *vars = moby->pvars;
    char *velocity;
    char buf[0x30];

    *(VecQuad *)vars->last_position = *(VecQuad *)position;
    velocity = ((char *)vars->velocity);
    FastVecAdd(position, position, velocity);
    make_hit_descriptor(buf, (int)moby, 0x10001, velocity, vars->radius);
    if (CollLine(vars, position, 0, (int)moby->parent, buf) != 0
        || fast_dec_word_timer(&vars->life) != 0) {
        part_l20_spawn_spark_burst_pal(g_spark_position, 0x14, 1);
        snd_play_from_class_bank(2, 0, moby, 0x12EF);
        DeleteMoby((int)moby);
    } else {
        EmitJitteredParticleTrail_pal(moby);
        gfx_add_draw_callback_third(gfx_draw_projectile_trail, (int)moby);
    }
}


/* Spawns an object of type 0x12F2 and fills its position and its sub-record vector. */
/* Creates a Yeedil shot at a position with a direction and a size, owned by another object. (PAL version) */
char *projectile_l20_spawn_pal(char *moby, char *position, char *direction, float radius) {
    Projectile4850Vars *vars;
    Moby *shot = CreateMoby(0x12F2);

    if (shot != 0) {
        *(int *)&shot->parent = (int)moby;
        *(VecQuad *)shot->position = *(VecQuad *)position;
        vars = shot->pvars;
        shot->update_dist = 0xFF;
        *(VecQuad *)vars->velocity = *(VecQuad *)direction;
        vars->radius = radius;
        vars->life = 0xFA;
    }
    return shot;
}
