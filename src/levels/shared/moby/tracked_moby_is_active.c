#include "common.h"
#include "structs/hit_info.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/colliding_trail_projectile.h"
#include "pvars/meteor_gun.h"
#include "pvars/small_projectile.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"
#include "structs/hero.h"
#include "game/gameplay.h"

extern int g_hud_timer_a_state_l00 __attribute__((sda));

extern int g_tracked_moby_flag __attribute__((sda));

/* Returns 1 when the tracked object exists and is in one of its three active states (5 to 7). */
int tracked_moby_is_active(void)
{
    char *tracked = (char *)g_hud_timer_a_state_l00;

    if (tracked == 0)
        return 0;
    return (unsigned int)((unsigned char)tracked[0x20] - 5) < 3;
}

/* Returns the tracked object's flag value, or 0 when there is no tracked object. */
int tracked_moby_get_flag(void)
{
    if (g_hud_timer_a_state_l00 == 0)
        return 0;
    return g_tracked_moby_flag;
}

/* Writes the object's state byte (7 when arg0 is zero, 5 otherwise), lets the shared
 * updater run, then writes the caller's value in the object's slot - 10 when it is -1. */
void tracked_moby_set_state(int use_first_state, int slot_value)
{
    Moby *tracked = g_hud_timer_a_state_l00;
    int value = slot_value;
    char *vars;

    if (tracked == 0)
        return;
    vars = tracked->pvars;
    if (use_first_state != 0)
        tracked->state = 5;
    else
        tracked->state = 7;
    helper_set_active_flag();
    if (value != -1)
        *(int *)(vars + 0x20) = value;
    else
        *(int *)(vars + 0x20) = 10;
}

extern int g_level_frame_count_l00[] __attribute__((sda));

extern char *g_moby_list_head_l00[] __attribute__((sda));

extern float g_same_kind_min_distance __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad_21[0x3];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 *unk_28;
} MobyFindNearbySameKindEntry;

/* walks the object list once the shared flag is set, stopping at either tracked state and
   otherwise acting on the entries whose handle reports type 0x13 */
/* Looks for other objects of the same kind that are close to the target and passes them to a helper. */
void moby_find_nearby_same_kind(Moby *target)
{
    MobyFindNearbySameKindEntry *entry;

    if ((g_level_frame_count_l00[0] & 1) == 0)
        return;

    for (entry = g_moby_list_head_l00[0]; entry != 0; entry = entry->unk_28) {
        unsigned char state = entry->state;

        if (state == 0xFE)
            return;
        if (state == 0xFD)
            return;
        if (entry == 0 || entry->unk_24 == 0 || *(short *)(entry->unk_24 + 70) != 0x13)
            continue;
        if (fast_vec_dist((u8 *)entry + 16, target->position) < g_same_kind_min_distance)
            pickup_start_fly_if_idle(entry, target);
    }
}

/* A moby's update distance (0x30) and draw distance (0x32), as in RAC1's moby layout. */

extern int g_projectile_buffers_ready SDATA(ref_L00_003DBF50_03);
extern char *g_projectile_effect_buffer_a;
extern char *g_projectile_effect_buffer_b;
extern char *g_projectile_effect_buffer_c;
extern int weapon_throw_along_camera_arc(char *, char *);
extern float g_projectile_speed_min SDATA(ref_L00_003DBF50_13);
extern float g_projectile_speed_max SDATA(ref_L00_003DBF50_14);
extern int part_alloc_effect_slot_any(char *, float, float, float, int);

/* Spawns moby class 0xB2E at pos for parent and sets its state up (the three shared buffers
 * on first use), hands dir to the target record at g_hero + 0xBF8 when there is one,
 * and passes dir with a random spread and a random speed through vec_scale_to_length. */
/* Creates a small projectile for the parent, aimed with a little random spread. */
char *projectile_spawn_small(Moby *parent, int arg, char *pos, char *dir)
{
    float velocity[4];
    Moby *object = CreateMoby(MOBY_CLASS_COLLIDING_TRAIL_PROJECTILE);
    CollidingTrailProjectileVars *state;
    float length;

    if (object) {
        object->state = 0;
        state = object->pvars;
        object->update_dist = 255;
        object->draw_dist = 255;
        state->spin = math_random_angle();
        state->spin_speed = math_random_float_range(PER_SEC(DEG(1280)), DEG(36));
        state->save_record = parent->oclass;
        state->has_hit = 0;
        qcopy(object->position, pos);
        object->scale = math_random_float_range(0.01f, 0.0125f);
        object->flags |= MOBY_OWN_MATRIX;
        object->glow_color = 0x7f4080ff;
        state->save_index = arg;
        {
            MeteorGunVars *parentState = parent->pvars;

            if (!g_projectile_buffers_ready) {
                char *buffer = parentState->buffer;

                g_projectile_effect_buffer_a = buffer;
                buffer = mem_round_up_16(buffer + 0x100);
                g_projectile_effect_buffer_b = buffer;
                buffer = mem_round_up_16(buffer + 0x4b00);
                g_projectile_effect_buffer_c = buffer;
                mem_round_up_16(buffer + 0xa0);
                part_clear_effect_buffers();
                g_projectile_buffers_ready = 1;
            }
        }
        if (g_hero.aim_target) {
            length = FastVecLength(dir);
            if (length == 0.0f)
                length = 1.0f;
            vec_compute_object_to_target(g_hero.aim_target, pos, dir, length);
            qcopy(state, dir);
        } else {
            weapon_throw_along_camera_arc(object, state);
        }
        qcopy(velocity, dir);
        velocity[0] += math_random_float_range(-0.15f, 0.15f);
        velocity[1] += math_random_float_range(-0.15f, 0.15f);
        length = math_random_float_range(g_projectile_speed_min * (1.0f / 60.0f),
                                     g_projectile_speed_max * (1.0f / 60.0f));
        vec_scale_to_length(velocity, velocity, length * 0.5f);
        state->frames_left = 96;
        state->timer = 680;
        state->effect_slot = part_alloc_effect_slot_any(object, 1.0f, 1.0f, 1.0f, 0);
    }
    return object;
}

