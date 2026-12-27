/* visibomb_create_missile_pal, the PAL copy of visibomb_create_missile: the same C, where 3000 becomes 2500;
   hero_l00_set_move_state becomes hero_l00_set_move_state_pal; 0.016666668f becomes 0.020000001f. */
#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/particles.h"
typedef struct {
    char *owner;
    float speed;
    int field08, field0c, lifetime;
    char *attachment;
    int field18, field1c;
    char *attachment20;
    void *matrix24, *matrix28;
    int field2c;
    char pad30[0x14];
    float field44, field48;
    int field4c;
} TetherState;
extern int g_cinematic_phase_flag[] __attribute__((sda)), g_occl_fallback_mode_l00[] __attribute__((sda));
extern int g_spherical_world_l00;
extern float g_visibomb_min_speed __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern void visibomb_start_view(void *);
extern char *cam_follow_create(void *);
extern int hero_l00_set_move_state_pal(int a0, int a1);
extern char *tether_create_fin_piece(char *);
/* Creates the active tether actor and its attachments, inheriting the hero's support frame. */
char *visibomb_create_missile_pal(Moby *owner, char *position, float yaw, float pitch) {
    Moby *actor = CreateMoby(MOBY_CLASS_VISIBOMB_MISSILE);
    TetherState *state;
    float start[4] __attribute__((aligned(16)));
    float side[4];
    if (actor) {
        state = actor->pvars;
        g_cinematic_phase_flag[0] = 1;
        g_hero.visibomb_missile = actor;
        ((Moby *)actor)->update_dist = 0xFF;
        ((Moby *)actor)->in_view = 1;
        ((Moby *)actor)->state = 1;
        ((Moby *)actor)->draw_dist = 0xFF;
        if (g_spherical_world_l00) {
            actor->rot[2] = 0;
            actor->rot[1] = 0;
        } else {
            actor->rot[2] = yaw;
            actor->rot[1] = pitch;
        }
        actor->rot[0] = 0;
        actor->rot[3] = 0;
        state->matrix24 = ((float *)g_hero.visibomb_fins);
        state->matrix28 = ((float *)g_hero.visibomb_fins[1]);
        state->owner = owner;
        qcopy(actor->position, position);
        state->field08 = 0;
        state->field0c = 0;
        if (g_hero.ground_moby && moby_get_ride(g_hero.ground_moby))
            state->speed = FastVecLength(g_hero.motion.displacement);
        else state->speed = 0;
        state->field18 = 0;
        state->field1c = 0;
        state->attachment = 0;
        state->field44 = 0.4f;
        state->lifetime = 2500;
        visibomb_start_view(actor);
        refresh_moby_spatial_bounds(actor);
        {
            char *attachment = cam_follow_create(actor);
            state->attachment = attachment;
            hero_l00_set_move_state_pal(HERO_STATE_VISIBOMB, 1);
        }
        FastMemSet(state->matrix24, 0, 64);
        FastMemSet(state->matrix28, 0, 64);
        AttachManipulator(actor, 0, state->matrix24);
        AttachManipulator(actor, 1, state->matrix28);
        {
            Moby *attachment = tether_create_fin_piece(actor);
            float dt = g_visibomb_min_speed;
            state->attachment20 = (char *)attachment;
            state->field48 = dt * PAL_SPEED(PER_SEC(1));
        }
        moby_copy_hero_light(actor);
        state->field2c = PlayMobySound(0, 4, actor);
        vec_copy((start), owner->position);
        start[2] = ((float *)position)[2];
        if (CollLine(start, position, 0, g_hero.moby, 0)) {
            actor->command = 1;
            qcopy(actor->position, g_collision_hit_l00.point.f);
        }
        g_occl_fallback_mode_l00[0] = 1;
        ForceClaimNotice(6, 0, 1);
        if (g_spherical_world_l00) {
            actor->flags |= MOBY_OWN_MATRIX;
            qcopy(actor->rot_rows, g_hero.facing);
            gravity_get_up_direction(actor->position, actor->rot_rows[2], 1);
            FastVecCross(side, actor->rot_rows, actor->rot_rows[2]);
            vec_scale_to_length(actor->rot_rows[1], side, 1.0f);
            FastVecCross(actor->rot_rows[2], actor->rot_rows[1], actor->rot_rows);
            actor->rot_rows[0][3] = actor->rot_rows[1][3] = actor->rot_rows[2][3] = 0.0f;
        }
        state->field4c = part_alloc_effect_slot(actor, 0, 1.0f, 1.0f, 1.0f);
    }
    return actor;
}
