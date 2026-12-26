#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ConsoleVars {
    /* 0x00 */ u8 pad_00[0x100];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 pad_104[0x2];
    /* 0x106 */ u16 unk_106;
} ConsoleVars;

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoObjectStoreVars {
    /* 0x00 */ u8 pad_00[0xA0];
    /* 0xA0 */ s32 mode;
} EndakoObjectStoreVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AttachedEffectVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} AttachedEffectVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BreakOnVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} BreakOnVars;

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoObjectRestoreVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 unk_2C;
} EndakoObjectRestoreVars;

extern void moby_set_state(char *a0, s32 a1, s32 a2);
extern void func_324168(s32 a0, s32 a1);
extern void func_30D710(s32 a0, s32 a1);
extern void func_32C010();
extern void func_32C328(char *a0, char *a1, s32 a2);
extern void *func_31DD78(char *a0, s32 a1, s32 a2);
extern s32  func_32AB10(char *a0);
extern s32  func_360A80(s32 a0, s32 a1, char *a2);
extern void func_311758(void *a0);
extern void part_emit_debris_burst(char *a0);
extern void func_31B920(char *a0, s32 a1, s32 a2);
extern f32  func_31BAE8(f32 a0, f32 a1);
extern f32  func_2F0000(f32 a0, f32 a1);
extern char g_sound_l03_slot_table[];
extern s32  func_312898(s32 a0, s32 a1, void *a2);
extern void func_2EEFE0(char *a0, char *a1, void *a2);
extern u8  *g_moby_record_base;
extern u8   g_clank_scene_done_flag;
extern void func_2BEE78(char *a0, char *a1, s32 a2, s32 a3);
extern void func_2B8300(s32 a0, s32 a1, char *a2);
extern void func_43B870(s32 a0);
extern void func_32F140(s32 a0, s32 a1);
extern u8   g_remote_view_done_flag;
extern u8   g_barlow_hint_inside_flag;
extern u8   g_unused_byte_c;
extern u8   g_unused_byte_a;
extern u8   g_unused_byte_d;
extern u8   g_unused_byte_b;
extern u8   g_unused_byte_e;
extern void func_2B8510(s32 a0);
extern void func_313378(s32 a0);
extern void func_359FD0(char *a0, char *a1);
extern void func_30D710(s32 a0, s32 a1);
typedef int TI128 __attribute__((mode(TI)));






/* func_L03_003C6208 is defined in L03_003C6208-g8.c. */

/* func_L03_003C6A28 is defined in L03_00399230-6a28-g8.c. */

/* func_L03_003C6E50 is defined in L03_003C6E50-g8.c. */

/* func_L03_003C7018 is defined in L03_003C7018-menu.c. */

/* func_L03_003C72A8 is defined in L03_003C72A8-g8.c. */

/* Starts the console's remote view: clears its counters and moves it to state 2. */
void console_start_remote_view(Moby *moby)
{
    ConsoleVars *vars = moby->pvars;

    vars->unk_106 = 0;
    vars->unk_100 = 0;
    moby->flags |= 0x400;
    moby_set_state(moby, 2, -1);
    moby->ray_collision = 0;
}

/* Marks the console as finished with its remote view. */
void console_end_remote_view(Moby *moby)
{
    ConsoleVars *vars = moby->pvars;

    vars->unk_106 = 1;
    moby->ray_collision = 1;
}

/* func_L03_003C7AA0 is matched in its own unit, src/levels/03_endako/moby_copy_position_and_height.c (-frac2-qcopy). */

/* func_L03_003C7AC0 is matched in its own unit, src/levels/03_endako/held_platform_move_by_input.c (-G8). */

/* func_L03_003C7E20 is matched in its own unit, src/levels/03_endako/explosive_crate_update.c (-G8). */

/* Builds the object's mode record: the private block gets the mode at +0xA0,
   the mode record is made from the caller's +0x10 and the object is released.
   The mode is kept in $v0 across the call, so the store lands in the call's
   delay slot. */
