#include "names.h"
/* trail_spawn_group_burst_pal, the PAL copy of trail_spawn_group_burst: the same C, where expr 0.033333335f becomes 0.040000003f; expr 0.016666668f becomes 0.020000001f. */
/* trail_store_sample: store a fresh trail sample in the source's slot (flags in config/cflags.txt). */
#include "common.h"
#include "structs/camera.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"
#include "globals/burst_effect_a.h"

extern u8 g_item_slot_to_record[] __attribute__((nosda));
extern WeaponRow g_weapon_table_l00[] __attribute__((nosda));
extern char g_nearby_mobys_l00[] __attribute__((nosda));
extern CameraSystem g_camera_l00 __attribute__((nosda));
extern BurstEffectA g_burst_effect_a __attribute__((nosda));
extern BurstEffectA g_burst_effect_b __attribute__((nosda));

extern int coll_process_hit(void *, int, int, int, float);
extern char *part_spawn_firework_spark(void *, void *, int, int, float, int, int, float, int, int);
extern char *part_create_explosion(int, void *, void *, int, unsigned char, unsigned char,
                               unsigned char, unsigned char, float);

/* Fires a blast at a point: damages and knocks back nearby things, then spawns sparks and layered explosions (PAL: 50 Hz speeds). */
void trail_spawn_group_burst_pal(float x, float y, float z)
{
    Vec4f position, velocity;
    Vec4f delta;
    BurstEffectA colors_a, colors_b;
    int flash_red, flash_green, flash_blue, tint_red, tint_green, tint_blue;
    /* The initial value only changes gcse's table size, which orders the three
       RGB pointer spills as retail has them; flow deletes the store. */
    int total = 0, spark_color, spark_end_color, spark_life, t1;
    float distance, fade, speed, one;

    *(VecQuad *)&position = 0;
    position.x = x;
    position.y = y;
    position.z = z;
    total = coll_process_hit(&position, 16, (int)g_hero.moby, 0, 3.0f);
    one = 1.0f;
    moby_queue_knockback_for_nodes((int)g_hero.moby, &position, g_nearby_mobys_l00, total, 0, 0x830000, 2, 1, 8.0f, one, one);
    *(VecQuad *)&velocity = 0;
    velocity.z = 0.040000003f;
    FastVecSub(&delta, g_camera_l00.pos, &position);
    distance = FastVecLength(&delta);
    total = distance < 6.0f ? FloatToInt(distance) + 1 : 4;
    fade = 0.0f;
    if (distance < 7.0f)
        fade = 7.0f - distance;
    {
        int count;
        for (count = 0; count < total; count++) {
            speed = math_random_float_range(8.0f, 10.0f) * (0.020000001f);
            speed -= fade * (0.020000001f);
            colors_a = g_burst_effect_a;
            colors_b = g_burst_effect_b;
            {
                int choice = math_random_int_below(6);
                WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_FIREBOOTS]].is_weapon;
                spark_color = gfx_swap_packed_color_channels(colors_a.colors[choice], entry->level != 0);
                choice = math_random_int_below(6);
                entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_FIREBOOTS]].is_weapon;
                spark_end_color = gfx_swap_packed_color_channels(colors_b.colors[choice], entry->level != 0);
            }
            spark_life = math_random_int_range(12, 17);
            t1 = math_random_int_range(21, 25);
            part_spawn_firework_spark(&position, &velocity, spark_color, spark_end_color, 400000.0f, spark_life, t1, speed, 0, 0);
        }
    }
    if (distance > 9.0f) {
        part_create_explosion((int)g_hero.moby, &position, &velocity, 12, 127, 127, 127, 32, one * 4.0f);
        tint_red = 127;
        tint_green = 32;
        tint_blue = 0;
        swap_color_channel_words(&tint_red, &tint_green, &tint_blue, g_weapon_table_l00[g_item_slot_to_record[ITEM_FIREBOOTS]].level != 0);
        part_create_explosion((int)g_hero.moby, &position, &velocity, 20, tint_red, tint_green, tint_blue, 32, one * 4.0f);
    }
    flash_red = 127;
    flash_green = 63;
    flash_blue = 0;
    swap_color_channel_words(&flash_red, &flash_green, &flash_blue, g_weapon_table_l00[g_item_slot_to_record[ITEM_FIREBOOTS]].level != 0);
    part_create_explosion((int)g_hero.moby, &position, &velocity, 17, flash_red, flash_green, flash_blue, 48, one * 4.0f);
    flash_red = 96;
    flash_green = 16;
    flash_blue = 0;
    swap_color_channel_words(&flash_red, &flash_green, &flash_blue, g_weapon_table_l00[g_item_slot_to_record[ITEM_FIREBOOTS]].level != 0);
    part_create_explosion((int)g_hero.moby, &position, &velocity, 22, flash_red, flash_green, flash_blue, 64, one * 3.5f);
    flash_red = 32;
    flash_green = 0;
    flash_blue = 0;
    swap_color_channel_words(&flash_red, &flash_green, &flash_blue, g_weapon_table_l00[g_item_slot_to_record[ITEM_FIREBOOTS]].level != 0);
    part_create_explosion((int)g_hero.moby, &position, &velocity, 24, flash_red, flash_green, flash_blue, 32, one * 3.0f);
}
