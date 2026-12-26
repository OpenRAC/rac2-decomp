#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/voice.h"
#include "structs/hero.h"
extern void FastMemSet(unsigned int *, unsigned int, int);
extern char *g_moby_spawn_pool_end[] __attribute__((sda));
extern char *g_moby_spawn_pool_start[] __attribute__((sda));
extern unsigned int g_moby_spawn_time[] __attribute__((sda));
extern char *g_moby_spawn_vars_base[] __attribute__((sda));
extern int g_moby_spawn_free_count[] __attribute__((sda));
extern char g_moby_create_failed_message[];
extern void moby_init_instance(char *, int);
extern void STUB_printf(const char *, ...);

/* Measured partial layouts; original type and game roles are unknown. */

typedef struct FallbackPredicate112Layout {
    unsigned char unknown_00[0x90];
    u32 flags_90;
    u32 unknown_94;
    u32 flags_98;
} FallbackPredicate112Layout;

extern FallbackPredicate112Layout g_request_flag_table;


extern u8 g_moby_animation_state_pool[];

extern float func_00283CE0_4(int a);

extern void Ff2d8e5ad_FUN_002A3110(unsigned char *a, int b, unsigned char *c);

extern void Ff2d8e5ad_FUN_00283130(unsigned char *a, long long v);

extern void Ff2d8e5ad_FUN_002830C0(unsigned char *a, unsigned char *b, unsigned char *c);

extern void Ff2d8e5ad_FUN_00282D30(unsigned char *a, unsigned char *b, float f);

extern void Ff2d8e5ad_FUN_00283098(unsigned char *a, unsigned char *b, unsigned char *c);

extern void Ff2d8e5ad_FUN_00282CC0(unsigned char *a, unsigned char *b, unsigned char *c);

extern float Ff2d8e5ad_FUN_00282E48(unsigned char *a, unsigned char *b);



extern void func_00282A60_1 (char *node, int zero, int size);

extern void *g_moby_object_slots[16];

extern u32 g_moby_object_slot_flags[16];

extern void func_002A3F10_1(char *, int, int *, char *);

extern void func_00282D30_4(char *, char *, float);

extern void copy_matrix_rotation(char *, char *);

extern void func_00283788_1(char *, char *, char *);

extern void func_00282CC0_7(char *, char *, char *);

extern void func_002A3F10_2(char *a, int b, char *c, char *d);

extern void func_00282D30_19(char *a, char *b, float f);

extern void func_00283098_6(char *a, char *b, char *c);

extern void func_00282CC0_20(char *a, char *b, char *c);

extern void get_moby_joint_matrices_batch(char *);

extern void func_00282D30_7(char *, char *, float);

extern void func_00283098_3(char *, char *, char *);

extern void func_00282CC0_9(char *, char *, char *);

typedef struct {
    unsigned char key;
    unsigned char reserved01[11];
    int target;
} Row16b5;

typedef struct {
    unsigned char reserved00[32];
    Row16b5 *rows;
} ListObjectb5;

typedef struct {
    short first;
    short second;
} Pairb5;

extern int g_selected_object_table[];

extern ListObjectb5 *g_object_l03_pointer_table[];

extern Pairb5 g_point_list_pair_table[];

void FastMemSet(unsigned int *dst, unsigned int val, int size);

/* Return whether both flag bit 0x10000 at data offset 0x90 and flag bit 0x04000000 at offset 0x98 are set, retaining the measured early rejection path. */
int menu_are_both_status_flags_set(void)
{
    if ((g_request_flag_table.flags_90 & 0x10000u) == 0 &&
        (g_request_flag_table.flags_98 & 0x04000000u) != 0)
        return 0;
    if ((g_request_flag_table.flags_90 & 0x10000u) != 0 &&
        (g_request_flag_table.flags_98 & 0x04000000u) != 0)
        return 1;
    return 0;
}



/* Finds a free moby slot, initialises it for the given class, and returns it (or 0 if the pool is full). */
Moby *CreateMoby(int classId)
{
    Moby *slot;
    for (slot = (Moby *)g_moby_spawn_pool_start[0];
         slot < (Moby *)g_moby_spawn_pool_end[0]; slot++) {
        if (slot->state >= MOBY_FREE && g_moby_spawn_time[0] >= slot->free_until) {
            if (slot->state == 255) slot[1].state = 255;
            moby_init_instance((char *)slot, classId);
            slot->pvars = g_moby_spawn_vars_base[0] +
                (slot - (Moby *)g_moby_spawn_pool_start[0]) * 128;
            FastMemSet(slot->pvars, 0, 128);
            if (g_moby_spawn_free_count[0]) --g_moby_spawn_free_count[0];
            return slot;
        }
    }
    STUB_printf(g_moby_create_failed_message, g_moby_spawn_time[0], classId);
    return 0;
}

