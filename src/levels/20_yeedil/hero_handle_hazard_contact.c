/* Contact response (the level-20 copy of func_L11_002CB130's routine): pushes the hero along the contact direction. */
#include "common.h"
#include "structs/moby.h"


typedef int TI16 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x80];
    TI16 position;
    u8 pad90[0xF0 - 0x90];
    TI16 fF0;
    u8 pad100[0x10];
    TI16 f110;
    u8 pad120[0x1DC - 0x120];
    s16 f1DC;
    u8 pad1DE[0x21C - 0x1DE];
    s16 f21C;
    u8 pad21E[0x68E - 0x21E];
    s16 f68E;
    u8 pad690[0x6C4 - 0x690];
    void *f6C4;
    u8 pad6C8[0x1497 - 0x6C8];
    u8 f1497;
    u8 pad1498[0x1500 - 0x1498];
    s32 f1500;
    u8 pad1504[0x1874 - 0x1504];
    s32 f1874;
    u8 pad1878[0x2290 - 0x1878];
    u8 *moby;
    s32 f2294;
    u8 pad2298[4];
    s32 f229C;
    u8 pad22A0[0x22B4 - 0x22A0];
    u8 vehicle_mode;
    u8 pad22B5[0x249C - 0x22B5];
    u8 *f249C;
    u8 pad24A0[0x24CC - 0x24A0];
    s32 f24CC;
} Player;

typedef struct {
    u8 pad0[0x10];
    float f10;
    float f14;
    float f18;
    float f1C;
    u8 *source_moby;
    s32 flags;
    u8 f28;
    u8 pad29[3];
    float f2C;
    s32 f30;
    u8 pad34[4];
    u8 *owner_moby;
    u8 pad3C[4];
} Entry;

extern Player g_hero_state;
extern Entry g_hazard_l20_contact_table[];
extern s32 g_hero_vehicle_mode __attribute__((sda));
extern s32 g_hero_hazard_flag __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));

extern float fade_get_value(void);
extern float fade_reduce_value(float);
extern s32 FloatToInt(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, s32, float, float, float);
extern s32 hero_l20_set_move_state(s32, s32);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern void AdjustPlayerHealth(s32);
extern int hero_play_sound(s32, s32);
extern void hero_flatten_push_vector(void *, s32, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Handles the hero touching a hurting object and, when asked, pushes the hero away and plays the hurt animation. Returns 1 if the hero was hit. */
s32 hero_handle_hazard_contact(s32 apply_push) {
    TI16 push;
    Entry *contact;
    Moby *moby;
    u8 *source_moby;
    s32 flag;
    s32 bits;

    if (g_hero_state.f229C == 20 || g_hero_state.f229C == 7) {
        return 0;
    }
    if (g_hero_state.f2294 == 0x31) {
        return 0;
    }
    if (g_hero_state.f1DC != 0) {
        return 0;
    }
    if (g_hero_vehicle_mode != 0) {
        return 0;
    }
    g_hero_state.f249C = 0;
    moby = g_hero_state.moby;
    if (moby->hit_slot == 0xFF) {
        return 0;
    }
    contact = &g_hazard_l20_contact_table[moby->hit_slot];
    if (contact->owner_moby != moby) {
        return 0;
    }
    if (g_hero_state.vehicle_mode == 4) {
        if (g_hero_hazard_flag != 0 || g_hero_state.f2294 == 0x6F) {
            return 0;
        }
    } else if ((contact->flags & 9) == 0) {
        return 0;
    }
    if (contact->f2C != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero_state.vehicle_mode == 0) {
        contact->f2C = fade_reduce_value(contact->f2C);
        if (contact->f2C == 0.0f) {
            return 0;
        }
    }
    g_hero_state.f249C = contact->source_moby;
    if (g_hero_state.f229C == 15) {
        g_hero_state.f6C4 = contact;
        g_hero_state.f68E = 1;
        return 0;
    }
    if (g_hero_state.vehicle_mode == 4 && g_hero_hazard_flag == 0 && g_hero_state.f2294 != 0x6F) {
        u8 *pvars = *(u8 **)(g_hero_state.moby + 0x68);
        *(s16 *)(pvars + 0x3BC) -= 0xB4;
        if (*(s16 *)(pvars + 0x3BC) < 0) {
            *(s16 *)(pvars + 0x3BC) = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (contact->f30 & 1) {
        qcopy(&push, &contact->f10);
        if (contact->f1C == 5627.9248046875f) {
            flag = 1;
        }
    } else if (contact->source_moby != 0) {
        FastVecSub(&push, &g_hero_state.position, contact->source_moby + 0x10);
    } else {
        hero_build_relative_point(&push, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero_state.vehicle_mode) {
    case 0:
        source_moby = g_hero_state.f249C;
        if (source_moby != 0 && (*(s16 *)(source_moby + 0xAA) == 0x4EB /* moby class 1259 */ || *(s16 *)(source_moby + 0xAA) == 0x558 /* moby class 1368 */)) {
            hero_l20_set_move_state(0x7D, 1);
            return 1;
        }
        if ((g_hero_state.f2294 == 1 || g_hero_state.f2294 == 0x1D || g_hero_state.f1500 != 0)
            && !(contact->flags & 8)) {
            u8 *effect_slot = moby_get_hit(g_hero_state.moby, 1, 0);

            if (effect_slot != 0) {
                AdjustPlayerHealth(FloatToInt(*(float *)(effect_slot + 0x2C)));
            }
            if (g_hero_state.f24CC == 0) {
                hero_l20_set_move_state(0x16, 1);
            }
            g_hero_state.f1DC = 0x4D;
            if (g_hero_state.f21C == 0) {
                g_hero_state.f21C = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero_state.f229C == 0x12) {
            hero_l20_set_move_state(0x72, 1);
        } else if (g_hero_state.f229C == 0x11) {
            hero_l20_set_move_state(0x73, 1);
        } else if (contact->flags & 8) {
            hero_l20_set_move_state(0x8C, 1);
        } else {
            hero_l20_set_move_state(0x16, 1);
        }
        if (g_hero_state.f2294 == 0x8C) {
            qzero(&push);
        } else {
            hero_flatten_push_vector(&push, flag, g_hero_state.f1497 ? 0.0f : 0.055000003f, 0.028333336f);
            if (flag != 0 && contact->f28 == 4) {
                cam_scale_view_space_height(&push, &push, 2.0f);
            }
        }
        break;
    case 1:
        hero_l20_set_move_state(0x42, 1);
        hero_flatten_push_vector(&push, flag, 0.083333336f, 0.050000004f);
        break;
    case 4:
        hero_l20_set_move_state(0x90, 1);
        hero_flatten_push_vector(&push, flag, 0.083333336f, 0.050000004f);
        break;
    }
    FastVecAdd(&g_hero_state.fF0, &g_hero_state.fF0, &push);
    FastVecAdd(&g_hero_state.f110, &g_hero_state.f110, &push);
    return 1;
}
