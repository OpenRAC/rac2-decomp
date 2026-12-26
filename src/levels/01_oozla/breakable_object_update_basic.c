#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BreakableObjectVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 timer;
} BreakableObjectVars;

extern s32 g_oozla_intro_timer SDATA(D_L01_001AEC38);
extern s32 D_L01_001AEC38_1 __asm__("D_L01_001AEC38");
extern s32 g_breakable_count SDATA(D_L01_001B3468);
extern s32 D_L01_001B3468_1 __asm__("D_L01_001B3468");
extern float g_breakable_alpha_check_a __attribute__((sda));
extern float g_breakable_alpha_check_b __attribute__((sda));
extern s32 g_breakable_active_limit __attribute__((sda));
extern char g_zero_l01_vector[] NOT_SDA;

extern s32 fast_dec_word_timer(char *);
extern void DeleteMoby(char *);
extern void moby_set_state(char *, s32, s32);
extern void *moby_get_hit(char *, s32, s32);
extern void part_spawn_masked_debris(char *, s32, char *, float, float, float, float, s32);
extern s32 flag_set_first_pending(char *);
extern int PlayMobySound(s32, s32, char *);
extern void part_spawn_scaled_bolts(char *, s32, float);

/* Counts the objects of its kind: arms on the first tick, waits for the trigger, plays the sound on the third and retires once its timer runs out. */
typedef struct { char pad0[0x31]; u8 active; u16 pad32; u16 flags; char pad36[0x62]; int target; } RetiringObject;
/* Updates a breakable object. It adds itself to a counter on the first tick; once hit it takes
   itself off, throws debris and bolts with a sound, and is retired about 120 frames later. It
   throws the fuller set of debris only while it is flagged at +0x31 and few broken objects are
   still around. */
void breakable_object_update_basic(Moby *obj)
{
    BreakableObjectVars *vars = obj->pvars;

    switch (obj->state) {
    case 0:
        D_L01_001B3468_1 = 0;
        g_oozla_intro_timer = g_oozla_intro_timer + 1;
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (moby_get_hit(obj, 0x04010000, 0) != 0 && *(s32 *)vars == 0) {
            g_oozla_intro_timer = D_L01_001AEC38_1 - 1;
            moby_set_state(obj, 2, -1);
        }
        obj->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        if (obj->in_view != 0 && g_breakable_alpha_check_a < 0.9f && g_breakable_alpha_check_b < 0.9f && g_breakable_count < g_breakable_active_limit)
            part_spawn_masked_debris(obj, 0x7F, g_zero_l01_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        else
            part_spawn_masked_debris(obj, 0xD, g_zero_l01_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        part_spawn_scaled_bolts(obj, 4, 0.0f);
        PlayMobySound(0, 0, obj);
        moby_set_state(obj, 3, -1);
        return;
    case 3:
        if (flag_set_first_pending(obj) != 0) {
            RetiringObject *retiring = (RetiringObject *)obj;
            unsigned int flags = retiring->flags;
            int count;
            retiring->active = 0;
            retiring->target = 0;
            count = D_L01_001B3468_1;
            retiring->flags = flags | 1;
            vars->timer = 0x78;
            D_L01_001B3468_1 = count + 1;
        }
        if (fast_dec_word_timer((char *)vars + 4) != 0) {
            g_breakable_count = g_breakable_count - 1;
            DeleteMoby(obj);
        }
        return;
    }
}
