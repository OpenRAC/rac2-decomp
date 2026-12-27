#include "common.h"
#include "enums/item_id.h"
#include "units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
/* hero_update_item_glow (shared, 27 places): hero weapon-glow update, a switch on hero+0x1248 over 17 weapon ids.
 * One function (one prologue, one jr $ra); jump table jtbl_0029FEF0.
 * part_spawn_object_following_effect takes its two floats as the 4th and 7th parameters (EABI gives floats their own
 * registers, so the integer registers are unchanged): the argument moves are emitted in parameter order,
 * which is what puts case 42's first `mov.s $f12` / `mov.s $f13` among the integer moves.
 * Spellings that mattered: `ph = &hero->f124C` hoisted before the switch; one block-local `f32 t` per arm;
 * `m = M; if (alpha < m) m = alpha;` in its own block per arm; case 30 armed writes the whole outer statement
 * in each 22B8 arm so the arms cross-jump; case 18 builds the colour in a fresh temp over separate statements.
 */
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"

#define F(b, T, o) (((struct { u8 pad[o]; T v; } *)(b))->v)
#define HERO(T, o) F(((u8 *)&g_hero), T, o)
#define NULL (0)


extern void hero_queue_glow_point(void *, int, float, float);
extern void *part_spawn_object_following_effect(void *, void *, int, float, int, int, float, int, int, int);

#define CAP(a, m) ((a) < (m) ? (a) : (m))

