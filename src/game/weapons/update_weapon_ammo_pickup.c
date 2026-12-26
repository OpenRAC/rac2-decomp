#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"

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


extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_item_ammo_counts[];
extern int g_game_time;
extern int g_pickup_time;
extern int g_ground_check_inhibit;

/* The weapon definition of pickup-table slot i, and the hero state. */

extern void vec_store_helper(void *);
extern void vec_clear_128(void *);
extern int cam_moby_update(void *);
extern float fast_vec_dist(void *, void *);
extern int fast_dec_word_timer(void *);
extern float math_fabs(float);
extern float vec_distance_xy(void *, void *);
extern float gravity_get_center_distance(void *);
extern unsigned int stub_empty_7(int, int);
extern void value_forward_three_args(int, int, int);
extern void moby_set_state(void *, int, int);
extern int subtract_integer_with_clamp(int);
extern int PlayMobySound(int, int, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern f32 ApproachValue(void *, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void DeleteMoby(void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_set_direction_with_complement(void *, void *, float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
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
            PickupWeapon *entry = ((PickupWeapon *)&g_weapon_table[g_item_slot_to_record[i]]);

            if (entry->mobyClass == object->oclass)
                data->weapon = i;
        }
        break;
    case 1:
        if (data->f5C == 3 && (g_game_time & 15) == (((int)object >> 8) & 15)) {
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
        if (g_ground_check_inhibit) {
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
                value_forward_three_args(count == 1 ?
                    (short)g_weapon_table[g_item_slot_to_record[item]].ammo_text_one :
                    (short)g_weapon_table[g_item_slot_to_record[item]].ammo_text_many,
                    count, -1);
            }
            moby_set_state(object, 2, -1);
            data->pull = 1.0f / 7.5f;
            vec_clear_128(data);
            if (subtract_integer_with_clamp(g_game_time - g_pickup_time) >= 11) {
                PlayMobySound(0, 0, object);
                g_pickup_time = g_game_time;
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
        ApproachValue(&data->pull, target, 0.0066666668f);
        vec_scale_to_length(move, (char *)heroPos - 0x60, data->pull);
        FastVecAdd(object->position, object->position, move);
        FastVecAdd(object->position, object->position, heroPos->platform_carry);
        speed = FastVecLength(data);
        ApproachValue(&speed, 1.0666667f, 0.0066666668f);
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
        vec_set_direction_with_complement(angle, angle, 0.087266475f);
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
