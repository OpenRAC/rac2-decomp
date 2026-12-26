#include "common.h"
#include "units.h"
#include "pvars/charge_boots_pickup.h"
#include "pvars/charging_weapon.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"


extern void glow_effect_init_vars(char *arg);

extern void glow_ring_effect_update(char *arg);


extern unsigned char g_action_flag __attribute__((sda));

/* two-state update on a record: state 0 marks a byte with 255 and either runs a shared two-call teardown when a global latch byte is set and a sub-object field is non-zero, or plays a mode/value pair plus a call; state 1 runs a setup call and two float queries against a stored table and, when both are below 2.0, plays three fixed calls and either tears down or writes 120 into a sub-object field */
/* Updates the Charge Boots pickup (moby class 3696): when Ratchet walks up to it, the pickup sound plays and it is collected. */
void charge_boots_pickup_update(Moby *arg)
{
    ChargeBootsPickupVars *object = arg->pvars;
    unsigned char state = arg->state;

    switch (state) {
    case 0:
        arg->update_dist = 255;
        if (g_action_flag != 0 && object->message != 0) {
            DeleteMoby((char *)object->message);
            DeleteMoby(arg);
            return;
        } else {
            moby_set_state(arg, 1, -1);
            glow_effect_init_vars(arg);
        }
        break;
    case 1:
        glow_ring_effect_update(arg);
        if (vec_distance_xy(arg->position, g_hero.motion.pos) < 2.0f) {
            if (math_fabs(arg->position[2] - g_hero.motion.pos[2]) < 2.0f) {
                msg_box_show_short_text_id(4658, -1);
                help_unlock_entry(54);
                moby_handle_request_slot_state(54);
                if (object->message != 0) {
                    DeleteMoby((char *)object->message);
                    DeleteMoby(arg);
                    return;
                }
                object->message_frames = 120;
            }
        }
        break;
    }
}


extern void part_draw_spinning_billboard_pair(float f, void *obj, void *p, void *q);
typedef struct __attribute__((packed)) { unsigned char b[8]; } Blob8;
extern Blob8 g_object_effect_blob __attribute__((nosda));

/* Passes the object to a shared effect routine when it has been set up, with an extra value when a second field is set. */
void object_run_effect_if_active(Moby *arg)
{
    int *o = arg->pvars;
    if (o[9] != 0) {
        if (o[11] == 0) {
            part_draw_spinning_billboard_pair(1.0f, o, (char *)o + 0x10, 0);
        } else {
            Blob8 tmp = g_object_effect_blob;
            part_draw_spinning_billboard_pair(1.0f, o, (char *)o + 0x10, &tmp);
        }
    }
}

extern int g_sheep_active_list_last __attribute__((nosda));

extern int g_sheep_active_list[] __attribute__((sda));

/* clears the 16 words ending at g_sheep_active_list_last, from the top down */
/* Empties the list of 16 active sheep. */
void sheep_clear_active_list(void)
{
    int i;

    for (i = 15; i >= 0; i--)
        g_sheep_active_list[i] = 0;
}

/* true when none of the 16 words is zero */
/* Tells whether the list of 16 active sheep is full. */
int sheep_is_active_list_full(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (g_sheep_active_list[i] == 0)
            return 0;
    }
    return 1;
}

extern int func_0031A728(int range);
extern void func_L00_00403900(int value);
extern void func_L00_00403C68(int value);

extern void func_002EE108(char *a, int *b, char *c);
extern void func_0037F9A0(char *a, char *b);
extern void func_0037E1D8(int a, int *b, int c);
extern int func_002EDD48(char *a);
extern void func_002E6EF8(void (*f)(char *), char *arg);
extern void func_0037E1B8(int a);
extern void func_00310440(char *arg);
extern void smoky_spark_effect_update(char *arg);
extern void sheep_shot_resolve_hit(char *arg, void *p);

extern char *blue_explosion_spawn(float scale, void *pos, int a, int b, int c, int d, int e, int f, int g, int h, int k);
extern void *part_spawn_spinning_particle(float speed, float size, void *pos, void *velocity, unsigned int colour, unsigned int colour2, int life, int a, int b, int c, int d);
extern char g_camera_l00_position[];

/* one blue_explosion_spawn effect at pos, then two part_spawn_spinning_particle particles with random
   velocities; before each, pos moves 0.3 of the way towards g_camera_l00_position (FastVecSub,
   scale, FastVecAdd) */
/* Makes a small burst of sparks at a spot, used when a sheep shot hits something. */
void sheep_shot_spawn_hit_sparks(float *pos, int unused, int mode)
{
    float velocity[4], offset[4], point[4];
    float pitch, heading, speed;
    int i;

    blue_explosion_spawn(0.1f, pos, 0, 15, 10, 0, 20, 0, 0, 1, 0);
    for (i = 0; i < 2; i++) {
        pitch = math_random_float_range(-DEG(55), -DEG(80));
        heading = math_random_angle();
        speed = math_random_float_range(0.0f, 0.5f);
        vec_build_spherical_offset(velocity, speed * PER_SEC(1), heading, pitch);
        FastVecSub(offset, g_camera_l00_position, pos);
        vec_scale_to_length(offset, offset, 0.3f);
        FastVecAdd(pos, pos, offset);
        speed = math_random_float_range(25000.0f, 50000.0f);
        point[0] = pos[0] + math_random_signed_float_range(0.0f, 0.02f);
        point[1] = pos[1] + math_random_signed_float_range(0.0f, 0.02f);
        point[2] = pos[2] + math_random_signed_float_range(0.0f, 0.02f);
        if (mode)
            part_spawn_spinning_particle(speed, 0.1f, point, velocity, 0x78ffffff, 0x101e1e1e, math_random_int_range(10, 20), 1, 1, -1, 1);
        else
            part_spawn_spinning_particle(speed, 0.1f, point, velocity, 0x78ffffff, 0x101e1e1e, math_random_int_range(25, 60), 1, 1, -1, 1);
    }
}

extern VecQuad g_hero_l00_position;
extern void func_00310440(char *arg);
extern int func_002DE4B0(void *a, void *b, int c, void *d, int e);
extern void func_0035F450(int a, int b, void *c, int d);


/* shared native body of family af5b3bc3a678ed5c */
/* Sets the starting values of a new object the first time it runs. */
void moby_init_first_frame(char *object)
{
    Moby *o = object;
    ChargingWeaponVars *q = o->pvars;

    if (o->state)
        return;

    q->timer_08 = 64;
    q->timer_10 = 50;
    q->cooldown = 0;
    q->unk_0C = -1;
    q->is_charging = 0;
    o->state = 1;
    q->rumble = -1;

    o->scale = o->pclass->scale * 0.8f;
}
