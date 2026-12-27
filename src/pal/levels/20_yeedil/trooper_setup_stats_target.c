#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "game/moby.h"

#include "structs/moby.h"
#include "structs/impact.h"
#include "pvars/yeedil_trooper.h"
extern float g_trooper_speed_scale __attribute__((sda));
extern float g_trooper_turn_limit __attribute__((sda));
extern float g_trooper_turn_accel __attribute__((sda));
extern float g_trooper_spin_speed __attribute__((sda));
extern void moby_change_class_from_tables(void *, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
/* Sets up the trooper stats and hit settings on its first frame, then handles damage and picks where to aim. */
void trooper_setup_stats_target_pal(Moby *object) {
    YeedilTrooperVars *st = object->pvars;
    Impact *event;
    Moby *target;
    void **child;
    int count;

    if (object->state == 0) {
        st->reaction.state = 5;
        st->reaction.small_anim = 18;
        st->reaction.big_anim = 17;
        st->reaction.death_anim = 20;
        st->reaction.small_top_time = 5;
        st->reaction.small_land_time = 9;
        st->reaction.big_top_time = 4;
        st->reaction.big_land_time = 7;
        st->reaction.death_top_time = 10;
        st->reaction.death_land_time = 17;
        st->reaction.no_motion = 0;
        st->reaction.radius = 0.5f;
        st->reaction.fall_gravity = 0.012f;
        st->move.max_step_up = 0.4f;
        st->reaction.behavior = 1;
        st->reaction.height = 0.5f;
        st->reaction.bounce = 0.15f;
        st->reaction.speed = PAL_SPEED(PER_SEC(20));
        st->reaction.rise_speed = PAL_SPEED(PER_SEC(7));
        st->reaction.gravity = 0.006f;
        st->reaction.drag = 0.012f;
        st->move.clearance = 0.2f;
        st->move.radius = 0.825f;
        st->move.max_step_down = 0.4f;
        st->move.max_slope = DEG(90);
        st->move.walk_angle = DEG(30);
        st->move.arrive_distance = 0.1f;
        object->parts_left = 15;
        moby_set_controller_speed_limits(object, g_trooper_turn_limit * PAL_ACCEL(PER_SEC_SQ(1)),
                     g_trooper_speed_scale * PAL_SPEED(PER_SEC(1)),
                     g_trooper_spin_speed * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_trooper_turn_accel * PAL_SPEED(DEG_PER_SEC(1)));
        if (st->info.max_health == 0) {
            st->info.max_health = 10;
            st->info.health = 10.0f;
        }
        moby_change_class_from_tables(object, 0xD0F);
        moby_set_state(object, 6, 2);
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 0);
        object->flags = (object->flags | 0x4000) & 0xFFFB;
    }
    event = moby_get_hit(object, 0x10000, 0);
    if (event && *(unsigned char **)(&event->source) && ((Moby *)(*(unsigned char **)(&event->source)))->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS)
        object->hit_slot = 255;
    moby_apply_damage_to_object_pal(object, &st->reaction, 0);
    if (st->info.morph == 2) {
        moby_set_state(object, 6, 2);
        object->collision = 0;
        object->flags = (object->flags | 0x41) & 0xEFFF;
        child = &st->child_258;
        for (count = 0; count < 2; count++) {
            if (*child) {
                DeleteMoby(*child);
                *child = 0;
            }
            ++child;
        }
        if (st->child_254) DeleteMoby(st->child_254);
        st->child_254 = 0;
    }
    st->info.morph = 1;
    target = st->target;
    if (target) {
        st->aim.moby = target;
        qcopy(st->aim.position, target->position);
        st->aim.position[2] += 0.5f;
    } else {
        weapon_select_aim_target(object, st->aim_target, 0, 0, 128.0f, 0.0f);
    }
}
