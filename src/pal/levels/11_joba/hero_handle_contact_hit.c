#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword word; float f[4]; } Vector;
typedef struct {
    u8 prefix[0x10];
    Vector direction;
    u8 *object;
    unsigned int flags;
    u8 kind, pad29[3];
    float strength;
    unsigned int directionFlags;
    u8 pad34[4];
    u8 *owner;
    u8 pad3c[4];
} ContactEntry;
extern ContactEntry g_contact_table[];
extern int g_arena_state __attribute__((sda));
extern u8 g_hero_input_enabled __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern int hero_l11_set_move_state_pal(int, int);
extern float fade_get_value(void);
extern float fade_reduce_value_pal(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void hero_build_relative_point(float *, int, float, float, float);
extern void *moby_get_hit(void *, unsigned int, int);
extern int FloatToInt(float);
extern void AdjustPlayerHealth_pal(long);
extern int hero_play_sound(int, int);
extern void hero_flatten_push_vector(int, int, float, float);
extern void cam_scale_view_space_height(char *, char *, float);

/* Checks whether the hero is hit by the contact it touches (PAL). With apply set it starts the hurt
   or push-back state and adds the push to the hero's velocity. Returns 1 when a hit was taken. */
int hero_handle_contact_hit_pal(long apply)
{
    Vector direction;
    ContactEntry *entry;
    Moby *object;
    u8 *contact;
    int special;
    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) return 0;
    if (g_hero.state.current == HERO_STATE_RIDE) return 0;
    if (g_hero.invulnerable_frames) return 0;
    if (g_arena_state) return 0;
    g_hero.damage_source_moby = 0;
    object = g_hero.moby;
    if (object->hit_slot == 0xff) return 0;
    entry = &g_contact_table[object->hit_slot];
    if (entry->owner != object) return 0;
    if (!(entry->flags & 9)) return 0;
    if (entry->strength != 0.0f) {
        g_contact_hit_flag = 0; g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && !g_hero.vehicle_mode) {
        entry->strength = fade_reduce_value_pal(entry->strength);
        if (entry->strength == 0.0f) return 0;
    }
    g_hero.damage_source_moby = entry->object;
    if (!apply) return 1;
    special = 0;
    hero_clear_tracked_slots();
    if (entry->directionFlags & 1) {
        direction.word = entry->direction.word;
        if (entry->direction.f[3] == 5627.9248046875f) special = 1;
    } else if (entry->object) {
        FastVecSub(&direction, (Vector *)g_hero.motion.pos, entry->object+0x10);
    } else hero_build_relative_point((float *)&direction, 0, -1.0f, 0.0f, 0.0f);
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        contact = g_hero.damage_source_moby;
        if (contact && (*(short *)(contact+0xaa) == 0x4eb || *(short *)(contact+0xaa) == 0x558)) {
            hero_l11_set_move_state_pal(HERO_STATE_ELECTRIC_DEATH, 1); return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) && !(entry->flags & 8)) {
            u8 *hit = moby_get_hit(g_hero.moby, 1, 0);
            if (hit) AdjustPlayerHealth_pal(FloatToInt(*(float *)(hit+0x2c)));
            if (!g_hero.health.hp) hero_l11_set_move_state_pal(HERO_STATE_HURT, 1);
            g_hero.invulnerable_frames = 0x40;
            if (!g_hero.glow_quads_timer) g_hero.glow_quads_timer = 0xF;
            hero_play_sound(0x14, 0); return 0;
        }
        if (entry->flags & 8) hero_l11_set_move_state_pal(HERO_STATE_SURFACE_HURT, 1);
        else hero_l11_set_move_state_pal(HERO_STATE_HURT, 1);
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) qzero(&direction);
        else {
            hero_flatten_push_vector((int)&direction, special, g_hero.on_magnet_ground ? 0.0f : 0.06600001f, 0.034f);
            if (special && entry->kind == 4) cam_scale_view_space_height((char *)&direction, (char *)&direction, 2.0f);
        }
        break;
    case HERO_AS_CLANK:
        hero_l11_set_move_state_pal(HERO_STATE_CLANK_HURT, 1);
        hero_flatten_push_vector((int)&direction, special, 0.10000001f, 0.060000002f);
        break;
    }
    FastVecAdd((Vector *)g_hero.motion.velocity, (Vector *)g_hero.motion.velocity, &direction);
    FastVecAdd((Vector *)g_hero.motion.displacement, (Vector *)g_hero.motion.displacement, &direction);
    return 1;
}
