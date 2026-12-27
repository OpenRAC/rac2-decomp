#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"

/* Weapon-definition fields used by the ammo pickup (0xE0 bytes per entry). */
typedef struct {
    char pad00[0x38];
    short messageMany;
    short messageOne;
    char pad3c[2];
    short mobyClass;
    char pad40[0x4E];
    unsigned short capacity;
    char pad90[0x50];
} PickupWeapon;

/* Per-pickup data: velocity vector, target weapon and collection state. */
typedef struct {
    float velocity[4];
    char f10[0x38];
    float speedLimit;
    char pad4c[0x10];
    unsigned char f5C;
    char pad5d[3];
    int amount;
    char pad64[4];
    int weapon;
    char pad6c[8];
    float pull;
    float groundZ;
    int f7C;
} PickupData;

/* The pickup's definition: only the rate used to fade its lifetime. */
typedef struct {
    char pad00[0x24];
    float fadeRate;
} PickupDef;

/* Moby fields used by the pickup. */


extern int g_item_ammo_counts[];
extern int g_level_frame_count;
extern int g_pickup_time;
extern int g_spherical_world;

/* The weapon definition of pickup-table slot i, and the hero state. */

extern void msg_box_show_localized(int, int, int);
extern int spheres_intersect(void *, void *);


/* Award ammo on collection, then move and rotate the pickup into the hero. */
void UpdateWeaponAmmoPickup(Moby *object)
{
    float old[4], move[4], delta[4], angle[4];
    float before[4], after[4], offset[4], pivot[4], rotation[12];
    float speed, time, target;
    PickupData *data = object->pvars;
    HeroMotion *heroPos;
    int i, changed, allow, item, previous, count;

    switch (object->state) {
    case 0:
        object->state = 1;
        for (i = 0; i < 56; i++) {
            WeaponRow *entry = ((PickupWeapon *)&g_weapon_table[g_item_slot_to_record[i]]);

            if ((short)entry->ammo_model == object->oclass)
                data->weapon = i;
        }
        break;
    case 1:
        if (data->f5C == 3 && (g_level_frame_count & 15) == (((int)object >> 8) & 15)) {
            qzero(data);
            vec_store_helper(data->f10);
            data->f5C = 0;
        }

        qcopy(old, data);
        cam_moby_update(object);
        changed = 0;
        if (fast_vec_dist(old, data) > data->speedLimit * 2.0f)
            changed = 1;
        allow = 1;
        if (data->f5C || changed) {
            if (fast_dec_word_timer(&data->f7C)) {
                if (math_fabs(object->position[2] - g_hero.motion.pos[2]) > g_hero.reach_height ||
                    vec_distance_xy(object->position, g_hero.motion.pos) > g_hero.reach_distance)
                    allow = 0;
            }
        } else {
            allow = 0;
            if (math_fabs(object->position[2] - g_hero.motion.pos[2]) < g_hero.reach_height &&
                vec_distance_xy(object->position, g_hero.motion.pos) < g_hero.reach_distance)
                data->f7C = 3;
        }
        if (g_item_ammo_counts[data->weapon] >= g_weapon_table[g_item_slot_to_record[data->weapon]].max_ammo)
            allow = 0;
        if (g_spherical_world) {
            if (gravity_get_center_distance(object->position) < data->groundZ - 2.0f)
                goto permit;
        } else if (object->position[2] < data->groundZ - 2.0f) {
            goto permit;
        }
        if (g_hero.quick_drops) {
        permit:
            allow = 1;
        }
        if (!g_hero.health.hp)
            allow = 0;
        if (allow) {
            item = data->weapon;
            previous = g_item_ammo_counts[item];
            stub_empty_7(item, data->amount);
            if (g_item_ammo_counts[item] > previous) {
                count = g_item_ammo_counts[item] - previous;
                msg_box_show_localized(count == 1 ?
                    (short)g_weapon_table[g_item_slot_to_record[item]].ammo_text_one :
                    (short)g_weapon_table[g_item_slot_to_record[item]].ammo_text_many,
                    count, -1);
            }
            moby_set_state(object, 2, -1);
            data->pull = 1.0f / 7.5f;
            vec_clear_128(data);
            if (subtract_integer_with_clamp(g_level_frame_count - g_pickup_time) >= 11) {
                PlayMobySound(0, 0, object);
                g_pickup_time = g_level_frame_count;
            }
        }
        break;
    case 2:
        /* The hero's basis vectors lie at fixed offsets around its position. */
        heroPos = &g_hero.motion;
        FastVecSub(old, object->position, heroPos);
        matrix_mul_vec3(old, old, (char *)heroPos - 0x40);
        target = 8.0f;
        if (old[2] > 0.0f)
            target = 0.0f;
        ApproachValue(&data->pull, target, 0.006666667f);
        vec_scale_to_length(move, (char *)heroPos - 0x60, data->pull);
        FastVecAdd(object->position, object->position, move);
        FastVecAdd(object->position, object->position, heroPos->platform_carry);
        speed = FastVecLength(data);
        ApproachValue(&speed, PER_SEC(64), 0.006666667f);
        FastVecSub(delta, heroPos->body_center, object->position);
        time = FastVecLength(delta) / speed;
        if (time < 30.0f)
            ApproachValue(&object->scale, 0.0f, ((PickupDef *)object->pclass)->fadeRate * (1.0f / 30.0f));
        if (object->scale == 0.0f || time <= 1.0f) {
            DeleteMoby(object);
            return;
        }
        vec_scale_to_length(data, delta, speed);
        FastVecAdd(object->position, object->position, data);
        FastVecCross(angle, (char *)heroPos - 0x60, data);
        vec_set_direction_with_complement(angle, angle, DEG(5));
        *(VecQuad *)pivot = 0;
        pivot[2] = 0.3f;
        matrix_mul_vec3(before, pivot, object->rot_rows[0]);
        quaternion_to_rotation_basis(angle, rotation);
        multiply_matrix3x3(object->rot_rows[0], rotation, object->rot_rows[0]);
        matrix_mul_vec3(after, pivot, object->rot_rows[0]);
        FastVecSub(offset, after, before);
        FastVecSub(object->position, object->position, offset);
        break;
    }

    if (object->state == 1 && spheres_intersect(object, g_hero.moby)) {
        if (object->alpha > 36)
            object->alpha -= 4;
        else
            object->alpha = 36;
    } else {
        if (object->alpha < 124)
            object->alpha += 4;
        else
            object->alpha = 128;
    }
    if ((signed char)object->alpha >= 0)
        object->flags |= 0x2000;
    else
        object->flags &= 0xDFFF;
}
