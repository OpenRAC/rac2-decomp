#include "common.h"
#include "moby_classes.h"
#include "pvars/spider_bot.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/vehicles.h"
#include "game/weapons.h"
#include "structs/ammo_spawn.h"

extern void UpdateWeaponAmmoPickup_jp(struct Moby *object);

extern unsigned int stub_empty_19(int);
extern int g_spherical_world;
extern unsigned char g_challenge_mode_count;

/* Spawns an ammo pickup (class 0xCDB, updated by UpdateWeaponAmmoPickup) for a weapon at a position;
   an amount of -1 takes the weapon's default, doubled while g_challenge_mode_count is set. */
char *SpawnWeaponAmmoPickup_jp(float *position, int weapon, int amount, int extra)
{
    float rotation[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    unsigned char *slots;
    WeaponRow *weapons;
    int stride;
    Moby *spawn;
    AmmoSpawnData *data;
    float spread, speed;

    stub_empty_19(weapon);
    slots = g_item_slot_to_record;
    weapons = (WeaponRow *)&g_weapon_table[0].is_weapon;
    stride = sizeof(WeaponRow);
    *(VecQuad *)velocity = 0;
    velocity[2] = math_random_angle();
    vec_copy(rotation, velocity);
    if (g_spherical_world) {
        gravity_get_up_direction(position, velocity, 1);
        rotation[1] = fast_arc_tan(velocity[2], vec_length_xy(velocity));
        rotation[2] = fast_arc_tan(velocity[0], velocity[1]);
    }
    vec_random_direction(velocity, 1.0f / 30.0f, 1.0f / 15.0f);
    vec_transform_and_set_height(g_hero.moby, velocity, velocity, 0,
                  math_random_float_range(4.0f, 8.0f) * (1.0f / 60.0f));
    spread = math_random_float_range(180.0f, 360.0f);
    speed = math_random_float_range(10.0f, 15.0f);
    spawn = cam_moby_create(g_hero.moby, 2, 0xCDB, 0, position, rotation, velocity,
                          255, spread, speed);
    if (spawn) {
        spawn->state = 1;
        *(void (**)(void *))&spawn->update = UpdateWeaponAmmoPickup_jp;
        data = spawn->pvars;
        if (amount == -1)
            data->amount = ((WeaponRow *)((char *)weapons
                + slots[stub_empty_19(weapon)] * stride))->pickup_rounds;
        else
            data->amount = amount;
        if (g_challenge_mode_count)
            data->amount *= 2;
        data->weapon = weapon;
        data->f6C = (float)extra;
        data->f70 = 16;
        if (g_spherical_world)
            data->groundZ = gravity_get_center_distance(spawn->position);
        else
            data->groundZ = spawn->position[2];
        refresh_moby_spatial_bounds(spawn);
        moby_copy_hero_light(spawn);
    }
    return spawn;
}
