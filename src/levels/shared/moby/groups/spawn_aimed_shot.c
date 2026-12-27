#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/homing_missile.h"
#include "pvars/lancer.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/moby_blocks.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/save.h"
#include "game/render.h"
#include "game/weapons.h"

/* The floats are declared between the integer arguments, which keeps a1's late setup. */
extern int part_alloc_effect_slot(void *, float, float, float, void *);

extern char g_projectile_weapon_info[];
extern float g_shot_speed_scale_l00 __attribute__((sda));
extern float g_shot_trail_scroll_offset __attribute__((sda));
extern unsigned int g_shot_trail_slot_index __attribute__((sda));

/* Spawn object 0xC89 at origin, aimed along the owner, at target or along the hero. */
char *SpawnAimedShot(VecQuad *origin, Moby *owner, Moby *target)
{
    VecQuad normal, position;
    Moby *object;
    TargetInfo *collision;
    HomingMissileVars *vars;
    float speed;
    int count, ownerIndex, ownerKind;

    object = CreateMoby(MOBY_CLASS_HOMING_SHOT_2);
    if (object) {
        ((unsigned char *)object)[0x30] = 255;
        object->flags = MOBY_OWN_MATRIX;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = owner;
        object->state = 0;
        vars = object->pvars;
        speed = (&g_weapon_table_l00[((unsigned char *)g_projectile_weapon_info)[0x16]])->shot_speed * PER_SEC(1);
        if (g_hero.item_near_wall == 1) {
            vec_scale_to_length(vars->velocity, owner->rot_rows[1], -speed);
            *(VecQuad *)object->position = *origin;
        } else {
            if (target) {
                char *point = target->position;

                qcopy(&position, point);
                collision = moby_get_target_info(target);
                if (collision) {
                    gravity_get_up_direction(point, &normal, 1);
                    FastVecScale(&normal, &normal, collision->aim_height);
                    FastVecAdd(&position, &position, &normal);
                }
                FastVecSub(vars->velocity, &position, origin);
                vec_scale_to_length(vars->velocity, vars->velocity, speed);
            } else if (g_hero.item_mode) {
                math_compute_aim_direction(vars->velocity, origin, speed, 30.0f, DEG(20));
            } else {
                vec_scale_to_length(vars->velocity, g_hero.facing, speed);
            }
            *(VecQuad *)object->position = *origin;
        }
        vars->velocity[3] = speed;
        count = FloatToInt(30.0f / speed) + 1;
        vars->timer = count;
        vars->timer_step = 1.0f / IntToFloat(count);
        object->scale = object->pclass->scale * g_shot_speed_scale_l00;
        object->state = 0;
        vars->target = target;
        if (target) {
            collision = moby_get_target_info(target);
            if (collision)
                collision->unk_1E |= 0x80;
        }
        vars->unk_40 = 1;
        ownerIndex = ((LancerVars *)owner->pvars)->owner_index;
        vars->slot_index = ownerIndex;
        ownerKind = owner->oclass;
        vars->slot_class = ownerKind;
        if (!save_is_record_value(ownerKind, ownerIndex)) {
            DeleteMoby(object);
            return 0;
        }
        vars->trail_length = 0;
        g_shot_trail_scroll_offset = 0;
        if (g_shot_trail_slot_index > 15)
            g_shot_trail_slot_index = 0;
        vars->ribbon = g_shot_trail_slot_index;
        g_shot_trail_slot_index++;
        if ((int)g_shot_trail_slot_index > 15)
            g_shot_trail_slot_index = 0;
        position = *(VecQuad *)object->position;
        vec_copy(object->position, &g_hero.motion);
        vars->effect_slot = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        *(VecQuad *)object->position = position;
        gfx_register_overlay_draw_callback(shot_update_and_draw_trail, object);
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
