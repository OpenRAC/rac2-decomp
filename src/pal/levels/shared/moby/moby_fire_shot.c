#include "common.h"
#include "pal_units.h"
#include "pvars/hoverbomb_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"

/* moby_fire_shot_pal, the PAL copy of moby_fire_shot: the same C, where rename part_spawn_spark_shower_l00 becomes part_spawn_spark_shower_l00_pal; rename SpawnProjectile becomes SpawnProjectile_pal. */

/* Reads the small counter in the shared data area and reports whether it equals two. */
/* Clears one word of each of the thirty 0xA0-byte records that start at g_spark_slot_records,
   then one word of each of the sixteen 0xB0-byte records at g_orbit_spark_records, walking down
   from the last record of each table, and finally the shared flag word. */
/* Clears the shared flag word this file's small-data area holds at 0x1AFF98. */
/* Gate followed by a fixed sequence of four bound helpers on the state record at offset 0x68. */


/* A float in the boot's small data: the sda attribute and this unit's -G8 make the
   reference to it $gp-relative, the way retail has it. */
extern float g_moby_fire_shot_extra __attribute__((sda));


extern void part_spawn_spark_shower_l00_pal(char *moby, char *muzzle_pos, void *a2);


extern void *SpawnProjectile_pal(char *moby, void *muzzle_pos, char *a2, int a3, float f12, float f13, float extra);

/* Scales a direction by the current class record's speed (per frame at 60 Hz), negated from the
   object's own vector in player state 1, re-reads the record's second value, applies the
   optional mode adjustment, then spawns through SpawnProjectile_pal and links the result back to
   the object. The two record lookups use separate locals: one reused pointer becomes a global
   pseudo and loses the first lookup's tie to the multiply's register. */
void moby_fire_shot_pal(Moby *moby, char *shot)
{
    char velocity[16];
    HoverbombGunVars *vars = moby->pvars;
    char *class_record;
    char *class_record2;
    float speed;
    float second_value;
    float value;
    float extra;
    int mode;
    void *new_moby;

    class_record = (char *)&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_HOVERBOMB_GUN]].is_weapon;
    value = *(float *)(class_record + 0x50);
    speed = value * PAL_SPEED(PER_SEC(1));
    mode = g_hero.item_near_wall;
    if (mode == 1)
        vec_scale_to_length(velocity, moby->rot_rows[1], -speed);
    else
        vec_scale_to_length(velocity, g_hero.facing, speed);

    class_record2 = (char *)&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_HOVERBOMB_GUN]].is_weapon;
    second_value = *(float *)(class_record2 + 0x70);
    part_spawn_spark_shower_l00_pal(moby, shot, velocity);

    mode = (int)g_hero.aim_target;
    if (mode != 0)
        vec_compute_object_to_target(mode, shot, velocity, speed);

    value = FastVecLength(velocity);
    extra = g_moby_fire_shot_extra;
    new_moby = SpawnProjectile_pal(shot, velocity, moby, 0, value, second_value, extra);
    vars->shot = (int)new_moby;
    if (new_moby != 0) {
        *(int *)((char *)new_moby + 0xB8) = (int)moby;
    }
}
