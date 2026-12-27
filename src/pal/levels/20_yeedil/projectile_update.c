#include "common.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/collision.h"

#include "moby_classes.h"
#include "pvars/projectile4850.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void EmitJitteredParticleTrail_pal(char *);
extern void part_spawn_spark_burst_l20_pal(char *, int, int);
extern void gfx_draw_projectile_trail(void);
extern CollisionHit g_collision_hit_l20;

/* Flies a shot forward each frame, checks what it hits, and on a hit makes sparks and removes the shot. (PAL version) */
void projectile_update_l20_pal(Moby *moby) {
    char *position = moby->position;
    Projectile4850Vars *vars = moby->pvars;
    char *velocity;
    char hit_info[0x30];

    vec_copy(vars->last_position, position);
    velocity = ((char *)vars->velocity);
    FastVecAdd(position, position, velocity);
    make_hit_descriptor(hit_info, (int)moby, 0x10001, velocity, vars->radius);
    if (CollLine(vars, position, 0, (int)moby->parent, hit_info) != 0
        || fast_dec_word_timer(&vars->life) != 0) {
        part_spawn_spark_burst_l20_pal((char *)g_collision_hit_l20.point.i, 0x14, 1);
        snd_play_from_class_bank(2, 0, moby, 0x12EF);
        DeleteMoby((int)moby);
    } else {
        EmitJitteredParticleTrail_pal(moby);
        gfx_add_draw_callback_third(gfx_draw_projectile_trail, (int)moby);
    }
}


/* Spawns an object of type 0x12F2 and fills its position and its sub-record vector. */
/* Creates a Yeedil shot at a position with a direction and a size, owned by another object. (PAL version) */
char *projectile_spawn_l20_pal(char *owner, char *position, char *direction, float radius) {
    Projectile4850Vars *vars;
    Moby *moby = CreateMoby(MOBY_CLASS_PROJECTILE_5);

    if (moby != 0) {
        *(int *)&moby->parent = (int)owner;
        vec_copy(moby->position, position);
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        vec_copy(vars->velocity, direction);
        vars->radius = radius;
        vars->life = 0xFA;
    }
    return moby;
}