/* Stores a mode in the object, builds its mode record and then releases the object. */
void object_store_mode_release(Moby *moby, s32 mode)
{
    char buf[0x10];
    EndakoObjectStoreVars *vars = moby->pvars;

    vars->mode = mode;
    func_312898(mode, 2, buf);
    func_2EEFE0((char *)vars + 0x90, moby->position, buf);
    func_31B920(moby, 2, -1);
}

/* func_L03_003C8660 is matched in its own unit, src/levels/03_endako/moby_start_fall_state.c (-frac2-qcopy). */

/* func_L03_003C8698 is defined in L03_003C8698.c. */

/* func_L03_003CA938 lives in the -G8 sibling L03_00399230-g8.c. */


/* func_L03_003CAD78 is defined in L03_003CAD78-g8.c. */

/* func_L03_003CB398 is defined in L03_003CB398-g8.c. */

/* func_L03_003CBC40 is defined in L03_003CBC40-g8.c. */

/* Picks the actor's next motion slot: case 0 draws a random turn rate, case 1
   re-checks the 0x70-stride table entry before refreshing the aim. */
/* Turns a spinning object toward a random heading and keeps its sound playing while it is active. */
void ant_ring_update(char *moby)
{
    Moby *self = moby;
    char *vars = self->pvars;

    switch (self->state) {
    case 0:
        func_31B920(self, 1, -1);
        *(f32 *)(vars + 4) = func_31BAE8(60.0f, 90.0f) * 0.000290888245f;
        *(s32 *)(vars + 8) = -1;
        break;
    case 1: {
        s32 active = *(s32 *)vars;

        if (active != 0) {
            char *sound_slot = g_sound_l03_slot_table + *(s32 *)(vars + 8) * 0x70;

            if (*(char **)(sound_slot + 0x88) != self || *(u8 *)(sound_slot + 0x74) == 0)
                *(s32 *)(vars + 8) = func_360A80(0, 4, self);
        }
        self->rot[2] = func_2F0000(self->rot[2],
            *(f32 *)(vars + 4));
        break;
    }
    }
}

/* func_L03_003CBE58 lives in the -G8 sibling L03_00399230-g8.c (it reads $gp-relative floats). */

/* func_L03_003CF0C0 is defined in L03_003CF0C0-g8.c. */

/* Tells whether the object is in state 2, 3 or 4. */
s32 actor_is_in_states_two_to_four(Moby *moby)
{
    return (u8)(moby->state - 2) < 3;
}

/* func_L03_003CF7C8 is in L03_003CF7C8.c. */

/* Sets up an object on its first frame and then keeps updating its attached effect. */
void attached_effect_update(Moby *moby)
{
    AttachedEffectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vars->unk_5C |= 1;
        func_32C010(moby, (char *)vars + 0x60, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        func_32C328(moby, (char *)vars + 0x60, 0);
        break;
    }
}

/* func_L03_003D0300 is defined in L03_003D0300-g8.c. */

/* Waits until the object is hit or triggered, then runs its break routine and releases it. */
void break_on_hit_update(Moby *moby)
{
    BreakOnVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vars->unk_5C |= 8;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        char *hit = (char *)func_31DD78(moby, 0x10000, 0);
        s32 hit_moby;

        if (func_32AB10(moby) != 0
            || (hit != 0 && (hit_moby = *(s32 *)(hit + 0x20)) != 0
                && *(s16 *)(hit_moby + 0xAA) == 0xB1B /* moby class 2843 */)) {
            part_emit_debris_burst(moby);
            func_360A80(0, 0, moby);
            func_311758(moby);
        } else {
            moby->hit_slot = 0xFF;
        }
        break;
    }
    }
}

/* func_L03_003D11E0 is in L03_003D11E0-g8.c. */

/* func_L03_003D1548 is in L03_003D1548-g8.c. */

