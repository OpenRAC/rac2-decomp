#include "common.h"
#include "structs/impact.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"

extern Impact *moby_get_hit(struct Moby *moby, u32 flag_mask, int keep_hit);

#include "structs/hero.h"
#include "structs/moby.h"

typedef struct {
    u8 pad00[0x34];
    u8 damage;
    u8 pad35[0x1b];
    Vec4A origin;
    f32 heightSpeed;
    f32 angularSpeed;
    s32 timer;
    f32 radius;
    f32 age;
} Vars;
extern u8 *g_hud_timer_a_state_l12;
extern u8 *g_second_tracked_object MACRO_ADDR;
extern Vec4 g_zero_vector_l12 MACRO_ADDR;
extern f32 g_ring_blast_start_radius __attribute__((sda));
extern f32 g_ring_blast_hero_range __attribute__((sda));
extern f32 g_ring_blast_max_radius __attribute__((sda));
extern f32 g_ring_blast_duration_seconds __attribute__((sda));
extern f32 g_ring_blast_expand_speed __attribute__((sda));
extern s32 g_ring_blast_spark_color_a __attribute__((sda));
extern s32 g_ring_blast_spark_color_b __attribute__((sda));
extern f32 g_ring_blast_spark_size_min __attribute__((sda));
extern f32 g_ring_blast_spark_size_max __attribute__((sda));
extern f32 g_ring_blast_spark_angle_range __attribute__((sda));
extern s32 g_ring_blast_spark_count __attribute__((sda));
extern s32 g_ring_blast_spark_enabled __attribute__((sda));
extern void DrawAnimatedRings(void *);
extern s32 tracked_object_is_open(void);
extern void tracked_moby_set_state_pal(s32, s32);
extern void make_hit_descriptor(void *, void *, s32, f32, void *);
extern s32 second_tracked_object_is_open(void);
extern void *part_spawn_hero_relative(void *, void *, s32, f32, u8, u8, s32);
extern char *part_spawn_flying_fragment_pal(void *, s32, void *, void *, s32, s32, void *, void *, void *, f32);
extern void global_object_start_pal(s32, s32);

