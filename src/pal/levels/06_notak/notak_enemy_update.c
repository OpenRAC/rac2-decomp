#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* notak_enemy_update_pal, the PAL copy of notak_enemy_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename moby_explode_and_remove_l06 becomes moby_explode_and_remove_l06_pal; rename SetDeathBits becomes SetDeathBits_pal; rename part_spawn_explosion_with_sparks becomes part_spawn_explosion_with_sparks_pal. */
#include "pvars/notak_wandering_creature.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/area.h"

extern void anim_start_blended_pal(char *, int, int, int);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern char g_effect_target_records[], g_camera_eye_l06[];
extern int g_effect_group_counts[] SDATA(g_effect_group_counts);
extern int g_effect_context_a SDATA(g_effect_context_a);
extern int g_effect_context_b SDATA(g_effect_context_b);
extern int g_moby_group_count_l06;
extern AreaList *g_areas_l06;
extern float g_creature_wander_time_a __attribute__((sda));
extern char g_str_notak_debug_a[];
extern char g_str_notak_debug_b[];
extern void STUB_printf(const char *, ...);
extern void actor_alert_group_and_markers(u8 *);
extern void moby_explode_and_remove_l06_pal(char *);
extern void SetDeathBits_pal(void *, int, int);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);

/* A Notak enemy's update (spawn-time setup, then the shared distance, target and ground
   checks). The fields are indexed through typed pointers so their MEMs are in-struct: the
   sda and table loads after the angle call may then move above the word stores, as in
   retail. The setup's store order is the one that gives retail's schedule and FP registers. */
#define B(o) (v[o])
#define H(o) (((short *)v)[(o) / 2])
#define I(o) (((int *)v)[(o) / 4])
#define F(o) (((float *)v)[(o) / 4])

void notak_enemy_update_pal(Moby *moby)
{
    u8 *v = moby->pvars;
    int hit_result;

    if (moby->state == 0) {
        AreaList *path_areas;

        if (g_moby_group_count_l06 < moby->group) {
            STUB_printf(g_str_notak_debug_a);
            STUB_printf(g_str_notak_debug_b);
            raise_kernel_trap();
        }
        moby->update_dist = 0x40;
        qcopy(v + 0x2E0, moby->position);
        F(0x324) = 1.0f;
        B(0x48) = FloatToInt(15.0f);
        B(0x4A) = FloatToInt(4.8f);
        H(0x88) = 0;
        B(0x60) = 8;
        I(0x98) = 3;
        F(0x108) = 0.5f;
        F(0x80) = 0.2f;
        F(0x84) = 0.2f;
        B(0x28) = 3;
        F(0x30) = 0.333f;
        F(0x8C) = 0.4f;
        F(0x100) = F(0x324) * 0.6f;
        F(0x134) = 0.05f;
        F(0x104) = F(0x324) * 0.5f;
        F(0x10C) = 0.5f;
        I(0x138) |= 0x80;
        F(0x110) = DEG(90);
        F(0x130) = DEG(30);
        F(0x1DC) = math_random_signed_float_range(18.0f, 22.0f) * DEG(1);
        B(0x1E8) = 7;
        B(0x1E9) = 6;
        H(0x1E2) = 100;
        H(0x1E4) = 150;
        F(0x1D4) = 3.0f;
        F(0x1D0) = g_creature_wander_time_a * PAL_SPEED(PER_SEC(1));
        path_areas = AREA_LIST_AT(g_areas_l06, I(0x210));
        if (path_areas->areas[0].path_count != 0)
            I(0x13C) = path_areas->areas[0].paths[0];
        F(0x328) = math_random_angle();
        if (I(0x214) != 0) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(moby, 9, 4);
            if (moby->next_seq != 10)
                anim_start_blended_pal(moby, 10, 0, 0);
        } else {
            moby_set_state(moby, NOTAK_CREATURE_STANDS, NOTAK_CREATURE_IS_CALM);
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
        }
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_camera_eye_l06) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    hit_result = moby_apply_damage_to_object_pal((char *)moby, (char *)&((NotakWanderingCreatureVars *)v)->reaction.fade.timer, 0);
    if (hit_result != 0) {
        actor_alert_group_and_markers(moby);
        if (hit_result >= 4)
            moby_explode_and_remove_l06_pal((char *)moby);
    }
    if (moby->position[2] < 48.0f) {
        SetDeathBits_pal(moby, 0, 3);
        part_spawn_explosion_with_sparks_pal(moby, moby->position, -1, 1.0f, 13.0f);
        DeleteMoby(moby);
    } else if (moby->behavior != NOTAK_CREATURE_WAS_HIT && moby->behavior != 4) {
        H(0x314) = weapon_select_aim_target(moby, I(0x210), 16.0f, 0.0f, 0, 0);
    }
}

#undef B
#undef H
#undef I
#undef F

void actor_alert_group_and_markers(u8 *arg0);

/* The id-list walks below read g_moby_pool_start_l06 as a bare symbol (a second name for the 4-byte
   `sda` pointer above, declared as a 12-byte array so the assembler keeps its loads absolute),
   while g_moby_group_count_l06 is a plain int: its `.extern` comes last in the file, which leaves a load
   in a branch delay slot on $gp and every other load on `lui`/`lw`. */
extern int g_moby_group_count_l06;

extern void marker_draw_group(Moby *);
/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   colour pair and, when its stamp is not the current one, refreshes every live class-0xDB0
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   marker_draw_group for the owner. */
/* g_marker_corner_vec is only used for its address, taken through $gp. g_marker_tween_colors is one 8-byte
   object: its first word is loaded in a branch delay slot (so on $gp), its second as a bare
   symbol, which is how retail loads the two colours. */
/* For every live class-0xDB0 entity in the owner's group, builds the marker's vector from the
   entity's size and stored position and hands it to gfx_draw_billboard_quad_l00 with the colour pair
   blended by the entity's pulse. */
void marker_draw_group(Moby *self);

/* The level's three turn angles, in degrees (37, 41 and 70); the step below turns them into
   radians per frame. The first one is read through $gp, the other two absolutely. */
/* Turns the owner's three angles by the level's step, then walks the owner's eight records:
   each gets a fresh object, scaled and blended against the owner's own axes. `axes` is the
   scratch area func_32DE28 fills; its first vector is the one the objects are given. */
