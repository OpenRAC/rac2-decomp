#include "common.h"
#include "structs/moby.h"
#include "pvars/robot.h"

/* Moby fields used by the update. */
typedef struct {
    char pad00[0x20];
    unsigned char state;
    char pad21[0x47];
    char *data;
    char pad6c[0x29];
    unsigned char f95;
    unsigned short timer;
} TurnObject;


extern void gfx_update_color_fade(void *, void *);
extern int FastDecTimer(void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth(void *, void *, int, int, float);
extern float FastAddRotations(float, float);
extern void enemy_attach_turn_child_parts(void *, float, void *, int, void *);
/* The incomplete sda array retains the retail absolute address macro. */
extern char g_default_effect_vector[] __attribute__((sda));
extern void gfx_draw_beam_quad_between_points_2(void);
extern void gfx_register_overlay_draw_callback(void (*)(void), void *);
extern void group_sync_counter(void *, void *);

/* Steer the object toward its turn target and update its joint chains. */
void group_enemy_update_turn_joints(TurnObject *object)
{
    RobotVars *data = object->data;

    if (object->f95 != 0 && object->state != 3 && object->f95 != 5 && data->blades_stop == 0) {
        data->blade_angle = FastAddRotations(data->blade_angle, data->blade_speed * 0.017453294f);
        enemy_attach_turn_child_parts(object, data->blade_angle, data->blades, 1, g_default_effect_vector);
    } else {
        enemy_attach_turn_child_parts(object, data->blade_angle, data->blades, 0, g_default_effect_vector);
    }
    gfx_update_color_fade(object, &data->fade);
    FastDecTimer(&data->alert_timer);
    FastDecTimer(&data->unk_272);
    FastDecTimer(&data->info.hit_timer);
    moby_update_eased_node(object, &data->left_turn, 7, 0.03f, 0.3f);
    moby_update_eased_node(object, &data->right_turn, 8, 0.03f, 0.3f);
    if (object->timer < 65535)
        object->timer++;
    if (object->state == 4 || object->state == 5 || object->f95 == 2 || object->state == 10)
        gfx_register_overlay_draw_callback(gfx_draw_beam_quad_between_points_2, object);
    group_sync_counter(object, &data->glow_frame);
    value_set_and_smooth(object, &data->left_turn, 7, 1, 2.5f);
}