/* func_0029F0C8 is defined in 0029F0C8.c. */

extern char *g_moby_pool_end __attribute__((sda));
extern int g_game_time __attribute__((sda));
extern void func_002A0C68(char *, unsigned int);

/* Takes a moby out of the level. The slot of one that was spawned is free two frames later. */
void DeleteMoby(void *object)
{
    Moby *moby = object;
    if ((unsigned int)moby < (unsigned int)g_moby_pool_end)
        moby->state = MOBY_DELETED;
    else
        moby->state = MOBY_FREE;
    moby->free_until = g_game_time + 2;
    func_002A0C68((char *)moby, 0x80807F7Fu);
}

/* Finds the data of the two frames that the moby is between, and the sound of its animation. */
void update_moby_animation_state(Moby *moby)
{
    if (moby->seq != 255) {
        u8 *animTable = (u8 *)(*(volatile int *)&moby->pclass + 72);

        moby->cur_frame_data = *(void **)(*(int *)(animTable + (*(volatile u8 *)&moby->seq << 2)) + (moby->frame << 2) + 28);
        moby->anim_trigger_count = *(u8 *)(*(int *)(animTable + (*(volatile u8 *)&moby->seq << 2)) + 18);
        moby->loop_sound = *(u8 *)(*(int *)(animTable + (*(volatile u8 *)&moby->seq << 2)) + 17);
    } else {
        moby->loop_sound = 255;
        moby->anim_trigger_count = 0;
        moby->cur_frame_data = g_moby_animation_state_pool + (moby->frame << 11);
    }

    moby->next_frame_data = *(void **)(*(int *)(*(volatile int *)&moby->pclass + (moby->next_seq << 2) + 72) + (moby->next_frame << 2) + 28);
}

extern SoundVoices g_sound_state;
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, char *);

/* Starts or stops the sound attached to a moby depending on its flags. */
void moby_update_sound(Moby *moby)
{
    if (moby->sound_slot != 0xFF) {
        VoicePoolRow *soundSlot = VOICE_ROW(moby->sound_slot);

        if ((int)soundSlot->voice.moby != (int)moby) {
            moby->sound_slot = 0xFF;
        } else if (soundSlot->voice.sound != moby->loop_sound ||
                   (moby->flags & 0x40) != 0 ||
                   (moby->parts_left & 0x8000) != 0) {
            snd_stop_voice(moby->sound_slot);
            moby->sound_slot = 0xFF;
        }
    } else if (moby->loop_sound != 0xFF &&
               (moby->flags & 0x40) == 0 &&
               (moby->parts_left & 0x8000) == 0) {
        moby->sound_slot = (u8)PlayMobySound(moby->loop_sound, 4, (char *)moby);
    }
}


/* Returns the 1/16 fixed-point value at +4 of the moby's current animation frame data, blended
   toward the next frame's by the fraction at +0x44. When the two frames belong to different
   sequences, or the frame index goes backwards, the fraction is added to the current value
   instead. */
float moby_get_anim_value(Moby *moby)
{
    char *frame;
    char *next_frame;
    float value;

    if (moby->seq != 255)
        frame = moby->cur_frame_data;
    else
        frame = moby->next_frame_data;

    if (moby->anim_time == 0.0f)
        return func_00283CE0_4(*(short *)(frame + 4)) * 0.0625f;

    if (moby->seq != moby->next_seq || moby->frame > moby->next_frame)
        return func_00283CE0_4(*(short *)(frame + 4)) * 0.0625f + moby->anim_time;

    next_frame = moby->next_frame_data;
    value = func_00283CE0_4(*(short *)(frame + 4)) * (1.0f - moby->anim_time);
    value = value + func_00283CE0_4(*(short *)(next_frame + 4)) * moby->anim_time;
    return value * 0.0625f;
}


extern int log2dim(int);

/* Reads the number of animation entries for a moby and a value built from that count. */
void moby_get_anim_entry_count(Moby *object, int *count, int *value)
{
    char *p = object->pclass;
    int index = *(unsigned char *)(p + 0x2C);
    if (index != 0) {
        int n;
        index = (int)p + (index << 4);
        n = *(short *)(index + 2);
        *count = n;
        *value = log2dim(n * 2);
    } else {
        *count = 0;
        *value = 0;
    }
}

