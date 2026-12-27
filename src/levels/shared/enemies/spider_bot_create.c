#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

/* spider_bot_create is a unit of its own: it needs the opt-in quadword-copy profile and
   its scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which
   give retail's grouped `lq`/`sq` with register addresses and keep the instructions
   around the copy on their own side of it.  The unit is a -G8 one: the body reaches the
   level's globals through $gp. */


extern char *g_spider_bot_moby __attribute__((sda));
extern int g_object_effect_slot;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x48];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0xC];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ f32 unk_7C;
} SpiderBotCreateVars;

/* Looks the actor up, resets its two state fields, copies the two 16-byte vectors it was
   given, then sets the record's vector and flags. */
/* Creates the Turret Spider Bot (moby class 3705) at the given position with the given starting speed, and returns it. */
char *spider_bot_create(char *position, char *velocity)
{
    Moby *obj = CreateMoby(MOBY_CLASS_TURRET_SPIDER_BOT);
    SpiderBotCreateVars *rec;
    int iv;
    unsigned short v;

    if (obj != 0) {
        rec = obj->pvars;

        v = 0xFF;
        obj->draw_dist = v;
        obj->update_dist = v;
        vec_copy(obj->position, position);
        vec_copy(rec, velocity);

        obj->scale = obj->scale * 0.25f;
        obj->flags = obj->flags | MOBY_OWN_MATRIX;
        obj->state = 0;

        obj->rot[0] = g_hero.motion.rot[0];
        obj->rot[1] = g_hero.motion.rot[1];
        obj->rot[2] = g_hero.motion.rot[2];
        euler_rotation_basis(obj->rot_rows, obj->rot);

        rec->unk_5C = 0x7F000000;
        g_spider_bot_moby = obj;
        iv = slot_alloc_for_object(obj, 0);
        rec->unk_6C = iv;
        rec->unk_70 = slot_alloc_for_object(obj, 4);
        rec->unk_74 = slot_alloc_for_object(obj, 3);

        vec_clear_128(&rec->unk_10);
        rec->unk_10 = 1.0f;
        vec_copy((u8 *)rec + 0x20, &rec->unk_10);

        g_object_effect_slot = part_alloc_effect_slot(obj, 0, 1.0f, 1.0f, 1.0f);
        rec->unk_7C = 1.75f;
        refresh_moby_spatial_bounds(obj);
    }
    return obj;
}
