#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/save.h"


#include "moby_classes.h"
#include "pvars/lancer.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby_blocks.h"
extern int part_alloc_effect_slot(void *, float, float, float, void *);
extern void ref_L00_0041EB38_00(void (*)(void *), void *);
extern void shot_update_and_draw_trail_pal(void *);
typedef struct {
    unsigned int slot;             
    int pad04[3];
    int frame;                     
    int owner_index;                
    int owner_kind;                 
    char *target;                  
    float velocity[3];             
    float speed;                   
    int pad30;
    int handle;                    
    int count;                     
    float step;                    
    float fade;                    
} ShotState;
extern char g_projectile_weapon_info[];
extern float g_shot_l00_speed_scale __attribute__((sda));
extern float g_shot_trail_scroll_offset __attribute__((sda));
extern unsigned int g_shot_trail_slot_index __attribute__((sda));

/* Spawn object 0xC89 at origin, aimed along the owner, at target or along the hero. */
char *SpawnAimedShot_pal(VecQuad *origin, Moby *owner, Moby *target)
{
    VecQuad normal, position;
    Moby *object;
    TargetInfo *collision;
    ShotState *state;
    float speed;
    int count, owner_index, owner_kind;

    object = CreateMoby(MOBY_CLASS_HOMING_SHOT_2);
    if (object) {
        ((unsigned char *)object)[0x30] = 255;
        object->flags = MOBY_OWN_MATRIX;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = owner;
        object->state = 0;
        state = object->pvars;
        speed = (&g_weapon_table_l00[((unsigned char *)g_projectile_weapon_info)[0x16]])->shot_speed * PAL_SPEED(PER_SEC(1));
        if (g_hero.item_near_wall == 1) {
            vec_scale_to_length(state->velocity, owner->rot_rows[1], -speed);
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
                FastVecSub(state->velocity, &position, origin);
                vec_scale_to_length(state->velocity, state->velocity, speed);
            } else if (g_hero.item_mode) {
                math_compute_aim_direction(state->velocity, origin, speed, 30.0f, DEG(20));
            } else {
                vec_scale_to_length(state->velocity, g_hero.facing, speed);
            }
            *(VecQuad *)object->position = *origin;
        }
        state->speed = speed;
        count = FloatToInt(30.0f / speed) + 1;
        state->count = count;
        state->step = 1.0f / IntToFloat(count);
        object->scale = object->pclass->scale * g_shot_l00_speed_scale;
        object->state = 0;
        state->target = target;
        if (target) {
            collision = moby_get_target_info(target);
            if (collision)
                collision->unk_1E |= 0x80;
        }
        state->fade = 1;
        owner_index = ((LancerVars *)owner->pvars)->owner_index;
        state->owner_index = owner_index;
        owner_kind = owner->oclass;
        state->owner_kind = owner_kind;
        if (!save_is_record_value(owner_kind, owner_index)) {
            DeleteMoby(object);
            return 0;
        }
        state->frame = 0;
        g_shot_trail_scroll_offset = 0;
        if (g_shot_trail_slot_index > 15)
            g_shot_trail_slot_index = 0;
        state->slot = g_shot_trail_slot_index;
        g_shot_trail_slot_index++;
        if ((int)g_shot_trail_slot_index > 15)
            g_shot_trail_slot_index = 0;
        position = *(VecQuad *)object->position;
        vec_copy(object->position, &g_hero.motion);
        state->handle = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        *(VecQuad *)object->position = position;
        ref_L00_0041EB38_00(shot_update_and_draw_trail_pal, object);
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