extern int coll_sweep_from_object(int, void *, float, int, float, float, int, int, int);
extern CollisionHit g_collision_hit_l00 NOT_SDA;
extern int g_small_projectile_particle_color __attribute__((sda));
extern Vec4 g_zero_vector_l00 MACRO_ADDR;

/* state 0: advances the object by its data's velocity; a collision deals damage and destroys it unless
   g_hit_result_l00 equals the data's type, otherwise it spawns three trail particles and grows its scale
   factor; state 1: spawns an explosion and deletes the object */
/* Per-frame update of a small flying projectile. It moves, damages what it hits, leaves a smoke trail, and explodes when it hits something. */
void small_projectile_update(Moby *object)
{
    float scale[4];
    float next[4];
    HitInfo query;
    float velocity[4];
    float zero[4];
    float pos[4];
    SmallProjectileVars *vars = object->pvars;
    float size0, size1, size2, spread;

    switch (object->state) {
    case 0:
        vars->spin = FastAddRotations(vars->spin, vars->spin_speed);
        vec_clear_128(scale);
        scale[1] = vars->spin * 0.25f;
        scale[0] = vars->spin * 0.5f;
        scale[2] = vars->spin;
        euler_rotation_basis(object->rot_rows, scale);
        FastVecAdd(next, object->position, vars);
        make_hit_descriptor(&query, vars->owner, 1, vars, vars->damage);
        query.source_class = (u16)object->oclass;
        if (CollLine(object->position, next, 0, object, &query) || coll_test_point(object->position, 0, object, 0.3f)) {
            if (g_collision_hit_l00.moby) {
                if (g_collision_hit_l00.moby != vars->owner) {
                    coll_sweep_from_object(vars->owner, object->position, 0.3f, 0x10001, vars->damage, 0, 0, 1, 0);
                    moby_set_state(object, 1, -1);
                    return;
                }
            } else {
                coll_sweep_from_object(vars->owner, object->position, 0.3f, 0x10001, vars->damage, 0, 0, 1, 0);
                moby_set_state(object, 1, -1);
                return;
            }
        }
        qcopy(object->position, next);
        FastVecScale(velocity, vars, -0.5f);
        vec_clear_128(zero);
        if (vars->platform) {
            moby_transform_point_by_attachment(object, vars->platform, object->position, pos);
            FastVecAdd(velocity, velocity, pos);
        }
        size0 = math_random_float_range(1.0f, 1.5f) * (vars->size * 210000.0f);
        spread = math_random_float_range(0.2f, 0.4f);
        part_spawn_gravity_fade(object->position, velocity, 5, g_small_projectile_particle_color, 3, 0x4f, 0, size0,
                      spread * (vars->size * 210000.0f), 0.0f, 0);
        qcopy(pos, object->position);
        pos[0] += math_random_signed_float_range(0.0f, 0.15f);
        pos[1] += math_random_signed_float_range(0.0f, 0.15f);
        pos[2] += math_random_signed_float_range(0.0f, 0.15f);
        size1 = math_random_float_range(1.0f, 1.5f) * (vars->size * 210000.0f);
        spread = math_random_float_range(0.1f, 0.3f);
        part_spawn_gravity_fade(pos, velocity, 5, g_small_projectile_particle_color, 7, 0x5f, 0, size1,
                      spread * (vars->size * 210000.0f), 0.0f, 0);
        pos[0] += math_random_signed_float_range(0.0f, 0.15f);
        pos[1] += math_random_signed_float_range(0.0f, 0.15f);
        pos[2] += math_random_signed_float_range(0.0f, 0.15f);
        size2 = math_random_float_range(1.0f, 1.5f) * (vars->size * 210000.0f);
        spread = math_random_float_range(0.2f, 0.4f);
        part_spawn_gravity_fade(pos, velocity, 5, g_small_projectile_particle_color, 12, 0x7f, 0, size2,
                      spread * (vars->size * 210000.0f), 0.0f, 0);
        if (vars->platform) {
            moby_transform_point_and_rotation_by_parent(object, vars->platform, object->position, object->rot, object->position, object->rot);
            moby_get_parent_transformed_point(object, vars->platform, vars, vars);
        }
        break;
    case 1:
        SpawnExplosionEffects(object, &g_zero_vector_l00, object->position, 0.0f, 0.0f, 10, 0, 16, 0.0f, 0.0f, 9.0f, 1.0f, -1,
                      15.0f, 0, 9, -1, 0, 0x810001);
        DeleteMoby(object);
        return;
    }
    if (vars->size < 1.0f)
        vars->size += 0.025f;
    object->scale = math_random_float_range(0.01f, 0.0125f) * vars->size;
    gfx_add_draw_callback_third(part_spawn_bursts_at_moby, object);
}
