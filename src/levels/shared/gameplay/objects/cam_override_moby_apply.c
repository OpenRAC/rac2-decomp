#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/field_override.h"

extern char g_str_set_dist[],g_str_set_height[],g_str_set_z_ofs[],g_str_set_elv[];
extern char g_str_set_fov[],g_str_set_slide_fac[],g_str_set_strafe[],g_str_set_disable_user_cam[];
extern char g_str_set_priority[],g_str_set_active[],g_str_set_look_dir_lock[],g_str_set_look_dir_release[];
extern char g_str_set_lock_timer[],g_str_set_lock_timer_default[],g_str_set_dir[];
extern void STUB_printf(const char *,...);
/* Copies every field that has been set in the settings object into the object it controls, and prints a debug message for each one. */
void cam_override_moby_apply(Moby *object)
{
    FieldOverrideVars *fields=object->pvars;
    if (fields->dist != -1.0f) {
        fields->camera->dist = fields->dist;
        STUB_printf(g_str_set_dist);
    }
    if (fields->height != -1.0f) {
        fields->camera->height = fields->height;
        STUB_printf(g_str_set_height);
    }
    if (fields->z_ofs != -1.0f) {
        fields->camera->z_ofs = fields->z_ofs;
        STUB_printf(g_str_set_z_ofs);
    }
    if (fields->elv != -1.0f) {
        fields->camera->elv = fields->elv;
        STUB_printf(g_str_set_elv);
    }
    if (fields->fov != -1.0f) {
        fields->camera->fov = fields->fov;
        STUB_printf(g_str_set_fov);
    }
    if (fields->slide_fac != -1.0f) {
        fields->camera->slide_fac = fields->slide_fac;
        STUB_printf(g_str_set_slide_fac);
    }
    if (fields->strafe != -1) {
        fields->camera->strafe = fields->strafe;
        STUB_printf(g_str_set_strafe);
    }
    if (fields->disable_user_cam != -1) {
        fields->camera->disable_user_cam = fields->disable_user_cam;
        STUB_printf(g_str_set_disable_user_cam);
    }
    if (fields->priority) {
        fields->camera->priority = fields->priority;
        STUB_printf(g_str_set_priority);
    }
    if (fields->active) {
        fields->camera->active = fields->active;
        STUB_printf(g_str_set_active);
    }
    if (fields->look_dir_lock) {
        fields->camera->look_dir_lock = fields->look_dir_lock;
        STUB_printf(g_str_set_look_dir_lock);
    }
    if (fields->look_dir_release) {
        fields->camera->look_dir_release = fields->look_dir_release;
        STUB_printf(g_str_set_look_dir_release);
    }
    if (fields->lock_timer != -1) {
        fields->camera->lock_timer = fields->lock_timer;
        STUB_printf(g_str_set_lock_timer);
    }
    if (fields->lock_timer_default != -1) {
        fields->camera->lock_timer_default = fields->lock_timer_default;
        STUB_printf(g_str_set_lock_timer_default);
    }
    if (fields->dir.f[0] != -1.0f) {
        fields->camera->dir.q = fields->dir.q;
        STUB_printf(g_str_set_dir);
    }
}
