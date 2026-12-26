#include "include_asm.h"
#include "common.h"
#include "pvars/charge_boots_pickup.h"
#include "pvars/charging_weapon.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern void moby_set_state(char *arg, int mode, int value);

extern void func_L00_003FF7B8_1(char *arg);

extern void glow_ring_effect_update(char *arg);

extern float func_00282E80_3(char *arg, char *table);

extern float func_00282C48_10(float value);

extern void value_set_entry_by_index(int arg, int value);

extern void help_unlock_entry(int arg);

extern int moby_handle_request_slot_state(int arg);

extern void func_0029F338_4(char *arg);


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
        if (g_action_flag != 0 && object->unk_44 != 0) {
            func_0029F338_4((char *)object->unk_44);
            func_0029F338_4(arg);
            return;
        } else {
            moby_set_state(arg, 1, -1);
            func_L00_003FF7B8_1(arg);
        }
        break;
    case 1:
        glow_ring_effect_update(arg);
        if (func_00282E80_3(arg->position, &g_hero.motion) < 2.0f) {
            if (func_00282C48_10(arg->position[2] - g_hero.motion.pos[2]) < 2.0f) {
                value_set_entry_by_index(4658, -1);
                help_unlock_entry(54);
                moby_handle_request_slot_state(54);
                if (object->unk_44 != 0) {
                    func_0029F338_4((char *)object->unk_44);
                    func_0029F338_4(arg);
                    return;
                }
                object->unk_40 = 120;
            }
        }
        break;
    }
}

/* func_L00_003FFBA0 is defined in L00_003FFBA0-g8.c. */


/* func_L00_004005B0 is matched in L00_004005B0-g8.c (a -G8 unit built with -frac2-qcopy
   -frac2-qcopy-barrier). */



/* func_L00_00401168 is defined in L00_00401168-basis-g8.c. */

/* func_L00_00401668 is defined in L00_00401668-ground-g8.c. */


/* func_L00_00402068 is defined in L00_003FFA70-ring-g8.c. */

/* func_L00_004029E8 is matched in L00_003FFA70-g8.c. */


extern void part_draw_spinning_billboard_pair(void *obj, float f, void *p, void *q);
typedef struct __attribute__((packed)) { unsigned char b[8]; } Blob8;
extern Blob8 g_object_effect_blob __attribute__((nosda));

/* Passes the object to a shared effect routine when it has been set up, with an extra value when a second field is set. */
void object_run_effect_if_active(char *arg)
{
    int *o = *(int **)(arg + 104);
    if (o[9] != 0) {
        if (o[11] == 0) {
            part_draw_spinning_billboard_pair(o, 1.0f, (char *)o + 16, 0);
        } else {
            Blob8 tmp = g_object_effect_blob;
            part_draw_spinning_billboard_pair(o, 1.0f, (char *)o + 16, &tmp);
        }
    }
}

/* func_L00_00402E50 is defined in L00_003FFA70-wander-g8.c. */

/* func_L00_00403730 is defined in L00_00403730.c. */

extern int g_sheep_active_list_last __attribute__((nosda));

extern int g_sheep_active_list[] __attribute__((sda));

/* clears the 16 words ending at D_L00_001B2C6C, from the top down */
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

/* func_L00_00403CB8 is matched in its own unit, src/levels/shared/gameplay/objects/sheep_add_to_active_list.c (default flags). */

extern void func_002EE108(char *a, int *b, char *c);
extern void func_0037F9A0(char *a, char *b);
extern void func_0037E1D8(int a, int *b, int c);
extern int func_002EDD48(char *a);
extern void func_002E6EF8(void (*f)(char *), char *arg);
extern void func_0037E1B8(int a);
extern void func_00310440(char *arg);
extern void smoky_spark_effect_update(char *arg);
extern void sheep_shot_resolve_hit(char *arg, void *p);

/* func_L00_00403D58 is matched in L00_003FFA70-qcopy.c (built with -frac2-qcopy
   -frac2-qcopy-barrier). */

/* func_L00_00403F90 is matched in L00_00403F90.c. */

