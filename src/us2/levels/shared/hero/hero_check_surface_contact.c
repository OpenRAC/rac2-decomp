#include "common.h"
#include "units.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "structs/impact.h"
#include "pvars/particle_emitter.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "structs/camera.h"
#include "structs/moby_motion.h"
#include "structs/water_pool.h"
extern float fade_get_value(void);
extern f32 fade_reduce_value(float amount);
#include "game/render.h"
extern void cam_scale_view_space_height(void *dst, void *src, float k);
#include "game/particles.h"
#include "game/animation.h"
#include "game/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingDebris2Vars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} FallingDebris2Vars;


extern void ripple_emit_sub_block(int, int);

extern int g_hero_mode_state[] __attribute__((sda));
extern unsigned char g_contact_hit_flag MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern char g_surface_table[];
extern void hero_clear_tracked_slots(void);
extern void hero_build_relative_point(void *,int,float,float,float);
extern s32 hero_l04_set_move_state_us2(int,int);
extern char *moby_get_hit(void *,int,int);
extern void AdjustPlayerHealth_us2(int);
extern int hero_play_sound(int,int);
extern void hero_flatten_push_vector(void *,int,float,float);
typedef union {
    unsigned char b[0x2500];
    short h[0x1280];
    int i[0x940];
    float f[0x940];
    char *p[0x940];
} GroundHero;


extern u32 FastDecTimer(u8 *);
extern void part_kill(void *);

extern int CollLine(void *, void *, int, void *, void *);


/* Check the hero's surface contact and optionally apply its movement impulse. */
int hero_check_surface_contact_us2(int update) {
    Impact *surface_entry;
    Moby *surface_moby;
    Vec4 delta;
    int is_special;
    float impulse_amount;

    if ((*(GroundHero *)((Hero *)&g_hero)).i[0x229C / 4] == 20) return 0;
    if ((*(GroundHero *)((Hero *)&g_hero)).i[0x229C / 4] == 7) return 0;
    if ((*(GroundHero *)((Hero *)&g_hero)).i[0x2294 / 4] == 0x31) return 0;
    if ((*(GroundHero *)((Hero *)&g_hero)).h[0x1DC / 2]) return 0;
    if (g_hero_mode_state[0]) return 0;
    (*(GroundHero *)((Hero *)&g_hero)).i[0x249C / 4] = 0;
    surface_moby = (*(GroundHero *)((Hero *)&g_hero)).p[0x2290 / 4];
    if (surface_moby->hit_slot == 255) return 0;
    surface_entry = g_surface_table + surface_moby->hit_slot * 64;
    if (surface_entry->target != surface_moby) return 0;
    if (!(surface_entry->flags & 9)) return 0;
    if (surface_entry->damage != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && !(*(GroundHero *)((Hero *)&g_hero)).b[0x22B4]) {
        surface_entry->damage = fade_reduce_value(surface_entry->damage);
        if (surface_entry->damage == 0.0f) return 0;
    }
    (*(GroundHero *)((Hero *)&g_hero)).p[0x249C / 4] = surface_entry->source;
    if (!update) return 1;
    hero_clear_tracked_slots();
    is_special = 0;
    if (surface_entry->has_push & 1) {
        qcopy(&delta, surface_entry->push);
        if (surface_entry->push[3] == HIT_PUSH_MARK) is_special = 1;
    } else if (surface_entry->source) {
        FastVecSub(delta.f, (float *)((*(GroundHero *)((Hero *)&g_hero)).b + 0x80),
                     (float *)(*(char **)((u8 *)surface_entry + 0x20) + 0x10));
    } else {
        hero_build_relative_point(&delta, 0, -1.0f, 0.0f, 0.0f);
    }
    if (!(*(GroundHero *)((Hero *)&g_hero)).b[0x22B4]) {
        Moby *surface_moby = (*(GroundHero *)((Hero *)&g_hero)).p[0x249C / 4];
        if (surface_moby && (surface_moby->oclass == 0x4EB /* moby class 1259 */ || surface_moby->oclass == 0x558 /* moby class 1368 */)) {
            hero_l04_set_move_state_us2(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if (((*(GroundHero *)((Hero *)&g_hero)).i[0x2294 / 4] == 1 ||
             (*(GroundHero *)((Hero *)&g_hero)).i[0x2294 / 4] == 0x1D || (*(GroundHero *)((Hero *)&g_hero)).i[0x1500 / 4]) &&
            !(surface_entry->flags & 8)) {
            Moby *surface_moby = moby_get_hit((*(GroundHero *)((Hero *)&g_hero)).p[0x2290 / 4], 1, 0);
            if (surface_moby) AdjustPlayerHealth_us2(FloatToInt(surface_moby->scale));
            if (!(*(GroundHero *)((Hero *)&g_hero)).i[0x24CC / 4]) hero_l04_set_move_state_us2(HERO_STATE_HURT, 1);
            (*(GroundHero *)((Hero *)&g_hero)).h[0x1DC / 2] = 0x4D;
            if (!(*(GroundHero *)((Hero *)&g_hero)).h[0x21C / 2]) (*(GroundHero *)((Hero *)&g_hero)).h[0x21C / 2] = 0x12;
            hero_play_sound(20, 0);
            return 0;
        }
        if ((*(GroundHero *)((Hero *)&g_hero)).i[0x229C / 4] == 0x12) hero_l04_set_move_state_us2(HERO_STATE_WATER_SURFACE_HURT, 1);
        else if ((*(GroundHero *)((Hero *)&g_hero)).i[0x229C / 4] == 0x11) hero_l04_set_move_state_us2(HERO_STATE_SWIM_HURT, 1);
        else if (surface_entry->flags & 8) hero_l04_set_move_state_us2(HERO_STATE_SURFACE_HURT, 1);
        else hero_l04_set_move_state_us2(HERO_STATE_HURT, 1);
        if ((*(GroundHero *)((Hero *)&g_hero)).i[0x2294 / 4] == 0x8C) {
            qzero(&delta);
        } else {
            impulse_amount = PER_SEC(3.3f);
            if ((*(GroundHero *)((Hero *)&g_hero)).b[0x1497]) impulse_amount = 0.0f;
            hero_flatten_push_vector(&delta, is_special, impulse_amount, 0.028333336f);
            if (is_special && surface_entry->kind == 4)
                cam_scale_view_space_height(&delta, &delta, 2.0f);
        }
    }
    FastVecAdd((*(GroundHero *)((Hero *)&g_hero)).b + 0xF0, (*(GroundHero *)((Hero *)&g_hero)).b + 0xF0, &delta);
    FastVecAdd((*(GroundHero *)((Hero *)&g_hero)).b + 0x110, (*(GroundHero *)((Hero *)&g_hero)).b + 0x110, &delta);
    return 1;
}
