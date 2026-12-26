#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/math.h"

typedef struct {
    char pad00[0x60];
    int amount;
    char pad64[4];
    int weapon;
    float unk_6C;
    int unk_70;
    char pad74[4];
    float ground_z;
} AmmoSpawnData;
extern unsigned int stub_empty_19(int);
extern int g_ground_check_inhibit;
extern unsigned char g_extras_unlocked_flag;
extern char *cam_moby_create_pal(char *, int, int, int, void *, void *, void *, unsigned char, float, float);
extern void UpdateWeaponAmmoPickup_pal(void *);

/* Spawns an ammo pickup (class 0xCDB, updated by UpdateWeaponAmmoPickup_pal) for a weapon at a position;
   an amount of -1 takes the weapon's default, doubled while g_extras_unlocked_flag is set. */
char *SpawnWeaponAmmoPickup_pal(float *position, int weapon, int amount, int extra)
{
    float rotation[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    unsigned char *slots;
    WeaponRow *weapons;
    int stride;
    Hero *hero;
    Moby *spawn;
    AmmoSpawnData *data;
    float spread, speed;

    stub_empty_19(weapon);
    slots = g_item_slot_to_record;
    weapons = (WeaponRow *)&g_weapon_table[0].is_weapon;
    stride = sizeof(WeaponRow);
    *(VecQuad *)velocity = 0;
    velocity[2] = math_random_angle();
    *(VecQuad *)rotation = *(VecQuad *)velocity;
    if (g_ground_check_inhibit) {
        gravity_get_up_direction(position, velocity, 1);
        rotation[1] = fast_arc_tan(velocity[2], vec_length_xy(velocity));
        rotation[2] = fast_arc_tan(velocity[0], velocity[1]);
    }
    vec_random_direction(velocity, 0.040000003f, 0.080000006f);
    hero = &g_hero;
    vec_transform_and_set_height(hero->moby, velocity, velocity, 0,
                  math_random_float_range(4.0f, 8.0f) * (0.020000001f));
    spread = math_random_float_range(180.0f, 360.0f);
    speed = math_random_float_range(10.0f, 15.0f);
    spawn = cam_moby_create_pal(hero->moby, 2, 0xCDB /* moby class 3291 */, 0, position, rotation, velocity,
                          255, spread, speed);
    if (spawn) {
        spawn->state = 1;
        *(void (**)(void *))&spawn->update = UpdateWeaponAmmoPickup_pal;
        data = spawn->pvars;
        if (amount == -1)
            data->amount = ((WeaponRow *)((char *)weapons
                + slots[stub_empty_19(weapon)] * stride))->pickup_rounds;
        else
            data->amount = amount;
        if (g_extras_unlocked_flag)
            data->amount *= 2;
        data->weapon = weapon;
        data->unk_6C = (float)extra;
        data->unk_70 = 13;
        if (g_ground_check_inhibit)
            data->ground_z = gravity_get_center_distance(spawn->position);
        else
            data->ground_z = spawn->position[2];
        refresh_moby_spatial_bounds(spawn);
        moby_copy_hero_light(spawn);
    }
    return spawn;
}
