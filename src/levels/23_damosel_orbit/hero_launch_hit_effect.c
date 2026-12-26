#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"

typedef struct Vecs {
    VecQuad a;
    VecQuad b;
    VecQuad unused[3];
    VecQuad c;
    VecQuad d;
} Vecs;

extern float g_mothership_hit_speed __attribute__((sda));


extern unsigned char *fast_shot_create_child(char *, char *, char *, int, float);


/* Fills the stack vectors v.a, v.b, v.c and v.d from the table at g_hero, the owner's helper and a
   unit vector (0, 1, 0, 1) whose second float is negated when arg2 is set, scales v.d by
   g_mothership_hit_speed / 60 and passes it with v.c and arg1 to fast_shot_create_child; then calls snd_play_from_class_bank.
   The clear of v.c is retail's `sq $zero,0($reg)`, a scheduling barrier (-frac2-zero-ti-barrier): the 1.0f
   is made before it, as retail does, and the table base is one local, so that the `lw 0x2290` and the
   `addiu 0x80` share its register. */
/* Works out a push direction from the hero's position and facing, then launches a hit effect that way and plays its sound. */
void hero_launch_hit_effect(Moby *moby, float strength, int unused1, int mirror) {
    DamoselEnemy2Vars *vars = moby->pvars;
    Vecs v;
    Hero *base = &g_hero;
    float one;

    FastVecScale((char *)&v.a, base->moby->rot_rows[2], 3.0f);
    FastVecAdd((char *)&v.a, (char *)&v.a, base->motion.pos);
    one = 1.0f;
    v.c = 0;
    ((float *)&v.c)[1] = one;
    ((float *)&v.c)[3] = one;
    if (mirror != 0)
        ((float *)&v.c)[1] = -((float *)&v.c)[1];
    moby_transform_joint_point(vars->target_moby, mirror, (char *)&v.b);
    transform_vector((char *)&v.c, (char *)&v.c, (char *)&v.b);
    FastVecSub((char *)&v.d, (char *)&v.a, (char *)&v.c);
    vec_scale_to_length((char *)&v.d, (char *)&v.d, g_mothership_hit_speed * 0.016666668f);
    fast_shot_create_child(moby, (char *)&v.d, (char *)&v.c, 0, strength);
    snd_play_from_class_bank(3, 0, moby, 0x7E5);
}