/* Works out the midpoint position between two joints of a moby, in world space, and its radius. */
void func_0029F6A0(
    Moby *moby, unsigned int pair_index, unsigned char *out)
{
    unsigned char point_a[16];
    unsigned char point_b[16];
    unsigned char *moby_class;
    unsigned char *joint_pair;
    short last_joint;

    moby_class = moby->pclass;
    joint_pair = moby_class + ((unsigned int)*(unsigned char *)(moby_class + 0x2C) << 4);
    joint_pair = joint_pair + ((pair_index << 4) + 64u);
    last_joint = *(short *)(joint_pair + 6);
    if (last_joint < *(short *)(joint_pair + 0xE))
        last_joint = *(short *)(joint_pair + 0xE);
    if (last_joint >= 0)
        Ff2d8e5ad_FUN_002A3110(moby, last_joint + 1, (unsigned char *)0x80000000u);
    Ff2d8e5ad_FUN_00283130(point_a, *(long long *)(joint_pair));
    Ff2d8e5ad_FUN_00283130(point_b, *(long long *)(joint_pair + 8));
    *(float *)(point_a + 0xC) = 1.0f;
    *(float *)(point_b + 0xC) = 1.0f;
    if (last_joint >= 0) {
        Ff2d8e5ad_FUN_002830C0(point_a, point_a, (unsigned char *)
            (((unsigned int)*(short *)(joint_pair + 6) << 6) + 0x70000000u));
        Ff2d8e5ad_FUN_002830C0(point_b, point_b, (unsigned char *)
            (((unsigned int)*(short *)(joint_pair + 0xE) << 6) + 0x70000000u));
    }
    Ff2d8e5ad_FUN_00282D30(point_a, point_a, moby->scale * 0.0009765625f);
    Ff2d8e5ad_FUN_00282D30(point_b, point_b, moby->scale * 0.0009765625f);
    Ff2d8e5ad_FUN_00283098(point_a, point_a, moby->rot_rows);
    Ff2d8e5ad_FUN_00283098(point_b, point_b, moby->rot_rows);
    Ff2d8e5ad_FUN_00282CC0(point_a, point_a, moby->position);
    Ff2d8e5ad_FUN_00282CC0(point_b, point_b, moby->position);
    Ff2d8e5ad_FUN_00282CC0(out, point_a, point_b);
    Ff2d8e5ad_FUN_00282D30(out, out, 0.5f);
    *(float *)(out + 0xC) = Ff2d8e5ad_FUN_00282E48(out, point_a);
}

/* Lets PART turn a joint of the moby. */
void AttachManipulator(Moby *moby, u32 jointId, Manipulator *part) {
    u8 *joint;
    if (part->attached != 0) return;
    part->joint = jointId;
    part->attached = 1;
    part->quat[3] = 1.0f;
    part->scale[0] = 1.0f;
    part->scale[1] = 1.0f;
    part->scale[2] = 1.0f;
    joint = ((u8 **)((char *)moby->pclass->retarget_table + 4))[part->joint];
    part->joint_id = joint[joint[0] + 4] * 0x40 + 0x70000000;
    part->next = moby->manips;
    moby->manips = part;
}

/* Takes PART off the moby's list and clears it. */
void moby_detach_manipulator(Moby *moby, Manipulator *part)
{
    Manipulator *cur;

    if (part == 0)
        return;

    if (moby->manips == part) {
        moby->manips = part->next;
    } else if (moby->manips != 0) {
        cur = moby->manips;
        while (cur->next != 0 && cur->next != part)
            cur = cur->next;
        if (cur->next == part)
            cur->next = part->next;
    }
    func_00282A60_1((char *)part, 0, sizeof(Manipulator));
}

/* Reserve or reuse an object slot, reset its associated state and return signed slot index */
int moby_alloc_object_slot(void *object)
{
    int index;
    for (index = 0; index < 16; ++index) {
        if (g_moby_object_slots[index] == 0 ||
            g_moby_object_slots[index] == object) {
            g_moby_object_slots[index] = object;
            g_moby_object_slot_flags[index] = 0;
            return index;
        }
    }
    return -1;
}

/* Empties all 16 slots of the object slot table. */
void moby_clear_object_slots(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        g_moby_object_slots[i] = 0;
        g_moby_object_slot_flags[i] = 0;
    }
}


/* Gives the matrix of a joint of the moby in the world. */
void moby_transform_joint_point(Moby *moby, int jointIndex, char *out)
{
    int n;
    char buf[64];
    float f;

    n = jointIndex;
    f = moby->scale * 0.0009765625f;
    func_002A3F10_1(moby, 1, &n, out);
    func_00282D30_4(out + 48, out + 48, f);
    copy_matrix_rotation(buf, moby->rot_rows);
    func_00283788_1(out, buf, out);
    func_00282CC0_7(out + 48, out + 48, moby->position);
}