/* func_L03_003D19C8 is in L03_003D19C8-g8.c. */


/* Ends a scripted scene: restores the linked object so it shows and can be hit again. */
void object_restore_linked_after_scene(Moby *moby)
{
    EndakoObjectRestoreVars *vars = moby->pvars;

    func_324168(vars->unk_18, vars->unk_1C);
    func_30D710(0, -1);
    *(u16 *)(vars->unk_2C + 0x34) |= 0x41;
    *(u16 *)(vars->unk_2C + 0x34) &= ~0x1000;
    *(s32 *)(vars->unk_2C + 0x98) = 0;
    *(u16 *)(vars->unk_2C + 0x96) = 0;
}

/* func_L03_003D2018 is defined in L03_003D2018.c. */

extern u8 *D_L03_001B2A1C_tbl[] __asm__("D_L03_001B2A1C") __attribute__((sda));

/* Cleans up when the remote view ends: gives control back to the player and resets the camera. */
void console_remote_view_cleanup(char *moby)
{
    Moby *self = moby;
    char *vars = self->pvars;
    Hero *hero;
    void *linked;

    func_2B8510(0);
    hero = &g_hero;
    hero->pack_disabled = 0;
    func_313378(self->mission);
    g_remote_view_done_flag = 1;
    /* Resident bytes shared by all programs, written at their constant addresses
       (retail's lui $at,0x1A; sb form), as in 0033CB18.c. */
    *(u8 *)0x001A7B32 = 1;
    *(u8 *)0x001A7AFB = 1;
    *(u8 *)0x001A7B33 = 1;
    *(u8 *)0x001A7AFC = 1;
    *(u8 *)0x001A7B34 = 1;
    *(u8 *)0x001A7AFA = 1;
    func_2BEE78(self->position, self->rot, 0, 1);
    linked = *(void **)(vars + 0x2C);
    if (linked != 0) {
        func_311758(linked);
    }
    func_311758(D_L03_001B2A1C_tbl[0] + (*(s32 *)vars << 8));
    self->glow_color = 0x80468CDC;
    func_32F140(*(s32 *)(vars + 0x24), -1);
    func_359FD0(&hero->motion, hero->motion.rot);
    func_30D710(0, -1);
}

/* func_L03_003D22C8 is defined in L03_00399230-g8.c. */

/* func_L03_003D2518 is defined in L03_003D2518.c. */


/* Spawns object class 0xB1B owned by `owner` and fills its 0x10E state record. */
extern void func_002A0F48(void *);

/* Creates an object of moby class 0xB1B at position, fully opaque and owned by owner. Its
   private data gets the two vectors (callers pass a velocity for both), z, y and x at +0x64 to
   +0x6C, 0x10E at +0x70 and the bytes a, b, c and c again from +0x75. Returns the object, or 0
   if none could be made. */
u8 *object_spawn_and_init(char *owner, void *position, void *velocity, void *second_velocity,
                        u8 a, u8 b, u8 c, f32 x, f32 y, f32 z)
{
    Moby *object;
    u8 *pvars;

    object = CreateMoby(0xB1B /* moby class 2843 */);
    if (object != 0) {
        qcopy(object->position, position);
        object->update_dist = object->draw_dist = 0xFF;
        object->scale = 0.015f;
        object->parent = owner;
        object->state = 0;
        pvars = object->pvars;
        qcopy(pvars, velocity);
        qcopy(pvars + 0x10, second_velocity);
        *(f32 *)(pvars + 0x64) = z;
        pvars[0x75] = a;
        pvars[0x76] = b;
        pvars[0x77] = c;
        pvars[0x78] = c;
        *(f32 *)(pvars + 0x68) = y;
        *(f32 *)(pvars + 0x6C) = x;
        *(s32 *)(pvars + 0x70) = 0x10E;
        func_002A0F48(object);
    }
    return object;
}

/* func_L03_003E1C88 is defined in L03_00399230-1c88-g8.c. */
