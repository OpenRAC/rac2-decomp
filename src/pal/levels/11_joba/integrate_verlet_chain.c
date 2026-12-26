/* func_PAL_L11_0043D438, the PAL copy of func_L11_00437EA8: the same C with gravity -1/720 per
   frame squared becomes -1/500. */
#include "common.h"
#include "structs/voice.h"
#include "structs/vector.h"
typedef struct RotorPath {
    int count;
    char pad04[12];
    float points[0][4];
} RotorPath;

typedef struct RotorState {
    /* 0x000 */ char pad00[0x35];
    /* 0x035 */ u8 f35;
    /* 0x036 */ char pad36[0x1A];
    /* 0x050 */ float aim[4];
    /* 0x060 */ int f60;
    /* 0x064 */ char pad64[0x9C];
    /* 0x100 */ float points[13][4];
    /* 0x1D0 */ float old_points[13][4];
    /* 0x2A0 */ char pad2A0[0x10];
    /* 0x2B0 */ int choices[4][4];
    /* 0x2F0 */ char pad2F0[0x30];
    /* 0x320 */ int path_index;
    /* 0x324 */ RotorPath *path;
    /* 0x328 */ char pad328[8];
    /* 0x330 */ int records[10];
    /* 0x358 */ int linked;
    /* 0x35C */ char pad35C[0xC];
    /* 0x368 */ int projectile_class;
    /* 0x36C */ char pad36C[4];
    /* 0x370 */ s16 path_point;
    /* 0x372 */ char pad372[2];
    /* 0x374 */ s16 projectile_index;
    /* 0x376 */ s16 projectile_delay;
    /* 0x378 */ s16 rope_count;
    /* 0x37A */ u16 toggle;
    /* 0x37C */ char pad37C[4];
    /* 0x380 */ u8 disabled[10];
} RotorState;

typedef struct RotorAxis {
    float x, y, z;
    int w;
} RotorAxis;

typedef struct RotorObject {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ float pos[4];
    /* 0x20 */ u8 mode;
    /* 0x21 */ char pad21[0x13];
    /* 0x34 */ u16 flags;
    /* 0x36 */ char pad36[0x32];
    /* 0x68 */ RotorState *state;
    /* 0x6C */ char pad6C[0x4C];
    /* 0xB8 */ int fB8;
    /* 0xBC */ char padBC[4];
    /* 0xC0 */ RotorAxis basis[3];
} RotorObject;

extern SoundVoices g_sound_state;
extern void func_3739C0(int);
extern float IntToFloat(int);
extern float math_lerp_float(float, float, float);

extern int g_moby_l11_table __attribute__((sda));


extern void FastVecSub(void *, const void *, const void *);
extern void FastVecAdd(void *, void *, void *);

static inline void stop_owned_sound(char *state, char *p)
{
    int slot = *(int *)(state + 0x14);

    if (slot != -1) {
        VoicePoolRow *e = VOICE_ROW(slot);

        if ((char *)e->voice.moby == p && e->voice.state)
            func_3739C0(slot);
    }
    *(int *)(state + 0x14) = -1;
}

extern void vec_clear_128(void *);
extern void FastVecScale(void *, void *, float);


/* Advances the thirteen chain points one Verlet step: each moves by its damped displacement
   from its old position plus a small downward pull, and the old position takes the point's
   previous value. The damping blends 0.97 to 0.98 with the count at 0x378. */
void IntegrateVerletChain_pal(void *object)
{
    RotorObject *obj = object;
    RotorState *state = obj->state;
    float (*pos)[4];
    float (*old)[4];
    Vec4 saved;
    Vec4 delta;
    Vec4 gravity;
    float t;
    float damping;
    int i;

    vec_clear_128(&gravity);
    pos = state->points;
    old = state->old_points;
    gravity.f[2] = -1.0f / 500.0f;

    t = IntToFloat(state->rope_count);
    damping = math_lerp_float(0.97f, 0.98f, (t -= 2.0f) / IntToFloat(8));

    for (i = 12; i >= 0; i--, pos++, old++) {
        qcopy(&saved, pos);
        FastVecSub(delta.f, *pos, *old);
        FastVecScale(&delta, &delta, damping);
        FastVecAdd(pos, pos, &delta);
        FastVecAdd(pos, pos, &gravity);
        qcopy(old, &saved);
    }
}

#define STORED_RECORD(index) \
    ((RotorObject *)(((index) << 8) + D_L11_001B359C))
#define LISTED_STORE(obj, i) STORED_RECORD((obj)->state->records[i])
