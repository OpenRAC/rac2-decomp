#include "common.h"
#include "pvars/dobbo_orbit_homing_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"




extern float g_shot_l23_speed_scale __attribute__((sda));

extern float g_shot_min_aim_dot __attribute__((sda));

extern u8 *g_mothership_boss_moby __attribute__((sda));

extern s32 g_boss_effect_position;

/* A 16-byte global vector: retain the unsplit address form, as in retail. */
extern VecQuad g_hero_back_dir MACRO_ADDR;


extern void moby_init_child_from_parent(u8 *, u8 *);

extern void mothership_project_point_onto_surface(void *, float);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);

extern float gravity_get_center_distance(void *);

extern float fast_vec_dist(void *, void *);

extern float math_fabs(float);

extern float FastVecDot(void *, void *);

extern void FastVecScale(void *, void *, float);

extern s32 mothership_is_held(void);

extern s32 PlayMobySound(s32, s32, u8 *);

/* Creates the follower object for `src` (the effect that tracks `target`, or the hero, or nothing): copies
   the pose rows, fills the state, and when it has a live target works out the direction, the distance and
   the aim test, dropping the target when the aim, the range or the helper says so. */
/* Creates a homing shot. It chooses a target (given, the hero, or none), points the shot
   at it, and drops the target if it is too far, off to the side or blocked. */
u8 *SpawnTrackingEffect(u8 *src, VecQuad *pos, u8 *target, s32 track_moby, s32 track_point) {
    Moby *obj;
    DobboOrbitHomingShotVars *vars;
    VecQuad loc[4];
    float target_value;
    float source_value;
    float distance;
    float aim_dot;
    s32 too_far_off;
    u8 *hero;
    VecQuad row0;
    VecQuad row1;
    VecQuad row2;
    VecQuad *back_dir;

    obj = CreateMoby(0x118F /* moby class 4495 */);
    if (obj != 0) {
        vars = obj->pvars;
        moby_init_child_from_parent(obj, src);
        obj->scale = obj->scale * g_shot_l23_speed_scale;
        obj->flags = obj->flags | MOBY_OWN_MATRIX;
        vars->speed = 0.33333334f;
        row0 = *(VecQuad *)(src + 0xC0);
        *(VecQuad *)obj->rot_rows = row0;
        row1 = *(VecQuad *)(src + 0xD0);
        *(VecQuad *)obj->rot_rows[1] = row1;
        row2 = *(VecQuad *)(src + 0xE0);
        *(VecQuad *)obj->rot_rows[2] = row2;
        *(u8 **)&vars->owner = src;
        qcopy(obj->position, pos);
        vars->timer = 0x96;
        obj->scale = obj->scale + obj->scale;
        vars->track_flag = track_moby;
        vars->chase_flag = track_point;
        hero = g_mothership_boss_moby;
        if (target != 0) {
            vars->target_18 = target;
            vars->color = 0x890000;
        } else {
            if (hero != 0) {
                vars->target_18 = hero;
                if (*(s16 *)(hero + 0xAA) == MOBY_CLASS_MOTHERSHIP_BOSS_PART) {
                    vars->target_2C = &g_boss_effect_position;
                } else {
                    vars->target_2C = hero + 0x10;
                }
                vars->color = 0x890000;
            } else {
                *(s32 *)&vars->target_18 = 0;
                vars->color = 0x890000;
                vars->chase_flag = 0;
                vars->track_flag = 0;
            }
        }
        if (src == g_hero.moby) {
            vars->chase_flag = 1;
        }
        if (vars->track_flag == 0 && (s32)vars->target_18 != 0) {
            qcopy(loc, (void *)vars->target_2C);
            mothership_project_point_onto_surface(loc, 0.0f);
            FastVecSub(vars->direction, (u8 *)vars->target_2C, obj->position);
            qcopy(&loc[1], obj->position);
            mothership_project_point_onto_surface(&loc[1], 0.0f);
            FastVecSub(&loc[2], loc, &loc[1]);
            too_far_off = 0;
            vec_scale_to_length(&loc[2], &loc[2], 1.0f);
            vec_scale_to_length(vars->direction, vars->direction, 1.0f);
            source_value = gravity_get_center_distance(src + 0x10);
            target_value = gravity_get_center_distance((u8 *)vars->target_2C);
            distance = fast_vec_dist(loc, &loc[1]);
            if (distance < 5.0f) {
                if (math_fabs(source_value - target_value) > 10.0f) {
                    too_far_off = 1;
                }
            }
            qcopy(&loc[3], obj->rot_rows);
            aim_dot = FastVecDot(&loc[2], &loc[3]);
            if ((src == g_hero.moby && *(&vars->target_18->in_view) == 0) ||
                aim_dot < g_shot_min_aim_dot || 50.0f < distance || too_far_off != 0 || mothership_is_held() != 0) {
                *(s32 *)&vars->target_18 = 0;
            }
            if (src == g_hero.moby) {
                if ((s32)vars->target_18 != 0) {
                    g_hero.giant_clank_aim = ((u8 *)vars->direction);
                } else if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP) {
                    back_dir = (VecQuad *)(src + 0xE0);
                    qcopy(&g_hero_back_dir, back_dir);
                    FastVecScale(&g_hero_back_dir, &g_hero_back_dir, -1.0f);
                    g_hero.giant_clank_aim = (u8 *)&g_hero_back_dir;
                    qcopy(vars->direction, &g_hero_back_dir);
                    vars->track_flag = 0;
                    *(s32 *)&vars->target_18 = 1;
                    vars->chase_flag = 0;
                }
            }
        }
        vars->turn_speed = 0;
        PlayMobySound(1, 0, obj);
        obj->flags = obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM);
        obj->command = 0;
    }
    return obj;
}
