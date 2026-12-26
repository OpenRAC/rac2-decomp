#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"


extern int hero_pick_linked_anim_pair(int, int *, int *);

/* Frozen Batch A A14-struct-2field-20; acknowledged claim 3e0e0bb01b3da304ddd50c7212de48bebcbf96d3b2d117369779044d96f69b21. */
typedef unsigned int BatchA_A14_u32;

typedef struct { unsigned char pad[0x2494]; BatchA_A14_u32 a; BatchA_A14_u32 b; } BatchA_A14_S;


typedef struct { short key; short val; } Entry;


/* Measured partial layouts; original type and game roles are unknown. */







typedef struct { u8 prefix[0x34]; unsigned short flags; } FlagPairObjectView;


/* Guards three fields of a level state block, calls one helper with two stack outputs, then copies a shared float into offset 72 of two optional objects. */
void hero_update_linked_object_clock(void)
{
    Hero *level = &g_hero;
    int animA;
    int animB;
    int *linkedObj;

    if (level->vehicle_mode != HERO_AS_RATCHET)
        return;
    if (level->items[3].state != HERO_ITEM_READY)
        return;
    if (hero_pick_linked_anim_pair(*(unsigned char *)((int)level->moby + 67), &animA, &animB) == 0)
        return;
    linkedObj = (int *)(int)level->items[3].moby;
    if (linkedObj != 0)
        *(float *)((char *)linkedObj + 72) = level->anim_speed;
    linkedObj = (int *)(int)level->items[3].moby2;
    if (linkedObj != 0)
        *(float *)((char *)linkedObj + 72) = level->anim_speed;
}

/* A14-struct-2field-20 freshly exact-verified under family reservation */
void hero_clear_anim_flags(void) {
    ((BatchA_A14_S *)&g_hero)->a = 0;
    ((BatchA_A14_S *)&g_hero)->b = 0;
}

/* shared native body of family c68ad20a */
/* Looks up a key in the current table and gives back its value. Returns 1 when found, otherwise 0. */
int hero_lookup_anim_by_key(int key, int *out)
{
    Entry *table = *(Entry * *)((char *)&g_hero + 0x2498);
    Entry *entry;

    if (table == 0)
        return 0;
    if (table->key == -1)
        goto notfound;
    entry = table;
    for (;;) {
        if (key == entry->key) {
            *out = entry->val;
            return 1;
        }
        entry++;
        if (entry->key == -1)
            goto notfound;
    }
notfound:
    *out = 0;
    return 0;
}

/* The resident block this reads its state from. */

extern void anim_start_blended(void *, int, int, int);

/* Routes the object the state word names to the mode the helper reports: the helper's value
   and the caller's index are handed over with the caller's float as an int, otherwise the
   object's own flag picks the fixed mode 7. Same two gates as its sibling below. */
void hero_start_linked_object_anim(int seq, int frame, float speed)
{
    Hero *base = &g_hero;
    int animId;

    if ((int)base->linked_moby == 0)
        return;
    if (*(int *)((char *)(u8 *)base + 0x2498) == 0)
        return;
    if (hero_lookup_anim_by_key(seq, &animId) != 0) {
        anim_start_blended(base->linked_moby, animId, frame, (int)speed);
    } else if (base->linked_moby->next_seq != 0) {
        anim_start_blended(base->linked_moby, 0, 0, 7);
    }
}

/* Publishes the resident clock into the object the state word names, once the state word and
   the second gate are both set and the helper accepts the object's key. */
void hero_sync_linked_object_clock(void)
{
    Hero *base = &g_hero;
    int animId;
    int linkedObj;

    if ((int)base->linked_moby == 0)
        return;
    if (*(int *)((char *)(u8 *)base + 0x2498) == 0)
        return;
    if (hero_lookup_anim_by_key(base->moby->next_seq, &animId) == 0)
        return;
    linkedObj = (int)base->linked_moby;
    *(float *)(linkedObj + 0x48) = base->anim_speed;
}


/* func_L00_002D2168 is in L00_002D1ED8-g8.c. */


/* updates the resident selection and index after validating the selected table entry */
void hero_select_anim_frame(s32 selected, s32 index) {
    if (selected >= 0) {
        Moby *object = g_hero.moby;
        s32 offset = object->next_seq * 4;
        u8 *table = object->pclass;
        u8 *entry = *(u8 **)(table + offset + 0x48);
        if (index < entry[0x10]) {
            g_hero.anim_loop_frame = selected;
            g_hero.queued_anim_frame = index;
        }
    }
}

/* Marks no slot as running and parks the cursor past the end of the list. */
void hero_clear_queued_anim(void) {
    Hero *hero = &g_hero;
    hero->anim_loop_frame = -1;
    hero->queued_frame_request = 0;
}

/* The resident word published below. */

/* Publishes the argument into the resident word, with 0xFFFFFFFF becoming 5. */
void hero_set_anim_mode(int value)
{
    if (value == -1)
        value = 5;
    g_hero.queued_frame_request = value;
}


/* func_L00_002D2E68 is in L00_002D1ED8-scan-g8.c. */

