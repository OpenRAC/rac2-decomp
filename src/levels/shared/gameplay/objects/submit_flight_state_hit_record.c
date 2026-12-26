#include "common.h"
#include "structs/moby.h"
#include "pvars/homing_projectile4467.h"
#include "structs/hit_info.h"

extern f32 g_homing_hit_value_b __attribute__((sda));
extern f32 g_homing_hit_value_a __attribute__((sda));
extern f32 g_homing_speed_alt __attribute__((sda));
extern f32 g_homing_speed_normal __attribute__((sda));

typedef struct { f32 a, b, c, d; } HitVector;

typedef struct {
    HitVector v;
    s32 s10;
    s32 s14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 s20;
} FlightHitRecord;

extern void vec_scale_to_length(FlightHitRecord *a, FlightHitRecord *b, f32 c);
extern int coll_process_hit(char *a, s32 b, s32 c, FlightHitRecord *d, f32 e);

/* Build and submit the projectile hit record from its owner and flight state. */
void SubmitFlightStateHitRecord(Moby *owner, HomingProjectile4467Vars *state, char *position)
{
    FlightHitRecord t;
    u16 id;

    t.s14 = 0x810000;
    t.s10 = owner;
    if (state->is_fast)
        t.f1C = g_homing_hit_value_b;
    else
        t.f1C = g_homing_hit_value_a;
    t.s20 = 1;
    qcopy(&t.v, state);
    vec_scale_to_length(&t, &t, 1.0f);
    id = (u16)owner->oclass;
    t.v.d = HIT_PUSH_MARK;
    t.b18 = 3;
    t.b19 = 2;
    t.h1A = id;
    coll_process_hit(position, 1, (s32)state->owner, &t,
                  state->is_fast ? g_homing_speed_alt : g_homing_speed_normal);
}
