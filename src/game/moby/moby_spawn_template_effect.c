#include "common.h"
#include "moby_classes.h"

extern void moby_copy_hero_light(struct Moby *moby);
/* moby_spawn_template_effect: refresh_moby_spatial_bounds takes the object alone (every caller passes one argument);
 * the three 16-byte copies are qcopy(), and the head stores are in the order whose
 * schedule loads the descriptor pointer after the flag stores, as retail does. */
#include "pvars/animated_point_light.h"
#include "structs/moby.h"

extern void refresh_moby_spatial_bounds(char *);

/* Spawns object 0x27F at the given position and fills its descriptor from a template record. */
char *moby_spawn_template_effect(LightTemplate *tmpl, void *pos, int value, void *origin)
{
    Moby *obj = CreateMoby(MOBY_CLASS_FLASH_LIGHT);
    AnimatedPointLightVars *d;

    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->flags = obj->flags | MOBY_HIDDEN;
        obj->in_view = 1;
        d = obj->pvars;
        obj->state = 0;
        obj->command = 0;
        qcopy(obj->position, pos);
        if (origin != 0)
            qcopy(d, origin);
        else
            qcopy(d, tmpl);
        d->parent = (void *)value;
        obj->draw_dist = tmpl->draw_dist;
        d->intensity = tmpl->intensity;
        d->color[0].initial = tmpl->color[0].initial;
        d->color[0].maximum = tmpl->color[0].maximum;
        d->color[0].minimum = tmpl->color[0].minimum;
        d->color[0].rise = tmpl->color[0].rise;
        d->color[0].fall = tmpl->color[0].fall;
        d->hold[0] = tmpl->color_hold[0];
        d->interval[0] = tmpl->color_interval[0];
        d->color[1].initial = tmpl->color[1].initial;
        d->color[1].maximum = tmpl->color[1].maximum;
        d->color[1].minimum = tmpl->color[1].minimum;
        d->color[1].rise = tmpl->color[1].rise;
        d->color[1].fall = tmpl->color[1].fall;
        d->hold[1] = tmpl->color_hold[1];
        d->interval[1] = tmpl->color_interval[1];
        d->color[2].initial = tmpl->color[2].initial;
        d->color[2].maximum = tmpl->color[2].maximum;
        d->color[2].minimum = tmpl->color[2].minimum;
        d->color[2].rise = tmpl->color[2].rise;
        d->color[2].fall = tmpl->color[2].fall;
        d->hold[2] = tmpl->color_hold[2];
        d->interval[2] = tmpl->color_interval[2];
        d->initial_radius = tmpl->initial_radius;
        d->maximum_radius = tmpl->maximum_radius;
        d->minimum_radius = tmpl->minimum_radius;
        d->radius_rise = tmpl->radius_rise;
        d->radius_fall = tmpl->radius_fall;
        d->hold[3] = tmpl->radius_hold;
        d->interval[3] = tmpl->radius_interval;
        d->lifetime = tmpl->lifetime;
        d->flags = tmpl->flags;
        *((u8 *)&d->origin + 12) = tmpl->delay;
        d->parent_index = -1;
        refresh_moby_spatial_bounds(obj);
        moby_copy_hero_light(obj);
    }
    return obj;
}