/* shared native body of family ea34650e369e */
/* Clears the flag bit on the hero and its attached objects, and sets other bits on them in some special cases. */
void hero_clear_objects_flag_bit(void)
{
    Hero *hero = &g_hero;
    Moby *obj;
    int i;

    obj = hero->own_moby;
    obj->flags &= ~MOBY_HIDDEN;

    for (i = 0; i < 7; i++) {
        obj = *(char **)((char *)(u8 *)hero + 4640 + i * 80);
        if (obj != 0)
            obj->flags &= ~MOBY_HIDDEN;
        obj = *(char **)((char *)(u8 *)hero + 4644 + i * 80);
        if (obj != 0)
            obj->flags &= ~MOBY_HIDDEN;
        obj = *(char **)((char *)(u8 *)hero + 4648 + i * 80);
        if (obj != 0)
            obj->flags &= ~MOBY_HIDDEN;
    }

    if (1) {
        Hero *heroBlock = &g_hero;
        obj = heroBlock->items[3].glow_moby;
        if (obj != 0)
            obj->flags &= ~MOBY_HIDDEN;
    }

    if (1) {
        Hero *heroBlock = &g_hero;
        if (heroBlock->vehicle_mode == HERO_AS_CLANK) {
            heroBlock = &g_hero;
            obj = heroBlock->antenna_moby;
            if (obj != 0)
                obj->flags &= ~MOBY_HIDDEN;
        }
    }

    if (1) {
        Hero *heroBlock = &g_hero;
        if (heroBlock->pack_disabled != 0 || heroBlock->state.control_mode == 31) {
            heroBlock = &g_hero;
            obj = heroBlock->items[3].moby;
            if (obj != 0)
                obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            heroBlock = &g_hero;
            obj = heroBlock->items[3].moby2;
            if (obj != 0)
                obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            heroBlock = &g_hero;
            obj = heroBlock->items[3].glow_moby;
            if (obj != 0)
                obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
    }

    if (1) {
        Hero *heroBlock = &g_hero;
        if ((heroBlock->hide_wrench != 0 && heroBlock->items[0].item_id == ITEM_WRENCH) ||
            heroBlock->hide_item != 0) {
            Hero *heroBlock2 = &g_hero;
            obj = heroBlock2->items[0].moby;
            if (obj != 0)
                obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
    }
}

/* Set bit0 of the primary object's halfword flags and of the optional secondary object's flags */
void hero_set_pair_flag_bit(void) {
    Hero *root = &g_hero;
    FlagPairObjectView *primary = root->moby;
    FlagPairObjectView *secondary;
    primary->flags |= 1;
    secondary = *(FlagPairObjectView * *)((char *)(u8 *)root + 0x1860);
    if (secondary) secondary->flags |= 1;
}

/* Clear bit0 of the primary object's halfword flags and of the optional secondary object's flags */
void hero_clear_pair_flag_bit(void) {
    Hero *root = &g_hero;
    FlagPairObjectView *primary = root->moby;
    FlagPairObjectView *secondary;
    primary->flags &= ~1;
    secondary = *(FlagPairObjectView * *)((char *)(u8 *)root + 0x1860);
    if (secondary) secondary->flags &= ~1;
}


/* The matrix the level state keeps 0x90 bytes in; the state itself is 0x90 below it. */

extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern void vec_clear_128(void *);
extern void transform_vector(void *, void *, void *);
extern void euler_to_matrix(void *, void *);


/* Rotates the level state's aim vector: the two angles of the state's yaw and pitch
   drive two matrix builds, and the state's own vector is transformed between them. */
float hero_compute_aim_angle(void)
{
    VecQuad matrix[4];
    float aimVec[4];
    float rollRot[4];
    float yawRot[4];
    float aimCopy[4];
    float angle;
    char *heroState;

    aimVec[0] = FastCos(0.0f);
    aimVec[1] = FastSin(0.0f);
    aimVec[2] = 0.0f;
    euler_to_matrix(matrix, g_hero.motion.rot);
    transform_vector(aimVec, aimVec, matrix);
    heroState = ((char *)&g_hero + 0x90) - 0x90;

    if (*(float *)(heroState + 0x2A0) != 0.0f || *(float *)(heroState + 0x2A4) != 0.0f) {
        *(VecQuad *)aimCopy = *(VecQuad *)(heroState + 0x2A0);
        vec_clear_128(rollRot);
        vec_clear_128(yawRot);
        angle = fast_arc_tan(*(float *)(heroState + 0x2A0), *(float *)(heroState + 0x2A4));
        rollRot[2] = -angle;
        euler_to_matrix(matrix, rollRot);
        transform_vector(aimVec, aimVec, matrix);
        transform_vector(aimCopy, aimCopy, matrix);
        yawRot[1] = -fast_arc_tan(aimCopy[2], aimCopy[0]);
        euler_to_matrix(matrix, yawRot);
        transform_vector(aimVec, aimVec, matrix);
        rollRot[2] = -rollRot[2];
        euler_to_matrix(matrix, rollRot);
        transform_vector(aimVec, aimVec, matrix);
    }

    return fast_arc_tan(aimVec[0], aimVec[1]);
}
