#include "include_asm.h"
#include "common.h"

/* Small-data sibling of L00_003A8E28.c: the body below reaches the level's
   globals through $gp (the file gets -G8 by its name, see config/cflags.txt). */

extern char g_effect_path_node_table[];

extern unsigned char g_trail_slot_head __attribute__((sda));

extern unsigned char g_trail_slot_tail __attribute__((sda));

extern void func_2EDE88();

typedef int TI128 __attribute__((mode(TI)));

extern float g_moby_offset_x __attribute__((sda));

extern void matrix_mul_vec3(void *, void *, void *);

extern void FastVecAdd(void *, void *, void *);

/* Builds the local vector {scale, 0, 0, 1}, transforms its copy, then adds the object position. */
void moby_transform_offset_to_world(char *moby, char *out)
{
    float rotated[4];
    float offset[4];
    TI128 zero = 0;

    *(TI128 *)offset = zero;
    offset[0] = g_moby_offset_x;
    offset[3] = 1.0f;
    *(TI128 *)rotated = *(TI128 *)offset;
    matrix_mul_vec3(rotated, rotated, moby + 0xC0);
    FastVecAdd(out, rotated, moby + 0x10);
}

/* Resets the two slot cursors, then releases the 256-entry slot table. */
void trail_reset_slots(void)
{
    g_trail_slot_tail = 0;
    g_trail_slot_head = 0;
    func_2EDE88(g_effect_path_node_table, 0x1C00);
}

typedef int Qword __attribute__((mode(TI)));

typedef struct {
    Qword pos;
    Qword a;
    Qword b;
    Qword c;
    Qword d;
    short flag;
    short count;
    float t;
    float u;
    float rate;
} TrailSlot;

typedef struct {
    char pad0[0x18];
    short index;
    short id;
} TrailSource;

typedef struct {
    char pad0[0x10];
    Qword pos;
    char pad20[0x48];
    TrailSource *source;
} TrailActor;

extern float g_trail_time_step __attribute__((sda));
extern float g_trail_u_scroll_step __attribute__((sda));
extern float g_trail_rotation_rate __attribute__((sda));
extern char *level_get_slot_body(int, int);
extern int *level_get_slot_header(int, int);
extern int ref_L00_003A9000_00(void *);
extern void func_2EE3D0(void *, void *, float);
extern void func_2EE108(void *, void *, void *);

/* Moves one trail slot along with its owner and keeps its two spin timers wrapping. */
int trail_update_slot(TrailActor *self)
{
    TrailSource *source = self->source;
    char *base = level_get_slot_body(MOBY_CLASS_PULSE_RIFLE, source->id);
    char *data = base + *level_get_slot_header(MOBY_CLASS_PULSE_RIFLE, source->id);
    TrailSlot *slots = (TrailSlot *)data;
    Qword rot[1];

    if (slots[source->index].flag == 0)
        return 0;
    if (ref_L00_003A9000_00(&slots[source->index].count)) {
        slots[source->index].flag = 0;
        return 0;
    }
    qcopy_nc(&slots[source->index].b, &self->pos);
    slots[source->index].t += g_trail_time_step;
    if (slots[source->index].t >= 4.0f)
        slots[source->index].t -= 4.0f;
    slots[source->index].u += g_trail_u_scroll_step;
    if (slots[source->index].u >= 4.0f)
        slots[source->index].u -= 4.0f;
    func_2EE3D0(rot, source, g_trail_rotation_rate * 0.016666668f);
    func_2EE108(&slots[source->index], &slots[source->index], rot);
    func_2EE108(&slots[source->index].a, &slots[source->index].a, rot);
    return 1;
}

extern short g_fireboot_debris_count_base __attribute__((sda));
extern unsigned char g_fireboot_debris_kind_base __attribute__((sda));
extern int g_frame_l00_counter MACRO_ADDR;
/* One 28-byte entry of the slot table (layout as in L00_003B0CE8-g8.c): used holds the frame it was taken. */
typedef struct { unsigned char pad0[0xC]; int used; unsigned char pad10[4]; unsigned char id[8]; } SlotEntry1270;
/* The hero record: its position at 0x80, the pad buttons word at 0x1230 and the hero moby at 0x2290. */
typedef struct {
    char pad0[0x80];
    float position[4];
    char pad90[0x11A0];
    int buttons;
    char pad1234[0x105C];
    char *moby;
} HeroL00;
extern HeroL00 g_hero_state;
extern int g_pad_pressed_flags NOT_SDA;
extern float g_fireboot_trail_params_a[4];
extern float g_fireboot_trail_params_b[4];
extern void node_free_slot(int);
extern char *RecordHeroTrailNode(void *);
extern int func_001163B0(void);
extern void *part_spawn_debris_two_mode(void *,int,int,int,int,int,void *,float,float);
extern void ref_L00_003B1270_0(int,int,int,void *,int);

/* Releases slot-table entries taken 480 or more frames ago, steps the moby's state 0, 1, 2, and in
   state 2 spawns a particle at the hero when the hero's button word has a bit of D_00138320 set
   (recording it in a new slot when func_L00_003B0DA0 gives one); then hands both slot cursors to
   ref_L00_003B1270_0. */