/* Raises the object, emits particles, and expands a damaging ring before reset. */
void expanding_ring_blast_update_pal(Moby *self)
{
    Vec4A spark_dir;
    u8 damage[0x30] __attribute__((aligned(16)));
    Vec4A next;
    Vars *vars = self->pvars;

    switch (self->state) {
    case 0:
        qcopy(&vars->origin, self->position);
        self->state = 1;
        break;
    case 1: {
        f32 distance;
        distance = 100000;
        if (tracked_object_is_open())
            distance = fast_vec_dist((Vec4A *)self->position, g_hud_timer_a_state_l12 + 0x10);
        else if (second_tracked_object_is_open())
            distance = fast_vec_dist((Vec4A *)self->position, g_second_tracked_object + 0x10);
        if (vec_distance_xy((Vec4A *)self->position, ((Vec4A *)g_hero.motion.pos)) < g_ring_blast_hero_range ||
           moby_get_hit(self, 0x30000, 0) || distance < g_ring_blast_hero_range * 0.5f) {
            self->state = 2;
            vars->timer = PAL_FRAMES(FloatToInt(g_ring_blast_duration_seconds * 60));
            vars->radius = g_ring_blast_start_radius;
            vars->age = 0;
        }
        break;
    }
    case 2: {
        f32 step, ratio, angle, cosine, sine, size;
        s32 color, i;
        u8 life, alpha;
        if (flag_set_first_pending(self))
            PlayMobySound(0, 0, self);
        gfx_add_draw_callback_first(DrawAnimatedRings, self);
        vars->age += g_ring_blast_expand_speed * PAL_SPEED(PER_SEC(1));
        math_step_value_toward_target(&self->position[2], &vars->heightSpeed, vars->origin.z + 0.5f, 1, 0.012f, 1);
        ApproachValue(&vars->angularSpeed, PAL_SPEED(PER_SEC(DEG(1440))), PAL_ACCEL(0.1f));
        self->rot[2] = FastAddRotations(self->rot[2], vars->angularSpeed);
        step = g_ring_blast_expand_speed * PAL_SPEED(PER_SEC(1));
        ratio = g_ring_blast_max_radius / step;
        angle = math_random_float_range(-15, 15) * DEG(1);
        sine = FastSin(angle);
        cosine = FastCos(angle);
        angle = math_random_angle();
        spark_dir.x = FastCos(angle) * cosine;
        spark_dir.y = FastSin(angle) * cosine;
        spark_dir.z = sine;
        vec_scale_to_length(&spark_dir, &spark_dir, step);
        color = FastTweenColor(g_ring_blast_spark_color_a, g_ring_blast_spark_color_b, math_random_float_range(0, 1));
        size = math_random_float_range(g_ring_blast_spark_size_min, g_ring_blast_spark_size_max);
        life = FloatToInt(math_random_float_range(1, 1.5f) * 7) & 255;
        alpha = math_random_int_below(255) & 255;
        part_spawn_hero_relative((Vec4A *)self->position, &spark_dir, color, size, life, alpha, 0);
        if (fast_dec_word_timer(&vars->timer)) {
            self->state = 3;
            vars->timer = 17;
            for (i = 0; i < g_ring_blast_spark_count; i++) {
                f32 angle, sine, cosine, size;
                s32 color;
                u8 life, alpha;
                angle = math_random_float_range(-g_ring_blast_spark_angle_range, g_ring_blast_spark_angle_range) * DEG(1);
                sine = FastSin(angle);
                cosine = FastCos(angle);
                angle = math_random_angle();
                spark_dir.x = FastCos(angle) * cosine;
                spark_dir.y = FastSin(angle) * cosine;
                spark_dir.z = sine;
                vec_scale_to_length(&spark_dir, &spark_dir, step);
                color = FastTweenColor(g_ring_blast_spark_color_a, g_ring_blast_spark_color_b, math_random_float_range(0, 1));
                size = math_random_float_range(g_ring_blast_spark_size_min, g_ring_blast_spark_size_max);
                life = FloatToInt(ratio * math_random_float_range(1, 1.5f)) & 255;
                alpha = math_random_int_below(255) & 255;
                part_spawn_hero_relative((Vec4A *)self->position, &spark_dir, color, size, life, alpha, 0);
            }
            vec_random_direction(&spark_dir, PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(2)));
            spark_dir.z = math_random_float_range(5, 8) * PAL_SPEED(PER_SEC(1));
            part_spawn_flying_fragment_pal(self, 0xFF6, self->position, self->rot, 0, 0, &spark_dir, &g_zero_vector_l12, &g_zero_vector_l12, 0);
        }
        break;
    }
    case 3: {
        f32 step, angle;
        s32 i;
        self->flags = (self->flags | 0x41) & 0xEFFF;
        self->collision = 0;
        if (g_ring_blast_max_radius < vars->radius) {
            if (g_ring_blast_spark_enabled) {
                self->flags = (self->flags & 0xEFBE) | 0x1000;
                self->collision = self->pclass->collision;
                qcopy((Vec4A *)self->position, &vars->origin);
                self->state = 1;
                vars->angularSpeed = 0;
                vars->radius = 0;
            }
            break;
        }
        gfx_add_draw_callback_first(DrawAnimatedRings, self);
        step = g_ring_blast_expand_speed * PAL_SPEED(PER_SEC(1));
        vars->radius += step;
        vars->age += step;
        make_hit_descriptor(damage, self, 0x10001, (f32)vars->damage, &g_zero_vector_l12);
        angle = 0;
        spark_dir.x = FastCos(angle) * vars->radius;
        spark_dir.y = FastSin(angle) * vars->radius;
        spark_dir.z = 0;
        FastVecAdd(&spark_dir, &spark_dir, self->position);
        angle = DEG(30);
        for (i = 11; i >= 0; i--) {
            next.x = FastCos(angle) * vars->radius;
            next.y = FastSin(angle) * vars->radius;
            next.z = 0;
            FastVecAdd(&next, &next, self->position);
            CollLine(&next, &spark_dir, 9, self, damage);
            angle = FastAddRotations(angle, DEG(30));
            qcopy(&spark_dir, &next);
        }
        if (tracked_object_is_open() && fast_vec_dist((Vec4A *)self->position, g_hud_timer_a_state_l12 + 0x10) < vars->radius)
            tracked_moby_set_state_pal(1, 0);
        if (second_tracked_object_is_open() && fast_vec_dist((Vec4A *)self->position, g_second_tracked_object + 0x10) < vars->radius)
            global_object_start_pal(1, 0);
        break;
    }
    }
}
