#include "names.h"
/* Applies trigger and timer commands to the object, its parent and its two linked parts. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "structs/hero.h"
extern int coll_point_inside_region(void *, int);
extern int trooper_legs_count_with_value(void *, int);
extern int FastDecTimer(void *);
extern void STUB_printf(const char *, ...);
extern int moby_fuse_linked_objects(void *, void *, void *, char **, int);
extern char g_str_enemy_activation_debug[];
extern int g_frame_l09_counter[] __attribute__((sda));
/* Turns the enemy and its linked parts on or off when a trigger or timer says so. */
int enemy_process_activation(Moby *obj)
{
    TrooperVars *s = obj->pvars;
    if (s->update_dist && obj->update_dist == 255) obj->update_dist = s->update_dist;
    if (s->show_area != -1 && !obj->behavior) {
        if (!coll_point_inside_region(&g_hero.motion, s->show_area)) {
            if (!s->hidden) s->command = -2;
            else if (s->command == -2) s->command = 0;
        } else if ((!s->starts_unseen || ((s->wake_flags^1) & 1)) && !s->command) s->command = 1;
    }
    if (s->wake_flags & 2) {
        if (trooper_legs_count_with_value(obj, s->squad) < s->min_squad) { s->command = 0; return 1; }
        if (FastDecTimer(&s->wake_delay)) s->command = 1;
        else s->command = 0;
    }
    if (s->command < 0) {
        if (!s->hidden) {
            Moby *p;
            int i;
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
            obj->collision = 0;
            p = s->torso;
            if (p && p->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO && p->state != MOBY_FREE && p->state != MOBY_DELETED) {
                p->flags |= MOBY_HIDDEN;
                s->torso->in_view = 0;
                s->torso->collision = 0;
            }
            for (i = 0; i < 2; ++i) {
                Moby *part = s->arms[i];
                if (part && part->oclass == 0xD66 /* moby class 3430 */ && part->state != MOBY_FREE && part->state != MOBY_DELETED) {
                    part->flags |= MOBY_HIDDEN;
                    s->arms[i]->in_view = 0;
                }
            }
        }
        s->hidden = 1;
        if (s->command == -2) s->command = 0;
        return 1;
    } else if (s->command > 0) {
        if (s->hidden) {
            Moby *p;
            int i;
            s->hidden = 0;
            s->command = 0;
            STUB_printf(g_str_enemy_activation_debug, g_frame_l09_counter[0], obj->uid, 0);
            obj->flags &= ~MOBY_HIDDEN;
            obj->in_view = 1;
            obj->collision = obj->pclass->collision;
            obj->flags |= MOBY_IS_TARGET;
            p = s->torso;
            if (p && p->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO && p->state != MOBY_FREE && p->state != MOBY_DELETED) {
                p->flags &= ~MOBY_HIDDEN;
                s->torso->in_view = 1;
                s->torso->collision = s->torso->pclass->collision;
                s->torso->flags |= 0x1000;
            }
            for (i = 0; i < 2; ++i) {
                Moby *part = s->arms[i];
                if (part && part->oclass == 0xD66 /* moby class 3430 */ && part->state != MOBY_FREE && part->state != MOBY_DELETED) {
                    part->flags &= ~MOBY_HIDDEN;
                    s->arms[i]->in_view = 1;
                }
            }
            moby_fuse_linked_objects(obj, obj->position, obj->rot, (char **)s->arms, 3);
        }
    } else if (s->hidden) {
        if (s->command == -2) s->command = 0;
        return 1;
    }
    if (s->command == -2) s->command = 0;
    return 0;
}