/* Per-frame update for the Fireboot Weapon moby: spawns trail particles at the hero while the button is held. */
void fireboot_weapon_update(char *moby)
{
    int stop = 0, result;
    short random;
    short random2;
    unsigned char slot;
    char *entry;

    while (!stop && g_trail_slot_tail != g_trail_slot_head) {
        if (g_frame_l00_counter - ((SlotEntry1270 *)g_effect_path_node_table)[g_trail_slot_tail].used < 480)
            stop = 1;
        else
            node_free_slot(g_trail_slot_tail);
    }
    switch ((unsigned char)moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        break;
    case 1:
        moby[0x20] = 2;
        break;
    case 2:
        if (g_pad_pressed_flags & g_hero_state.buttons) {
            entry = RecordHeroTrailNode(g_hero_state.position);
            if (entry) {
                slot = g_trail_slot_head - 1;
                random = g_fireboot_debris_count_base + (func_001163B0() & 7);
                result = part_spawn_debris_two_mode(g_hero_state.position, slot, 0, random, 1, (unsigned char)(g_fireboot_debris_kind_base + (func_001163B0() & 3)), moby, 1, 1);
                *(int *)(entry + 0x10) = result;
            } else {
                random2 = g_fireboot_debris_count_base + (func_001163B0() & 7);
                part_spawn_debris_two_mode(g_hero_state.position, 0, 1, random2, 1, (unsigned char)(g_fireboot_debris_kind_base + (func_001163B0() & 3)), moby, 1, 1);
            }
        }
        break;
    }
    ref_L00_003B1270_0(0x41, 0x41, 0x80000000, g_fireboot_trail_params_a, g_trail_slot_head);
    ref_L00_003B1270_0(0x40, 0x40, 0x80F0F0F0, g_fireboot_trail_params_a, g_trail_slot_head);
    ref_L00_003B1270_0(0x41, 0x51, 0x80000000, g_fireboot_trail_params_b, g_trail_slot_tail);
    ref_L00_003B1270_0(0x40, 0x50, 0x80F0F0F0, g_fireboot_trail_params_b, g_trail_slot_tail);
}

/* Moby index list: entry 0 is the count, entries 1..count index the 256-byte moby array. */
extern short g_moby_link_index_list[];
/* Base of the moby array. */
extern char *g_moby_link_moby_array MACRO_ADDR;
/* Frame counter: an absolute macro load in ordinary flow, a $gp load in a delay slot. */
extern int g_moby_link_frame MACRO_ADDR;
/* Per-row links drawn by func_L00_003ADA30: up to eight mobys and a null terminator. */
extern char *g_moby_link_table[10][9];
typedef struct { char pad[0x18]; char *hit; int count; float point[4]; } CollisionADEA0;
extern CollisionADEA0 g_moby_link_line_hit;
extern void raise_kernel_trap(void);
extern float fast_vec_dist(void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void part_spawn_sparks_between_mobys(void *, void *);
extern void anim_start_blended(void *, int, int, int);
extern int PlayMobySound(int, int, void *);
extern void gfx_add_draw_callback_first(void *, void *);
extern void DrawMobyLinkQuads(char *);

/* Once per frame, links each listed active moby to every other active moby of class 0x81F within
   12 units and in line of sight (up to eight, in the moby's row of ref_L00_003ADEA0_3), registers
   func_L00_003ADA30 to draw the links, and when a flagged moby of another class (not the hero's)
   blocks a link, marks whichever end of it is nearer to that moby and records the blocker. */
void UpdateMobyLinks(void)
{
    int i, j, n, row;
    char *moby, *other, *vars, *hit;

    for (i = 1; i <= g_moby_link_index_list[0]; i++) {
        moby = g_moby_link_moby_array + (g_moby_link_index_list[i] << 8);
        {
            char *first = *(char **)(moby + 0x68);

            if (*(int *)(first + 0x7C) == g_moby_link_frame)
                return;
            *(int *)(first + 0x7C) = g_moby_link_frame;
            *(short *)(first + 0x4A) = i - 1;
        }
        if (i >= 11)
            raise_kernel_trap();
        row = i - 1;
        if (*(unsigned char *)(moby + 0x20) != 6)
            continue;
        n = 0;
        for (j = 1; j <= g_moby_link_index_list[0]; j++) {
            other = g_moby_link_moby_array + (g_moby_link_index_list[j] << 8);
            if (*(unsigned char *)(other + 0x20) != 6 || other == moby || *(short *)(other + 0xAA) != 0x81F /* moby class 2079 */)
                continue;
            if (!(fast_vec_dist(moby + 0x10, other + 0x10) < 12.0f))
                continue;
            if (*(int *)(*(char **)(other + 0x68) + 0x7C) == g_moby_link_frame)
                continue;
            if (CollLine(other + 0x10, moby + 0x10, 2, 0, 0))
                continue;
            part_spawn_sparks_between_mobys(moby, other);
            if (n >= 8)
                raise_kernel_trap();
            g_moby_link_table[row][n++] = other;
            g_moby_link_table[row][n] = 0;
            if (!CollLine(moby + 0x10, other + 0x10, 0, moby, 0))
                continue;
            hit = g_moby_link_line_hit.hit;
            if (!hit || *(short *)(hit + 0xAA) == *(short *)(moby + 0xAA) || hit == g_hero_state.moby
                || !(*(unsigned short *)(hit + 0x34) & 0x1000))
                continue;
            if (fast_vec_dist(hit + 0x10, moby + 0x10) < fast_vec_dist(hit + 0x10, other + 0x10))
                other = moby;
            *(unsigned char *)(other + 0x20) |= 8;
            vars = *(char **)(other + 0x68);
            anim_start_blended(other, 1, 0, 3);
            PlayMobySound(0, 0, other);
            *(char **)(vars + 0x54) = hit;
            *(int *)(vars + 0x58) = 600;
            *(short *)(vars + 0x52) = 1;
            *(short *)(vars + 0x48) = 7;
            *(int *)(vars + 0x40) = 0;
        }
        if (n)
            gfx_add_draw_callback_first(DrawMobyLinkQuads, moby);
    }
}