/* func_L00_00404168 is matched in L00_00404168-por.c (-frac2-zero-ti-por). */

extern char *blue_explosion_spawn(void *pos, int a, int b, int c, int d, int e, int f, int g, int h,
                              int k, float scale);
extern float math_random_float_range(float lo, float hi);
extern float math_random_angle(void);
extern float math_random_signed_float_range(float a, float b);
extern int math_random_int_range(int lo, int hi);
extern void vec_build_spherical_offset(void *out, float x, float y, float z);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecAdd(void *out, void *a, void *b);
extern void vec_scale_to_length(void *out, void *a, float scale);
extern void *part_spawn_spinning_particle(void *pos, void *velocity, float speed, float size,
                              unsigned int colour, unsigned int colour2, int life, int a, int b,
                              int c, int d);
extern char g_camera_l00_position[];

/* one func_L00_00418730 effect at pos, then two func_L00_0033E888 particles with random
   velocities; before each, pos moves 0.3 of the way towards D_L00_001B8DC0 (FastVecSub,
   scale, FastVecAdd) */
/* Makes a small burst of sparks at a spot, used when a sheep shot hits something. */
void sheep_shot_spawn_hit_sparks(float *pos, int unused, int mode)
{
    float velocity[4], offset[4], point[4];
    float pitch, heading, speed;
    int i;

    blue_explosion_spawn(pos, 0, 15, 10, 0, 20, 0, 0, 1, 0, 0.1f);
    for (i = 0; i < 2; i++) {
        pitch = math_random_float_range(-0.9599312f, -1.3962636f);
        heading = math_random_angle();
        speed = math_random_float_range(0.0f, 0.5f);
        vec_build_spherical_offset(velocity, speed * 0.016666668f, heading, pitch);
        FastVecSub(offset, g_camera_l00_position, pos);
        vec_scale_to_length(offset, offset, 0.3f);
        FastVecAdd(pos, pos, offset);
        speed = math_random_float_range(25000.0f, 50000.0f);
        point[0] = pos[0] + math_random_signed_float_range(0.0f, 0.02f);
        point[1] = pos[1] + math_random_signed_float_range(0.0f, 0.02f);
        point[2] = pos[2] + math_random_signed_float_range(0.0f, 0.02f);
        if (mode)
            part_spawn_spinning_particle(point, velocity, speed, 0.1f, 0x78ffffff, 0x101e1e1e,
                              math_random_int_range(10, 20), 1, 1, -1, 1);
        else
            part_spawn_spinning_particle(point, velocity, speed, 0.1f, 0x78ffffff, 0x101e1e1e,
                              math_random_int_range(25, 60), 1, 1, -1, 1);
    }
}

/* func_L00_004045E8 is defined in L00_004045E8.c. */

/* func_L00_00404B48 is defined in L00_00404B48-g8.c. */

extern VecQuad g_hero_l00_position;
extern void func_00310440(char *arg);
extern int func_002DE4B0(void *a, void *b, int c, void *d, int e);
extern void func_0035F450(int a, int b, void *c, int d);

/* func_L00_00404DD8 is matched in L00_003FFA70-qcopy.c (built with -frac2-qcopy
   -frac2-qcopy-barrier). */

/* func_L00_00404ED8 is defined in L00_00404ED8-g.c. */


/* func_L00_00405808 is defined in L00_00405808-g8.c. */

/* func_L00_00406040 is defined in L00_00406040-g8.c. */



/* func_L00_00406FB0 is defined in L00_00406FB0-g8.c. */


/* func_L00_004079C8 is defined in L00_004079C8-g64.c. */

/* func_L00_00407C18 is defined in L00_00407C18-g64.c. */

/* func_L00_00407E38 is defined in L00_00407E38-g8.c. */

/* func_L00_00408E58 is defined in L00_003FFA70-reaction-g8.c. */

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
    q->unk_00 = 0;
    q->unk_0C = -1;
    q->unk_14 = 0;
    o->state = 1;
    q->unk_18 = -1;

    o->scale = *(float *)((int)((u8 *)o->pclass) + 36) * 0.8f;
}


/* func_L00_00409558 is in L00_00409558-g8.c. */
