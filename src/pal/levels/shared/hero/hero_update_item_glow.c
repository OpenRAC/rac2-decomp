#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "vector_math.h"
/* hero_update_item_glow_pal, the PAL copy of hero_update_item_glow: the same C at 50 Hz, where the phase rates and the
 * case 14 and case 30 blend factors scale by 6/5 and the fade-in moves from 0x17, -0xF to 0x13, -0xC.  Case 30's
 * disarmed blend no longer equals its 0.15f draw scale, so that constant is no longer shared: the 4 extra bytes. */
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"

#define F(b, T, o) (((struct { u8 pad[o]; T v; } *)(b))->v)
#define HERO(T, o) F(((u8 *)&g_hero), T, o)
#define NULL ((void *)0)


extern void hero_queue_glow_point(void *, int, float, float);
extern void *part_spawn_object_following_effect(void *, void *, int, float, int, int, float, int, int, int);

#define CAP(a, m) ((a) < (m) ? (a) : (m))

/* Makes the equipped item glow and pulse in the hero's hand. Each item type has its own colors, speed and sparkle spots (PAL). */
void hero_update_item_glow_pal(void)
{
    Moby *moby;
    s32 alpha;
    f32 *ph;
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));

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
    if (HERO(s32, 0x1240) < 0x13) {
        return;
    }
    alpha = HERO(s32, 0x1240) - 0xC;
    if (alpha > 0x40) {
        alpha = 0x40;
    }
    if (alpha < 0) {
        alpha = 0;
    }
    alpha = (alpha << 24) | 0xFFFFFF;
    ph = &HERO(f32, 0x124C);

    switch (HERO(s32, 0x1248)) {
    case 18: {
        f32 t;
        s32 r, g, b, c;
        f32 rate = PAL_SPEED(PER_SEC(DEG(130)));
        if (HERO(u8, 0x22B8) != 0) {
            rate = 0.14660768f;
        }
        t = FastAddRotations(*ph, rate);
        *ph = t;
        if (HERO(u8, 0x22B8) != 0) {
            r = FloatToInt(FastSin(t) * 30.0f) + 0x32;
            g = FloatToInt(FastSin(t) * 30.0f) + 0x32;
            b = FloatToInt(FastSin(t) * 90.0f) + 0xAA;
        } else {
            r = FloatToInt(FastSin(t) * 70.0f) + 0x64;
            g = FloatToInt(FastSin(t) * 40.0f) + 0x46;
            b = FloatToInt(FastSin(t) * 40.0f) + 0x46;
        }
        c = (b << 16) | 0x80000000;
        c |= g << 8;
        moby->glow_color = FastTweenColor(moby->glow_color, c | r, 0.15f);
        break;
    }
    case 14: {
        f32 t;
        s32 c;
        t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(270)));
        *ph = t;
        c = 0x2814D214;
        if (t > 0.0f && t < DEG(120)) {
            c = 0x281414D2;
        }
        moby->glow_color = FastTweenColor(moby->glow_color, c, PAL_SPEED(0.05f));
        moby_transform_joint_to_world(moby, 0, v);
        hero_queue_glow_point(v, moby->glow_color, 0.1f, 0.03f);
        break;
    }
    case 42:
        if ((g_weapon_l00_table[g_item_slot_to_record[42]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF204090, 0xFF804040, FastSin(t) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[2] = 0.1263f;
            v[0] = 0.423f;
            v[1] = -0.0555f;
            part_spawn_object_following_effect(v, moby, moby->glow_color & 0x40FFFFFF, 57750.0f, -1, 1, 0.15f, 2, 0, -1);
            *(VecQuad *)w = 0;
            w[0] = 0.423f;
            w[1] = -0.0555f;
            w[2] = -0.1263f;
            part_spawn_object_following_effect(w, moby, moby->glow_color & 0x40FFFFFF, 57750.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            f32 t;
            t = FastAddRotations(*ph, PAL_SPEED(PER_SEC(DEG(180))));
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[0] = 0.333f;
            v[1] = -0.05f;
            part_spawn_object_following_effect(v, moby, moby->glow_color & 0x35FFFFFF, 73500.0f, -1, 1, 0.15f, 2, 0, -1);
        }
        break;
    case 30:
        if ((g_weapon_l00_table[g_item_slot_to_record[30]].level != 0)) {
            if (HERO(u8, 0x22B8) != 0) {
                f32 t;
                t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(700)));
                *ph = t;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0040FF, 0xFF104080, FastSin(t) * 0.5f + 0.5f), 0.18f);
            } else {
                f32 t;
                t = FastAddRotations(*ph, 0.048869226f);
                *ph = t;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0040AA, 0xFF104046, FastSin(t) * 0.5f + 0.5f), 0.18f);
            }
            moby->glow_color = FastTweenColor(0xFF0020FF, 0xFF104080, FastSin(*ph) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[0] = -0.059f;
            v[1] = -0.516f;
            {
                s32 m = 0x40FFFFFF;
                if (alpha < m) {
                    m = alpha;
                }
                part_spawn_object_following_effect(v, moby, moby->glow_color & m, 77700.0f, -1, 1, 0.2f, 2, 0, -1);
            }
        } else {
            *(VecQuad *)v = 0;
            v[0] = 0.195f;
            v[1] = -0.317f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 t;
                t = FastAddRotations(*ph, 0.13962635f);
                *ph = t;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0040FF, 0xFF10BEBE, FastSin(t) * 0.5f + 0.5f), 0.264f);
                {
                    s32 m = 0x32FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 50400.0f, -1, 1, 0.15f, 2, 0, -1);
                }
            } else {
                f32 t;
                t = FastAddRotations(*ph, 0.048869226f);
                *ph = t;
                moby->glow_color = FastTweenColor(moby->glow_color, FastTweenColor(0xFF0028C8, 0xFF10B4B4, FastSin(t) * 0.5f + 0.5f), 0.18f);
                {
                    s32 m = 0x38FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 50400.0f, -1, 1, 0.15f, 2, 0, -1);
                }
            }
        }
        break;
    case 29:
        if ((g_weapon_l00_table[g_item_slot_to_record[29]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[0] = -0.07f;
            v[1] = -0.67f;
            part_spawn_object_following_effect(v, moby, moby->glow_color & 0x30FFFFFF, 99750.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)v = 0;
            v[0] = 0.06f;
            v[1] = -0.509f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 t;
                t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(370)));
                *ph = t;
                moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x28FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 57750.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 t;
                t = FastAddRotations(*ph, 0.06981318f);
                *ph = t;
                moby->glow_color = FastTweenColor(0xFF00FFFF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x30FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 73500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 16:
        if ((g_weapon_l00_table[g_item_slot_to_record[16]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF00BFFF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[0] = 0.16f;
            v[1] = -0.41f;
            part_spawn_object_following_effect(v, moby, moby->glow_color & 0x30FFFFFF, 105000.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)v = 0;
            v[0] = 0.16f;
            v[1] = -0.41f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 t;
                t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(370)));
                *ph = t;
                moby->glow_color = FastTweenColor(0xFF00BFEF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x28FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 t;
                t = FastAddRotations(*ph, 0.06981318f);
                *ph = t;
                moby->glow_color = FastTweenColor(0xFF00BFEF, 0xFF104080, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x30FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 22:
        if ((g_weapon_l00_table[g_item_slot_to_record[22]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFFFF20BF, 0xFFFF2070, FastSin(t) * 0.5f + 0.5f);
        } else {
            f32 t;
            t = FastAddRotations(*ph, 0.06981318f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFFFF20FF, 0xFFFF2090, FastSin(t) * 0.5f + 0.5f);
        }
        break;
    case 24:
        if ((g_weapon_l00_table[g_item_slot_to_record[24]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.055850547f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[0] = -0.158f;
            v[1] = -0.194f;
            part_spawn_object_following_effect(v, moby, moby->glow_color & 0x30FFFFFF, 109199.99f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)v = 0;
            v[0] = -0.158f;
            v[1] = -0.194f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 t;
                t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(370)));
                *ph = t;
                moby->glow_color = FastTweenColor(0xFFFF2050, 0xFFFF2080, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x28FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 98700.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 t;
                t = FastAddRotations(*ph, 0.06981318f);
                *ph = t;
                moby->glow_color = FastTweenColor(0xFFFF2050, 0xFFFF2080, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x30FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 98700.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 25:
        if ((g_weapon_l00_table[g_item_slot_to_record[25]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.055850547f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFDFDFDF, FastSin(t) * 0.5f + 0.5f);
            *(VecQuad *)v = 0;
            v[0] = 0.05f;
            v[1] = -0.35f;
            part_spawn_object_following_effect(v, moby, moby->glow_color & 0x15FFFFFF, 102900.0f, -1, 1, 0.15f, 2, 0, -1);
        } else {
            *(VecQuad *)v = 0;
            v[0] = 0.05f;
            v[1] = -0.45f;
            if (HERO(u8, 0x22B8) != 0) {
                f32 t;
                t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(370)));
                *ph = t;
                moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFDFDFDF, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x20FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            } else {
                f32 t;
                t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(220)));
                *ph = t;
                moby->glow_color = FastTweenColor(0xFF5F5F5F, 0xFFDFDFDF, FastSin(t) * 0.5f + 0.5f);
                {
                    s32 m = 0x30FFFFFF;
                    if (alpha < m) {
                        m = alpha;
                    }
                    part_spawn_object_following_effect(v, moby, moby->glow_color & m, 94500.0f, -1, 1, 0.1f, 2, 0, -1);
                }
            }
        }
        break;
    case 26:
        if ((g_weapon_l00_table[g_item_slot_to_record[26]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, PER_SEC(DEG(180)));
            *ph = t;
            moby->glow_color = FastTweenColor(0xFFDFDFDF, 0xFF20205F, FastSin(t) * 0.5f + 0.5f);
        } else {
            f32 t;
            t = FastAddRotations(*ph, 0.06981318f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFFDFDFDF, 0xFF20205F, FastSin(t) * 0.5f + 0.5f);
        }
        break;
    case 27:
        if ((g_weapon_l00_table[g_item_slot_to_record[27]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF20205F, 0xFFDFDFDF, FastSin(t) * 0.5f + 0.5f);
        }
        break;
    case 28:
        if ((g_weapon_l00_table[g_item_slot_to_record[28]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF202020, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
        } else {
            f32 t;
            t = FastAddRotations(*ph, 0.06981318f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF202020, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
        }
        break;
    case 32:
        if ((g_weapon_l00_table[g_item_slot_to_record[32]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
        } else {
            f32 t;
            t = FastAddRotations(*ph, PAL_SPEED(PER_SEC(DEG(170))));
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
        }
        break;
    case 41:
        if ((g_weapon_l00_table[g_item_slot_to_record[41]].level != 0)) {
            f32 t;
            t = FastAddRotations(*ph, 0.048869226f);
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
        } else {
            f32 t;
            t = FastAddRotations(*ph, PAL_SPEED(PER_SEC(DEG(170))));
            *ph = t;
            moby->glow_color = FastTweenColor(0xFF505050, 0xFFEFEFEF, FastSin(t) * 0.5f + 0.5f);
        }
        break;
    case 23:
        if ((g_weapon_l00_table[g_item_slot_to_record[23]].level != 0)) {
            moby_transform_joint_to_world(moby, 1, v);
            hero_queue_glow_point(v, 0x7F1010FF, 0.14f, 0.03f);
            *(VecQuad *)w = 0;
            w[0] = 0.399f;
            w[1] = 0.035f;
            part_spawn_object_following_effect(w, moby, 0x7F1010FF, 42000.0f, -1, 1, 0.0f, 2, 0, -1);
        } else {
            moby_transform_joint_to_world(moby, 2, v);
            hero_queue_glow_point(v, 0x3500FF10, 0.1f, 0.03f);
            moby_transform_joint_to_world(moby, 3, v);
            hero_queue_glow_point(v, 0x3500FF10, 0.1f, 0.03f);
        }
        break;
    case 43: {
        f32 t;
        *(VecQuad *)v = 0;
        v[0] = -0.1245f;
        v[1] = -0.8f;
        t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(220)));
        *ph = t;
        moby->glow_color = FastTweenColor(0xFF9F4F7F, 0xFFDFDFDF, FastSin(t) * 0.5f + 0.5f);
        {
            s32 m = 0x20FFFFFF;
            if (alpha < m) {
                m = alpha;
            }
            part_spawn_object_following_effect(v, moby, moby->glow_color & m, 76650.0f, -1, 1, 0.1f, 2, 0, -1);
        }
        moby_transform_joint_to_world(moby, 0, w);
        hero_queue_glow_point(w, 0x421010FF, 0.031f, 0.03f);
        break;
    }
    case 44: {
        f32 t;
        t = FastAddRotations(*ph, PAL_SPEED(DEG_PER_SEC(110)));
        *ph = t;
        moby->glow_color = FastTweenColor(0xFFDF6060, 0xFFDFBFBF, FastSin(t) * 0.5f + 0.5f);
        break;
    }
    }
}
