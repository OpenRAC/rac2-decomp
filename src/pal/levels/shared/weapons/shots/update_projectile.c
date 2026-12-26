#include "names.h"
/* func_PAL_L05_0042CC68, the PAL copy of func_L05_00427238: the same C, where rename func_L05_004276E8 becomes func_PAL_L05_0042D118; rename func_L05_00424990 becomes func_PAL_L05_0042A240; lit 10 becomes 8. */
#include "common.h"
#include "pvars/projectile4482.h"
#include "structs/moby.h"

extern void FastVecAdd(void *a, void *b, void *c);

extern int snd_play_from_class_bank(int, int, char *, int);

extern void DeleteMoby(void *);

/* Same shape as func_L05_004260B8, on its own data slot and with its own tail. */
/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
extern int fast_dec_word_timer(void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int coll_test_point(void *, int, void *, float);
extern void projectile_l05_impact_spawn_pal(void *, void *, void *);
extern void *moby_spawn_large_explosion_pal(void *, int, int, int, int, int, int, int, int, int, int, float);
extern unsigned char *space_explosion_allocate_slot(void *, int, int);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);
extern char *part_spawn_trailing_spark(void *, void *, int, int, int, int, float);
extern float g_projectile_hit_radius_alt __attribute__((sda));
extern float g_projectile_hit_radius_normal __attribute__((sda));
extern char g_projectile_pos_scratch[], g_collision_l05_result[];
extern u8 *g_part_tex_l05_by_type[] NOT_SDA;

typedef struct { char pad[0x18]; char *hit; int count; int point[4]; } Collision;

/* End of a shot's flight: the optional burst, then the object is removed. */
static __inline__ void ShotEndFlight(char *object, Projectile4482Vars *state)
{
    if (state->has_trail) {
        if (state->is_large)
            moby_spawn_large_explosion_pal(object + 0x10, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
        space_explosion_allocate_slot(object + 0x10, 0, 0);
    }
    DeleteMoby(object);
}

/* Per-frame update of a shot: moves it, removes it when it leaves the 2..1021 world box or expires
 * (with a last collision test), and otherwise tests for a hit and leaves a three-step trail.
 * The end-of-flight code is expanded once per exit and jump2 cross-jumps the copies. The two
 * collision.point loads merge through their shared REG_EQUIV constant, which leaves a dead lui
 * before the impact code, so one shared label does not reproduce it.
 */
void UpdateProjectile_pal(Moby *object)
{
    float old[4], pos[4], step[4], random[4];
    Projectile4482Vars *state = object->pvars;
    int hit;
    int i;
    char *particle;
    float value;
    float angle;
    float radius;
    float x;
    Collision *collision;

    qcopy(old, object->position);
    FastVecAdd(object->position, object->position, state);
    object->scale += 0.07f;
    if (object->scale > object->pclass->scale)
        object->scale = object->pclass->scale;
    if (fast_dec_word_timer(&state->frames_left)) {
        DeleteMoby(object);
        return;
    }
    x = object->position[0];
    value = 2.0f;
    if (x < value || x > 1021.0f
        || object->position[1] < value || object->position[1] > 1021.0f
        || object->position[2] < value || object->position[2] > 1021.0f) {
        DeleteMoby(object);
        return;
    }
    if (fast_dec_word_timer(&state->spawn_delay)) {
        hit = 0;
        radius = state->is_large ? g_projectile_hit_radius_alt : g_projectile_hit_radius_normal;
        if (coll_test_point(object->position, 16, (void *)state->target, radius)) {
            hit = 1;
            qcopy(object->position, g_projectile_pos_scratch);
        }
        if (hit || CollLine(old, object->position, 16, (void *)state->target, 0)) {
            collision = (Collision *)g_collision_l05_result;
            if (collision->hit) {
                snd_play_from_class_bank(7, 0, object, 0xFBF);
                qcopy(object->position, &collision->point);
                projectile_l05_impact_spawn_pal(object, state, object->position);
                ShotEndFlight(object, state);
                return;
            }
        }
        ShotEndFlight(object, state);
        return;
    }
    if (GetCollHitMaterial() != 6) {
        hit = 0;
        radius = 1.0f;
        if (state->is_large)
            radius = 1.5f;
        if (coll_test_point(object->position, 16, (void *)state->target, radius)) {
            hit = 1;
            qcopy(object->position, g_projectile_pos_scratch);
        }
        if (hit || CollLine(old, object->position, 16, (void *)state->target, 0)) {
            snd_play_from_class_bank(7, 0, object, 0xFBF);
            qcopy(object->position, &((Collision *)g_collision_l05_result)->point);
            projectile_l05_impact_spawn_pal(object, state, object->position);
            ShotEndFlight(object, state);
            return;
        }
    }
    qcopy(pos, old);
    FastVecSub(step, object->position, old);
    FastVecScale(step, step, 0.333f);
    for (i = 2; i >= 0; i--) {
        FastVecAdd(pos, pos, step);
        value = math_random_angle();
        angle = math_random_angle();
        vec_build_spherical_offset(random, 0.015000001f, value, angle);
        if (state->is_large) {
            particle = part_spawn_trailing_spark(pos, random, 0x4FFF0040, 0x1FFF0040, 8, 1, 30000.0f);
            if (particle)
                particle[2] = g_part_tex_l05_by_type[97][7];
            particle = part_spawn_trailing_spark(pos, random, 0x4FFF2040, 0x1FFF2040, 8, 1, 15000.0f);
        } else {
            particle = part_spawn_trailing_spark(pos, random, 0x4F00FF20, 0x1F00FF20, 8, 1, 30000.0f);
            if (particle)
                particle[2] = g_part_tex_l05_by_type[97][7];
            particle = part_spawn_trailing_spark(pos, random, 0x4F20FF20, 0x1F20FF20, 8, 1, 15000.0f);
        }
        if (particle)
            particle[2] = g_part_tex_l05_by_type[97][7];
    }
}