/* Gives the place of a joint of the moby in the world. */
void moby_transform_joint_to_world(void *object, int jointIndex, void *out)
{
    Moby *moby = object;
    char buf[80];
    float x;

    x = moby->scale;
    *(int *)(buf + 0x40) = jointIndex;
    x = x * 0.0009765625f;
    func_002A3F10_2(moby, 1, buf + 64, buf);
    func_00282D30_19(out, buf + 48, x);
    func_00283098_6(out, out, moby->rot_rows);
    func_00282CC0_20(out, out, moby->position);
}

/* Brings N points from the space of the moby's model into the world. */
void moby_transform_point_list(Moby *moby, int n, char *p3, char *points)
{
    float f = moby->scale * 0.0009765625f;

    get_moby_joint_matrices_batch(moby);
    if (n > 0) {
        do {
            func_00282D30_7(points, points, f);
            func_00283098_3(points, points, moby->rot_rows);
            func_00282CC0_9(points, points, moby->position);
            points += 16;
        } while (--n != 0);
    }
}


/* func_0029FDF0 is in 0029DE38-textures-g8.c. */

/* shared native body of family b52b2850e37f2b40 */
void PatchMobyGifs(void)
{
    int *selected;
    ListObjectb5 *object;
    Row16b5 *row;
    unsigned char *keys;
    unsigned int *dst;
    Pairb5 *pair;
    int *next;

    selected = g_selected_object_table;
    while (*selected >= 0) {
        next = selected + 1;
        object = g_object_l03_pointer_table[*selected];
        row = object->rows;
        for (;;) {
            keys = (unsigned char *)row;
            dst = (unsigned int *)(row->target & 0x7FFFFFFF);
            if (*keys != 255) {
                do {
                    pair = &g_point_list_pair_table[*keys];
                    if (pair->first != 0) {
                        dst[12] = (dst[12] & 0xFFFFC000u) | pair->first;
                    }
                    keys++;
                    if (pair->second != 0) {
                        dst[16] = (dst[16] & 0xFFFFC000u) | pair->second;
                    }
                    dst += 16;
                } while (*keys != 255);
            }
            if (row->target < 0) {
                goto out;
            }
            row++;
        }
out:
        ;
        selected = next;
    }
}

extern float g_light_direction[];
extern void func_002A04E8(int, float *);
extern float fast_arc_tan(float, float);
extern float FastCos(float);
extern float FastSin(float);

/* Works out a small direction vector (length 0.14) from a stored angle and saves it, with a fixed -0.99 height. */
void gfx_compute_light_direction(void)
{
    float v[2];
    float a;

    func_002A04E8((int)g_hero.moby, v);
    a = fast_arc_tan(v[0], v[1]);
    g_light_direction[0] = FastCos(a) * 0.14f;
    g_light_direction[1] = FastSin(a) * 0.14f;
    g_light_direction[2] = -0.99f;
}

/* func_002A0048 is in 0029DE38-dma.c. */

extern void FlushCache(int);
extern char g_tex_upload_scratch[];
extern void *g_scratch_upload_ptr __attribute__((sda));
extern int g_scratch_upload_arg __attribute__((sda));
extern void MobyAnimProc(void *, int);

/* Copies a block of data to the graphics scratch area and starts the next upload. */
void tex_upload_scratch_data(void)
{
    FlushCache(0);
    FastMemCopy((void *)0x70003800, g_tex_upload_scratch, 0x800);
    MobyAnimProc(g_scratch_upload_ptr, g_scratch_upload_arg);
}

/* Fills a small scratch area with a fixed pattern. */
void mem_fill_scratch_area(void)
{
    FastMemSet((unsigned int *)0x70003A00, 0x40000000, 0x3C0);
}

extern void FastMemCopy(void *, void *, int);

/* Saves the scratch area to a backup buffer. */
void mem_save_scratch_area(void)
{
    FastMemCopy((void *)((char *)g_object_l03_pointer_table - 0x3C0), (void *)0x70003A00, 0x3C0);
}


/* Restores the scratch area from the backup buffer. */
void mem_restore_scratch_area(void)
{
    FastMemCopy((void *)0x70003A00, (void *)((char *)g_object_l03_pointer_table - 0x3C0), 0x3C0);
}


/* func_002A0250 is in 0029DE38-textures-g8.c. */

/* func_002A0300 is in 0029DE38-g8.c. */

extern void DmaMobyTextures(void);
extern void tex_upload_scratch_data(void);
extern int ConfigureGraphicsSetupDmaChain(void);
extern int g_tex_upload_result;

/* Runs the texture upload, and then the graphics setup if it is switched on. */
int tex_run_upload_and_setup(void)
{
    int result;
    DmaMobyTextures();
    tex_upload_scratch_data();
    result = g_tex_upload_result;
    if (result != 0)
        result = ConfigureGraphicsSetupDmaChain();
    return result;
}


/* func_002A03C0 is in 0029DE38-g8.c. */
