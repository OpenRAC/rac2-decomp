#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/gameplay.h"


#include "structs/hero.h"
#include "structs/collision.h"
extern void hero_build_relative_point(void *, float, float, float, int);
extern CollisionHit g_collision_l22_result;

/* Checks ahead of the hero for walls and slides the hero's speed along them so it does not run into the wall (PAL). */
void hero_slide_along_walls_pal(int force) {
    float start[4], end[4], extended_start[4], extended_end[4];
    float reach, scale, zero, angle;
    int hit;
    char *velocity = g_hero.motion.velocity;
    if (cam_get_view_space_vector_length(velocity) < 0.002f) return;
    {
        Hero *hero = velocity - 0xF0;
        reach = 0.37f;
        scale = 0.5f;
        if ((unsigned)(hero->state.control_mode - 17) < 2) {
            reach = 0;
            scale = 0.7f;
        } else if (hero->vehicle_mode == HERO_AS_CLANK) {
            reach = 0.35f;
            scale = 0.27f;
        } else if (hero->vehicle_mode == HERO_AS_GIANT_CLANK) {
            reach = 1;
            scale = 5;
        }
        zero = 0;
        hero_build_relative_point(start, zero, zero, reach, 1);
        hero_build_relative_point(extended_start, zero, zero, reach * 0.3f, 1);
    }
    if (force != 0 || vec_length_xy(g_hero.motion.velocity) < 0.01f) {
        vec_scale_to_length(end, &g_hero, scale);
        vec_scale_to_length(extended_end, &g_hero, scale * 1.4f);
    } else {
        cam_set_view_space_height(end, g_hero.motion.velocity, 0);
        vec_scale_to_length(end, end, scale);
        FastVecScale(extended_end, end, 1.4f);
    }
    FastVecAdd(end, end, start);
    hit = -1;
    FastVecAdd(extended_end, extended_end, extended_start);
    {
        Hero *hero = &g_hero;
        if (CollLine(extended_start, extended_end, 2, (void *)hero->moby, 0) && g_collision_l22_result.surface > 0)
            hit = GetCollHitMaterial();
    }
    angle = 0;
    {
        Hero *hero = &g_hero;
        if (CollLine(start, end, 2, (void *)hero->moby, 0) && g_collision_l22_result.surface > 0)
            angle = cam_get_view_space_angle(g_collision_l22_result.normal.f);
    }
    if (angle >= DEG(50) || hit == 8 || hit == 12) {
        Hero *hero = &g_hero;
        CollisionHit *contact = &g_collision_l22_result;
        float *normal = contact->normal.f;
        float dot;
        hero->moby_ahead = (void *)contact->moby;
        cam_set_view_space_height(normal, normal, 0);
        vec_scale_to_length(normal, normal, 1);
        dot = FastVecDot(normal, hero->motion.velocity);
        if (dot < 0) {
            FastVecScale(normal, normal, -dot);
            FastVecAdd(hero->motion.velocity, hero->motion.velocity, normal);
        }
    }
}