/* Makes the equipped item glow and pulse in the hero's hand. Each item type has its own colors, speed and sparkle spots. */
void hero_update_item_glow(void)
{
    Moby *moby;
    s32 max_alpha;
    f32 *phase;
    f32 glow_pos[4] __attribute__((aligned(16)));
    f32 glow_pos2[4] __attribute__((aligned(16)));

    moby = HERO(u8 *, 0x1220);
    if (moby == NULL) {
        return;
    }
    if (HERO(s32, 0x2294) == 0x61) {
        return;
    }
    if (!((moby->flags ^ 1) & 1)) {
        return;
    }
    if (HERO(s32, 0x1240) < 0x17) {
        return;
    }
    max_alpha = HERO(s32, 0x1240) - 0xF;
    if (max_alpha > 0x40) {
        max_alpha = 0x40;
    }
    if (max_alpha < 0) {
        max_alpha = 0;
    }
    max_alpha = (max_alpha << 24) | 0xFFFFFF;
    phase = &HERO(f32, 0x124C);

    switch (HERO(s32, 0x1248)) {
    case 18: {
        f32 wave;
        s32 red, green, blue, color;
        f32 rate = PER_SEC(DEG(130));
        if (HERO(u8, 0x22B8) != 0) {
            rate = PER_SEC(DEG(420));
        }
        wave = FastAddRotations(*phase, rate);
        *phase = wave;
        if (HERO(u8, 0x22B8) != 0) {
            red = FloatToInt(FastSin(wave) * 30.0f) + 0x32;
            green = FloatToInt(FastSin(wave) * 30.0f) + 0x32;
            blue = FloatToInt(FastSin(wave) * 90.0f) + 0xAA;
        } else {
            red = FloatToInt(FastSin(wave) * 70.0f) + 0x64;
            green = FloatToInt(FastSin(wave) * 40.0f) + 0x46;
            blue = FloatToInt(FastSin(wave) * 40.0f) + 0x46;
        }
        color = (blue << 16) | 0x80000000;
        color |= green << 8;
        moby->glow_color = FastTweenColor(moby->glow_color, color | red, 0.15f);
        break;
    }
    case 14: {
        f32 wave;
        s32 color;
        wave = FastAddRotations(*phase, DEG_PER_SEC(270));
        *phase = wave;
        color = 0x2814D214;
        if (wave > 0.0f && wave < DEG(120)) {
            color = 0x281414D2;
        }
        moby->glow_color = FastTweenColor(moby->glow_color, color, 0.05f);
        moby_transform_joint_to_world(moby, 0, glow_pos);
        hero_queue_glow_point(glow_pos, moby->glow_color, 0.1f, 0.03f);
        break;
    }
    case 42:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF204090, 0xFF804040, FastSin(wave) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[2] = 0.1263f;
            glow_pos[0] = 0.423f;
            glow_pos[1] = -0.0555f;
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & 0x40FFFFFF, 57750.0f, -1, 1, 0.15f, 2, 0, -1);
            *(VecQuad *)glow_pos2 = 0;
            glow_pos2[0] = 0.423f;
            glow_pos2[1] = -0.0555f;
            glow_pos2[2] = -0.1263f;
            part_spawn_object_following_effect(glow_pos2, moby, moby->glow_color & 0x40FFFFFF, 57750.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            f32 wave;
            wave = FastAddRotations(*phase, PER_SEC(DEG(180)));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.333f;
            glow_pos[1] = -0.05f;
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & 0x35FFFFFF, 73500.0f, -1, 1, 0.15f, 2, 0, -1);
        }
        break;
    case 30:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_LANCER]].level != 0)) {
            if (HERO(u8, 0x22B8) != 0) {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(700));
                *phase = wave;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0040FF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f), 0.15f);
            } else {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(140));
                *phase = wave;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0040AA, 0xFF104046, FastSin(wave) * 0.5f + 0.5f), 0.15f);
            }
            moby->glow_color = FastTweenColor(0xFF0020FF, 0xFF104080, FastSin(*phase) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = -0.059f;
            glow_pos[1] = -0.516f;
            {
                s32 alpha_mask = 0x40FFFFFF;
                if (max_alpha < alpha_mask) {
                    alpha_mask = max_alpha;
                }
                part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 77700.0f, -1, 1, 0.2f, 2, 0, -1);
            }
        } else {
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.195f;
            glow_pos[1] = -0.317f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(400));
                *phase = wave;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0040FF, 0xFF10BEBE, FastSin(wave) * 0.5f + 0.5f), 0.22f);
                {
                    s32 alpha_mask = 0x32FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 50400.0f, -1, 1, 0.15f, 2, 0, -1);
                }
            } else {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(140));
                *phase = wave;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0028C8, 0xFF10B4B4, FastSin(wave) * 0.5f + 0.5f), 0.15f);
                {
                    s32 alpha_mask = 0x38FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 50400.0f, -1, 1, 0.15f, 2, 0, -1);
                }
            }
        }
        break;
    case 29:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_LAVA_GUN]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = -0.07f;
            glow_pos[1] = -0.67f;
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & 0x30FFFFFF, 99750.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.06f;
            glow_pos[1] = -0.509f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(370));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x28FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 57750.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(200));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x30FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 73500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 16:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_SHEEPINATOR]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF00BFFF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.16f;
            glow_pos[1] = -0.41f;
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & 0x30FFFFFF, 105000.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.16f;
            glow_pos[1] = -0.41f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(370));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFF00BFEF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x28FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(200));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFF00BFEF, 0xFF104080, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x30FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 22:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFFFF20BF, 0xFFFF2070, FastSin(wave) * 0.5f + 0.5f);
        } else {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(200));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFFFF20FF, 0xFFFF2090, FastSin(wave) * 0.5f + 0.5f);
        }
        break;
    case 24:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_SEEKER_GUN]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, PER_SEC(DEG(160)));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = -0.158f;
            glow_pos[1] = -0.194f;
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & 0x30FFFFFF, 109199.99f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = -0.158f;
            glow_pos[1] = -0.194f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(370));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFFFF2050, 0xFFFF2080, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x28FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 98700.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(200));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFFFF2050, 0xFFFF2080, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x30FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 98700.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 25:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_HOVERBOMB_GUN]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, PER_SEC(DEG(160)));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFDFDFDF, FastSin(wave) * 0.5f + 0.5f);
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.05f;
            glow_pos[1] = -0.35f;
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & 0x15FFFFFF, 102900.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)glow_pos = 0;
            glow_pos[0] = 0.05f;
            glow_pos[1] = -0.45f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(370));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFDFDFDF, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x20FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 wave;
                wave = FastAddRotations(*phase, DEG_PER_SEC(220));
                *phase = wave;
                moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFDFDFDF, FastSin(wave) * 0.5f + 0.5f);
                {
                    s32 alpha_mask = 0x30FFFFFF;
                    if (max_alpha < alpha_mask) {
                        alpha_mask = max_alpha;
                    }
                    part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 26:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_BLITZ_GUN]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(150));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFFDFDFDF, 0xFF20205F, FastSin(wave) * 0.5f + 0.5f);
        } else {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(200));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFFDFDFDF, 0xFF20205F, FastSin(wave) * 0.5f + 0.5f);
        }
        break;
    case 27:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF20205F, 0xFFDFDFDF, FastSin(wave) * 0.5f + 0.5f);
        }
        break;
    case 28:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_PLASMA_COIL]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF202020, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
        } else {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(200));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF202020, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
        }
        break;
    case 32:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
        } else {
            f32 wave;
            wave = FastAddRotations(*phase, PER_SEC(DEG(170)));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
        }
        break;
    case 41:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_MINITURRET_GLOVE]].level != 0)) {
            f32 wave;
            wave = FastAddRotations(*phase, DEG_PER_SEC(140));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
        } else {
            f32 wave;
            wave = FastAddRotations(*phase, PER_SEC(DEG(170)));
            *phase = wave;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(wave) * 0.5f + 0.5f);
        }
        break;
    case 23:
        if ((g_weapon_table_l00[g_item_slot_to_record[ITEM_PULSE_RIFLE]].level != 0)) {
            moby_transform_joint_to_world(moby, 1, glow_pos);
            hero_queue_glow_point(glow_pos, 0x7F1010FF, 0.14f, 0.03f);
            *(VecQuad *)glow_pos2 = 0;
            glow_pos2[0] = 0.399f;
            glow_pos2[1] = 0.035f;
            part_spawn_object_following_effect(glow_pos2, moby, 0x7F1010FF, 42000.0f, -1, 1, 0.0f, 2, 0, -1);
        } else {
            moby_transform_joint_to_world(moby, 2, glow_pos);
            hero_queue_glow_point(glow_pos, 0x3500FF10, 0.1f, 0.03f);
            moby_transform_joint_to_world(moby, 3, glow_pos);
            hero_queue_glow_point(glow_pos, 0x3500FF10, 0.1f, 0.03f);
        }
        break;
    case 43: {
        f32 wave;
        *(VecQuad *)glow_pos = 0;
        glow_pos[0] = -0.1245f;
        glow_pos[1] = -0.8f;
        wave = FastAddRotations(*phase, DEG_PER_SEC(220));
        *phase = wave;
        moby->glow_color = FastTweenColor(0xFF9F4F7F, 0xFFDFDFDF, FastSin(wave) * 0.5f + 0.5f);
        {
            s32 alpha_mask = 0x20FFFFFF;
            if (max_alpha < alpha_mask) {
                alpha_mask = max_alpha;
            }
            part_spawn_object_following_effect(glow_pos, moby, moby->glow_color & alpha_mask, 76650.0f, -1, 1, 0.1f, 2, 0, -1);
        }
        moby_transform_joint_to_world(moby, 0, glow_pos2);
        hero_queue_glow_point(glow_pos2, 0x421010FF, 0.031f, 0.03f);
        break;
    }
    case 44: {
        f32 wave;
        wave = FastAddRotations(*phase, DEG_PER_SEC(110));
        *phase = wave;
        moby->glow_color = FastTweenColor(0xFFDF6060, 0xFFDFBFBF, FastSin(wave) * 0.5f + 0.5f);
        break;
    }
    }
}
