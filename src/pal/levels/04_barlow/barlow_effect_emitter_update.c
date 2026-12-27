#include "common.h"
#include "pvars/gadgetron_hound.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

#include "pvars/barlow_effect_emitter.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/hero.h"

extern char *part_spawn_object_following_effect(void *, void *, unsigned int, int, int, int, int, int, float, float);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, unsigned char, void *);
extern void part_spawn_particle_burst_l03_pal(void *, void *, void *, void *, void *, int, unsigned char);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern float g_barlow_emitter_pieces_a[] SDATA(D_L04_001B1830);
extern float g_barlow_emitter_pieces_b[] SDATA(D_L04_001B1828);
extern float g_barlow_emitter_pieces_c[] SDATA(D_L04_001B1820);
extern int g_barlow_emitter_pieces_param SDATA(D_L04_001B1850);

/* Launches a burst of effects from the object: it spawns a stream, waits, then fires the main burst and removes itself (PAL). */
void barlow_effect_emitter_update_pal(Moby *object)
{
    Vec4 velocity, lower, upper, min_offset, max_offset;
    BarlowEffectEmitterVars *vars = object->pvars;
    velocity.q = 0;
    velocity.f[0] = -21.5f;
    switch (object->state) {
    case 0:
        FastVecScale(&velocity, &velocity, object->scale);
        vars->child = part_spawn_object_following_effect(&velocity, object, 0x40208080, -1, 1, -1, 0, -1,
                                                object->scale * 5250000.0f, object->scale * 15.0f);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) && !vars->unbreakable) moby_set_state(object, 2, -1);
        object->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(object, g_barlow_emitter_pieces_a, g_barlow_emitter_pieces_b, g_barlow_emitter_pieces_c, 65535, 0, g_barlow_emitter_pieces_param, 8, 65535, 255, 0);
        min_offset.q = 0;
        max_offset.q = 0;
        lower.q = 0;
        upper.q = 0;
        upper.f[0] = lower.f[0] = -15.0f;
        min_offset.f[0] = -10.0f;
        min_offset.f[2] = min_offset.f[1] = -4.0f;
        max_offset.f[0] = -3.0f;
        max_offset.f[1] = 5.0f;
        max_offset.f[2] = 4.0f;
        part_spawn_particle_burst_l03_pal(object, &lower, &upper, &min_offset, &max_offset, 45, 0);
        vec_local_offset_to_world(object, &velocity, -21.5f, 0.0f, 0.0f);
        SpawnExplosion_pal(object->position, 0, 25, 20, 20, 20, 45, 1,
                     object->scale * 5.0f, 20.0f, 1, 1, 0, 0);
        DeleteMoby(object);
        break;
    }
}

extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern float g_barlow_enemy_move_time __attribute__((sda));
extern u8 g_barlow_enemy_data_block[8] __attribute__((sda));
extern CameraSystem g_camera_l04;
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gadgetron_hound_flag_group(void *);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
/* Sets the vars record up on the first update (ground height, spawn-point height,
   tuning block, timer, home position), then runs its distance, collision and
   moby_apply_damage_to_object_pal checks on every update. */
void barlow_enemy_update_common_pal(Moby *obj)
{
    GadgetronHoundVars *vars = obj->pvars;
    Impact *hit;
    int result;

    obj->alpha = 128;
    if (obj->state == 0) {
        obj->position[2] = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        qzero_nc(obj->rot);
        if (vars->linked_moby != -1) {
            obj->position[2] = g_moby_pool_start_l04[vars->linked_moby].position[2] + 1.4f;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            obj->collision = 0;
        }
        vars->unk_320 = 0;
        vars->unk_324 = 0;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(4.0f);
        vars->info.is_living = 1;
        vars->reaction.state = 6;
        vars->reaction.behavior = 3;
        vars->reaction.small_anim = 9;
        vars->reaction.big_anim = 9;
        vars->reaction.death_anim = 10;
        vars->reaction.tumble_anim = 11;
        vars->reaction.speed = 0.120000005f;
        vars->reaction.rise_speed = 0.060000002f;
        vars->reaction.gravity = 0.0044f;
        vars->reaction.fall_gravity = 0.0044f;
        vars->reaction.drag = PAL_ACCEL(PER_SEC_SQ(2));
        vars->reaction.radius = 0.35f;
        vars->reaction.height = 0.35f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.small_top_time = 6;
        vars->reaction.small_land_time = 11;
        vars->reaction.big_top_time = 6;
        vars->reaction.big_land_time = 11;
        vars->reaction.death_top_time = 6;
        vars->reaction.death_land_time = 11;
        MoveCtl_Init(&vars->step);
        vars->step.max_step_down = 2.5f;
        vars->step.max_step_up = 2.0f;
        vars->step.steps = FloatToInt(g_barlow_enemy_move_time * 1024.0f);
        vars->step.radius = g_barlow_enemy_move_time;
        vars->step.max_speed = vars->speed_bonus * (0.020000001f);
        if (vars->hero_position[3] != 12439.4f) {
            *(VecQuad *)vars->hero_position = *(VecQuad *)obj->position;
            vars->hero_position[3] = 12439.4f;
        }
        qcopy(vars->wander.home, vars->hero_position);
        vars->wander.height = 0.5f;
        vars->jump_delay = math_random_int_range(100, 583);
        vars->timer_31C = 0;
        moby_copy_hero_light(obj);
        vars->full_scale = obj->scale;
        vars->fall_speed = vars->info.aim_height;
        vars->info.weight = 0;
        vars->look_delay = 0;
        vars->unk_200 = g_barlow_enemy_data_block;
        vars->damage = (float)vars->info.damage;
        moby_set_state(obj, 1, 0);
        if (obj->next_seq)
            anim_start_blended_pal(obj, 0, 0, 0);
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l04.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = (u8 *)moby_get_hit(obj, 0x230000, 0);
    if (hit && hit->kind == 8) {
        obj->state = 8;
        obj->command = 4;
    }
    result = moby_apply_damage_to_object_pal(obj, &vars->reaction, 0);
    if (result) {
        if (result == 5) {
            vars->reaction.spin[0] = 0.0f;
            vars->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        gadgetron_hound_flag_group(obj);
    }
    weapon_select_aim_target(obj, -1, vars->hero_position, 0, vars->unk_2F4, 10.0f);
}
