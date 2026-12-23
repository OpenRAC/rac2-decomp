#include "include_asm.h"
#include "names.h"

#define RAC2_T_V4_F213135AA
#define RAC2_T_WORKER_F9E2CD219
#define RAC2_T_OWNER_F9E2CD219

typedef int s32;

typedef unsigned char u8;

typedef unsigned int u32;



typedef float f32;

typedef unsigned long long NativeCompactU64;

typedef union {
    s32 field00[4];
    struct {
        NativeCompactU64 field00;
        short field08;
        short field0A;
        unsigned short field0C;
        unsigned short field0E;
    } compact;
} NativeCompactRow16;

typedef struct {
    u8 field00[6];
    short row_count;
    u8 field08[4];
    f32 field0C;
    u32 field10;
    u32 field14;
    u32 rows;
    u32 field1C;
    u32 field20;
} NativeCompactHeader;

typedef struct { float x, y, z, w; } V4;

typedef struct {
    unsigned char pad00[76];
    short field4C;
    unsigned char pad4E[2];
    int field50;
    float field54;
    float field58;
} Worker;

typedef struct {
    unsigned char pad00[104];
    Worker *child;
} Owner;

typedef struct {
    float x;
    float y;
    float z;
    int w;
} MotionVector;

typedef struct {
    unsigned char pad00[0x70];
    void *motion;
    float field74;
    float field78;
    float field7C;
} MotionChild;

typedef struct {
    unsigned char pad00[0x10];
    float field10;
    float field14;
    float field18;
    unsigned char pad1C[8];
    void *field24;
    unsigned char pad28[0x40];
    void *field68;
} MotionState;

typedef struct {
    unsigned char pad00[0x24];
    void *owner;
    unsigned char pad28[8];
} MotionEntry;

extern s32 log2dim(s32 value);

extern void set_identity_matrix (float *local);

extern void DrawNativeQuads (char *object, float a, float b, int flags, float d, float *local);

extern float F213135aa_FUN_002A7878(float a, float b);

extern void F213135aa_FUN_002833F0(char *a, char *b);

extern void F213135aa_FUN_00282F20(char *a, char *b, float f);

extern void F213135aa_FUN_00282CF0(char *a, char *b, char *c);

extern void F213135aa_FUN_00282DD8(char *a, char *b, char *c);

extern void F213135aa_FUN_002AB668(char *a, char *b, float f);

extern int F6eb4f363_FUN_002A77E0(int mode);

extern float F6eb4f363_FUN_002A90F8(char *object, char *local);

extern void F6eb4f363_FUN_00282D30(char *local, int value, float scale);

extern float F6eb4f363_FUN_002A7878(float low, float high);

extern void *F6eb4f363_FUN_002BF728(char *object, char *local, float amount, float base);

extern float F9e2cd219_FUN_002A7798(float value);

extern void F9e2cd219_FUN_002ACF68(void *out, void *in, void *tmp, int mode, float value);

extern void F9e2cd219_FUN_00305310(void *owner, void *out);

extern void F9e2cd219_FUN_00307AD0(void *owner, void *out);

    extern void moby_transform_joint_to_world(void *, int, void *);

    extern int coll_test_point(void *, int, void *, float);

    extern int g_hit_break_count;

extern void FastVecSub(void *out, void *a, void *b);

extern void FastVecAdd(void *out, void *a, void *b);

typedef int ParticleWord __attribute__((mode(TI)));
typedef union { ParticleWord word; float f[4]; } ParticleVector;
typedef struct { char pad00[0x14]; u32 selector; } SurfaceControlSettings;
typedef struct { char pad00[0x50]; float x[4], y[4], z; } SurfaceGridControl;
extern void FastVecScale(void *, void *, float);
extern unsigned short *g_moby_group_lists[];
extern int g_moby_group_count __attribute__((sda));
extern char *g_moby_pool_start __attribute__((sda));
extern V4 g_surface_grid_built_points[];
extern int moby_count_group_not_in_state(int, int);

extern char g_projectile_cleanup_table[];

extern void moby_sort_entries_by_distance(void *);

extern char g_owned_particle_trails[];

extern void ref_00305798_01(void *out, void *in, float scale);

extern void ref_00305798_02(void *out, void *a, void *b);

extern void ref_00305798_03(void *owner, void *entry, void *out);

extern int math_fast_float_d(void *);

extern void gfx_draw_twin_beam_strips(void *);

extern void projectile_move_owner_entries(void *);

extern void moby_transform_joint_to_world(void *, int, void *);

extern int coll_test_point(void *, int, void *, float);

extern int g_hit_break_count;

extern char g_projectile_cleanup_table_b[];

extern void moby_sort_entries_by_distance(void *);

extern int math_fast_float_d(void *p);

extern void gfx_draw_twin_beam_strips_2(void *p);

typedef struct {
    u8 pad00[0x80]; float position[4];
    u8 pad90[0x288]; float previousHeight;
    u8 pad31C[0x1514]; char *field1830;
    u8 pad1834[0xA5C]; char *field2290; int state;
    u8 pad2298[0x1C]; u8 field22B4;
} SurfacePlayer;
extern SurfacePlayer g_hero_state;
extern char g_default_effect_vector[] __attribute__((sda));
typedef struct {
    u8 pad000[0x140]; float position[4];
    u8 pad150[0x3C8 - 0x150]; float heightOffset;
} SurfaceCamera;
extern SurfaceCamera g_active_camera;
extern V4 g_surface_grid_height_points[];
extern void ref_00302DA0_00(int, int, float);
extern int ref_00302DA0_01(int, int);
extern void ref_00302DA0_02(void);
extern int ref_00302DA0_03(void);
extern int FindSurfaceGridCell(char *, void *, int *, int *);
extern void moby_set_state(u8 *, u8, s32);
extern float math_lerp_float(float, float, float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
    float, float, float, float, int, float, int, int, int, int, int);

/* Relocates serialized header offsets and compacts each row in its original storage. */

#ifndef RAC2_T_V4_F213135AA
#endif

#ifndef RAC2_T_WORKER_F9E2CD219
#endif

#ifndef RAC2_T_OWNER_F9E2CD219
#endif

/* Turns the offsets stored in a loaded header into pointers, scales its float at 0x0C by
   0.0032116 and packs each 16-byte row in place: two values divided by 16 and the log2 of two
   dimensions. Returns the header. */
NativeCompactHeader *data_relocate_header_and_pack_rows(NativeCompactHeader *header) {
    u32 base = (u32)header;
    NativeCompactRow16 *source;
    s32 index;
    header->field10 += base;
    header->field14 += base;
    header->rows += base;
    header->field1C += base;
    if (header->field20 != 0) header->field20 += base;
    index = 0;
    source = (NativeCompactRow16 *)header->rows;
    header->field0C *= 0.0032116016f;
    if (header->row_count > 0) {
        do {
            s32 word0 = source->field00[0];
            s32 word1 = source->field00[1];
            s32 width = source->field00[2];
            s32 height = source->field00[3];
            ((NativeCompactRow16 *)header->rows)[index].compact.field0A = word0 >> 4;
            source++;
            ((NativeCompactRow16 *)header->rows)[index].compact.field08 = word1 >> 4;
            ((NativeCompactRow16 *)header->rows)[index].compact.field0C = log2dim(width);
            ((NativeCompactRow16 *)header->rows)[index].compact.field0E = log2dim(height);
            ((NativeCompactRow16 *)header->rows)[index].compact.field00 = 0;
            index++;
        } while (index < header->row_count);
    }
    return header;
}

/* func_00300AA8 is in 00300618-draw-g8.c. */

typedef struct {
    char pad00[4];
    short bone_count;
    char pad06[2];
    short frame_count;
    short frame_size;
    char pad0C[0x14];
    u32 frames;
} NativeSpawnHeader;

typedef struct {
    char pad00[0x16];
    short parent_index;
} NativeSpawnRow;

/* Builds a 0x40-byte matrix for every bone of a model at the fractional animation frame `frame`,
   blending toward the next frame (wrapping to the first), then multiplies each by its parent's
   matrix. */
void anim_build_bone_pose(NativeSpawnHeader *anim, char *bones, float frame)
{
    extern void vec_fast_to_int_helper(void *a, void *b);
    extern float FloatFraction(float value);
    extern void mat_fast_helper_e(void *a, void *b, void *c, float d);
    extern void mat_fast_helper_d(void *a, void *b, void *c, void *d);
    extern void multiply_matrix(void *a, void *b, void *c);

    int frame_index = (int)frame;
    int i;
    int j;
    char next_pose[0x30];
    char *frame_data;
    NativeSpawnRow *bone;
    float value;

    frame_data = (char *)anim->frames + frame_index * anim->frame_size;
    for (i = 0; i < anim->bone_count; i++)
        vec_fast_to_int_helper(frame_data + i * 0x18, bones + i * 0x40);

    value = FloatFraction(frame);
    if (value > 0.001f) {
        int next_frame = frame_index + 1;
        int blend_frame = (next_frame < anim->frame_count) ? next_frame : 0;
        for (frame_data = (char *)anim->frames + blend_frame * anim->frame_size, i = 0;
                i < anim->bone_count; i++, frame_data += 0x18) {
            vec_fast_to_int_helper(frame_data, next_pose);
            mat_fast_helper_e(bones + i * 0x40, bones + i * 0x40, next_pose, value);
        }
    }

    for (bone = (NativeSpawnRow *)((char *)anim->frames + (int)frame * anim->frame_size),
            j = 0; j < anim->bone_count; j++, bone++) {
        mat_fast_helper_d(bones + j * 0x40, bones + j * 0x40 + 0x10, bones + j * 0x40 + 0x20,
                bones + j * 0x40);
        if (bone->parent_index >= 0)
            multiply_matrix(bones + j * 0x40, bones + (bone->parent_index << 6), bones + j * 0x40);
    }
}


/* Draws an object's quads at (x, y) with a uniform scale times the object's own scale. Nothing
   is drawn when the alpha byte of `color` is zero. */
void gfx_draw_scaled_object (char *object, int color, float x, float y, float scale, float frame)
{
  float transform[16];

  if (color >> 24)
    {
      scale = scale * *(float *) (object + 12);
      set_identity_matrix (transform);
      transform[0] = scale;
      transform[10] = scale;
      DrawNativeQuads (object, x, y, color, frame, transform);
    }
}

/* Like the previous draw helper, but scales the two axes by separate amounts. */
void gfx_draw_scaled_object_two_axes(char *object, int color, float x, float y, float x_scale, float y_scale, float frame)
{
    float transform[16];
    if (color >> 24) {
        set_identity_matrix(transform);
        transform[0] = x_scale * *(float *)(object + 12);
        transform[10] = y_scale * *(float *)(object + 12);
        DrawNativeQuads(object, x, y, color, frame, transform);
    }
}

/* func_00300AA8 is defined in 00300618-draw-g8.c. */

/* func_00300F58 is defined in 00300F58-g8.c. */


/* func_00301F18 is defined in 00301F18-qcopy.c. */

/* Puts a pickup into the flying state (4) toward `target`, storing a sideways and an upward kick
   angle in radians (random when 0) and a spin axis in its pvars. Returns 0 if it was already
   flying. */
int pickup_start_fly_to_target(char *moby, char *target, float side_angle, float lift_angle)
{
    V4 axis, to_target, m2;
    char *vars;
    char *velocity;
    float zero;

    vars = *(char **)(moby + 104);
    if (*(unsigned char *)(moby + 32) == 4)
        return 0;
    zero = 0.0f;
    if (side_angle == 0.0f)
        side_angle = F213135aa_FUN_002A7878(-30.0f, 30.0f) * 1.7453294247388839721680e-02f;
    if (lift_angle == 0.0f)
        lift_angle = F213135aa_FUN_002A7878(zero, 30.0f) * 1.7453294247388839721680e-02f;
    velocity = vars + 32;
    if (*(unsigned char *)(moby + 32) == 3) {
        F213135aa_FUN_002833F0((char *)&axis, vars + 16);
        F213135aa_FUN_00282F20(velocity, (char *)&m2, 1.3333334028720855712891e-01f);
    }
    *(float *)(vars + 100) = zero;
    *(float *)(vars + 76) = side_angle;
    *(float *)(vars + 72) = lift_angle;
    *(char **)(vars + 96) = target;
    F213135aa_FUN_00282CF0((char *)&to_target, target + 16, moby + 16);
    /* From here on this points at the spin vector in the pvars. */
    vars = vars + 48;
    F213135aa_FUN_00282DD8((char *)&axis, velocity, (char *)&to_target);
    F213135aa_FUN_00282F20(vars, (char *)&axis, 1.0f);
    F213135aa_FUN_002AB668(vars, vars, 2.0943954586982727050781e-01f);
    *(unsigned char *)(moby + 32) = 4;
    return 1;
}

/* Starts the pickup flying toward its target with random kick angles if it is in state 3 (idle);
   otherwise returns 3. */
int pickup_start_fly_if_idle(char *moby, char *target)
{
    if (*(u8 *)(moby + 32) != 3)
        return 3;
    return pickup_start_fly_to_target(moby, target, 0.0f, 0.0f);
}





/* func_00302848 uses the $gp profile in 00300618-g8.c. */

/* func_00302A20 uses the quadword-copy profile in 00300618-qcopy.c. */

/* func_00302A88 uses the debug profile in 00300618-state.c. */



/* Resolve the player onto the surface grid and blend their height into it. */
void surface_grid_update(char *moby)
{
    char *vars=*(char **)(moby+0x68);
    float center, ceiling, blend;
    int index;
    if (*(int *)(vars+0x98)==-1) {
        if (FindSurfaceGridCell(moby,g_hero_state.position,(int *)(vars+0x90),(int *)(vars+0x94))) {
            *(int *)(vars+0x98)=0;
            moby_set_state((u8 *)moby,5,-1);
        }
    }
    if (*(int *)(vars+0x98)>=0) {
        center=*(float *)(vars+0x70)+*(float *)(vars+4);
        ceiling=center+*(float *)(vars+0x34)+1.0f;
        if (g_active_camera.position[2]<=ceiling && center-*(float *)(vars+0x34)-1.0f<=g_active_camera.position[2])
            g_active_camera.heightOffset=ceiling-g_active_camera.position[2];
        { SurfacePlayer *player = &g_hero_state;
        if (player->state!=0x38 && player->state!=0x79 &&
            (player->state!=0x39 || *(int *)(*(char **)(player->field2290+0x24)+0x1f0)) &&
            player->state!=0x7a) {
            if (player->state==0x31) {
                SpawnExplosionEffects(player->field1830, g_default_effect_vector, 0, 0.0f, 0.0f, 10, 3, 16,
                    4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x00810001);
                ref_00302DA0_00(0x88,0,0.0f);
                player->field1830=0;
                ref_00302DA0_01(0,1);
                ref_00302DA0_02();
                player->previousHeight=player->position[2];
            }
            if (player->field22B4)
                ref_00302DA0_01(0x7a,1);
            else if (*(int *)(*(char **)(player->field2290+0x24)+0x1f0))
                ref_00302DA0_01(0x79,1);
            else ref_00302DA0_01(0x39,1);
        }
        }
        if (g_hero_state.state==0x31 && *(int *)(vars+0x98)>5)
            ref_00302DA0_03();
        blend=(float)*(int *)(vars+0x98)*0.05f;
        if (blend>1.0f) blend=1.0f;
        index=*(int *)(vars+0x40)*64+*(int *)(vars+0x94)*8+*(int *)(vars+0x90);
        g_hero_state.position[2]=math_lerp_float(g_hero_state.position[2],
            g_surface_grid_height_points[index].z-(float)*(int *)(vars+0x98)*0.016666668f,blend);
        ++*(int *)(vars+0x98);
    }
}

typedef unsigned long long u64;

typedef struct {
    u8 pad00[0x40];
    u32 w40;
    u32 w44;
    u32 w48;
    u32 w4c;
    u32 w50;
    u32 w54;
    u32 w58;
    f32 f5c;
    f32 f60;
    u32 w64;
    f32 f68;
    f32 f6c;
    u64 l70;
    u64 l78;
    u64 l80;
    u64 l88;
} Pkt;

extern char g_hero_position[];
extern int IsPointInCuboid(void *, int);
extern unsigned long GetEffectTextureDescriptor(int);
extern void surface_grid_fill_vertex(void *, void *, int, int, int);
extern void draw_world_quad(void *, void *, int);

/* Draws the 7 by 7 grid of squares that make up a water-like surface. */
void surface_grid_draw(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    int cuboid = *(int *)(vars + 0x44);

    if (cuboid != -1 && IsPointInCuboid(g_hero_position, cuboid) != 0 && (*(u32 *)(vars + 0x4C) & 4) == 0) {
        Pkt packet;
        int i = 0;
        int j;

        packet.w50 = 0;
        packet.w4c = 0x80808080;
        packet.w48 = 0x80808080;
        packet.w44 = 0x80808080;
        packet.w40 = 0x80808080;
        packet.w54 = 0;
        packet.w58 = 0;
        packet.f5c = 1.0f;
        packet.f60 = 1.0f;
        packet.w64 = 0;
        packet.f68 = 1.0f;
        packet.f6c = 1.0f;
        packet.l78 = GetEffectTextureDescriptor(*(int *)(vars + 0x48) + 0x3F);
        packet.l80 = 0xFF9000000260ULL;
        packet.l88 = 0x8000000088ULL;
        packet.l70 = 0;
        do {
            j = 0;
            do {
                surface_grid_fill_vertex(moby, &packet, j, i, 0);
                surface_grid_fill_vertex(moby, &packet, j + 1, i, 1);
                surface_grid_fill_vertex(moby, &packet, j, i + 1, 2);
                surface_grid_fill_vertex(moby, &packet, j + 1, i + 1, 3);
                draw_world_quad(&packet, 0, 0);
                j = j + 1;
            } while (j < 7);
            i = i + 1;
        } while (i < 7);
    }
}

/* Regenerate the 8 by 8 mesh from four surface control points. */
void surface_grid_build_control(char *moby)
{
    char *state=*(char **)(moby+0x68);
    unsigned short *entry;
    char *control;
    SurfaceControlSettings *settings;
    ParticleVector first, second, right, left;
    float columnWeight;
    int column, row, surface;
    if (moby_count_group_not_in_state((u8)moby[0x21],-1)==5) {
        entry=g_moby_group_lists[(u8)moby[0x21]];
        while ((u8)moby[0x21]!=255 && (u8)moby[0x21]<=g_moby_group_count && entry && ((entry && (short)entry[-1]>=0) || entry==g_moby_group_lists[(u8)moby[0x21]])) {
            control=g_moby_pool_start+(*entry&0x7fff)*256;
            if (!control) break;
            if (*(short *)(control+0xaa)==0x1130 /* moby class 4400 */) {
                settings=*(SurfaceControlSettings **)(control+0x68);
                if (settings->selector>3) settings->selector=0;
                ((SurfaceGridControl *)state)->x[settings->selector]=*(float *)(control+0x10);
                ((SurfaceGridControl *)state)->y[settings->selector]=*(float *)(control+0x14);
                if (!settings->selector) *(float *)(state+0x70)=*(float *)(control+0x18);
            }
            entry++;
        }
    } else {
        *(int *)(state+0x50)=0; *(int *)(state+0x60)=0;
        *(int *)(state+0x54)=0; *(int *)(state+0x64)=0;
        *(int *)(state+0x58)=0; *(int *)(state+0x68)=0;
        *(int *)(state+0x5c)=0; *(int *)(state+0x6c)=0;
        *(int *)(state+0x70)=0;
    }
    surface=*(int *)(state+0x40);
    for (row=0; row<8; ++row) {
        for (column=0; column<8; ++column) {
            first.f[0]=*(float *)(state+0x54)-*(float *)(state+0x50);
            first.f[1]=*(float *)(state+0x64)-*(float *)(state+0x60);
            first.f[2]=0; first.f[3]=1.0f;
            second.f[0]=*(float *)(state+0x58)-*(float *)(state+0x5c);
            second.f[1]=*(float *)(state+0x68)-*(float *)(state+0x6c);
            second.f[2]=0; second.f[3]=1.0f;
            columnWeight=(float)column*0.14285715f;
            FastVecScale(&first,&first,columnWeight);
            FastVecScale(&second,&second,columnWeight);
            left.f[0]=*(float *)(state+0x50); left.f[1]=*(float *)(state+0x60);
            left.f[2]=0; left.f[3]=1.0f;
            FastVecAdd(&left,&left,&first);
            right.f[0]=*(float *)(state+0x5c); right.f[1]=*(float *)(state+0x6c);
            right.f[2]=0; right.f[3]=1.0f;
            FastVecAdd(&right,&right,&second);
            FastVecSub(&right,&right,&left);
            FastVecScale(&right,&right,(float)row*0.14285715f);
            FastVecAdd(&left,&left,&right);
            g_surface_grid_built_points[surface*64+row*8+column].x=left.f[0];
            g_surface_grid_built_points[surface*64+row*8+column].y=left.f[1];
            g_surface_grid_built_points[surface*64+row*8+column].z=*(float *)(state+0x70);
        }
    }
}


/* func_00303568 is defined in 00303568.c. */




/* func_00303E20 is defined in 00303E20.c. */

/* func_00304128 is defined in 00304128.c. */

/* func_00304210 is defined in 00304210-g8.c. */

/* func_00304AD0 uses the profile in 00304AD0-g8-qcopy.c. */

/* Gives a nearby object a small random push each frame, unless a random check says to skip it. */
void projectile_apply_random_push(char *moby)
{
    char local[16];
    float base;
    int vars = *(int *)(moby + 104);

    if (F6eb4f363_FUN_002A77E0(5))
        return;
    base = F6eb4f363_FUN_002A90F8(moby + 16, local);
    F6eb4f363_FUN_00282D30(local, vars, 0.25f);
    F6eb4f363_FUN_002BF728(moby + 16, local, F6eb4f363_FUN_002A7878(0.05f, 0.1f) * 210000.0f, base);
}

/* Checks if a thrown object has hit something and, if so, switches it to its break state. */
void projectile_check_hit_break(void *object) {
    char local[16];
    moby_transform_joint_to_world(object, 0, local);
    if (coll_test_point(local, 2, object, 0.2f) && g_hit_break_count > 0)
        *((unsigned char *)object + 0x20) = 8;
}

/* Takes the position of the owner's child, and lets the child's motion take it over
   once the motion is of the right kind and is not busy. */
void moby_follow_attached_motion(void *object)
{
    MotionVector local;
    float tmp[4];
    MotionChild *child;
    MotionState *motion;

    local.w = 0;
    child = *(MotionChild **)((char *)object + 0x68);
    local.x = child->field74;
    local.y = child->field78;
    local.z = child->field7C;
    FastVecSub(tmp, (char *)child->motion + 0x10, &local);
    FastVecAdd((char *)object + 0x10, tmp, (char *)object + 0x10);
    motion = child->motion;
    child->field74 = motion->field10;
    child->field78 = motion->field14;
    child->field7C = motion->field18;
    if (*(short *)((char *)motion->field24 + 0x46) == 0x12) {
        if (*(u8 *)((char *)motion->field68 + 0x14) == 0)
            *(u8 *)((char *)object + 0x20) = 7;
    }
}

/* func_00304D38 is defined in 00304D38-g8.c. */


/* func_00305058 is defined in 00305058-qcopy.c. */

/* Advances a growing effect each frame and marks it finished when it reaches full size. */
void part_advance_grow_effect(Owner *self)
{
    Worker *child = self->child;

    F9e2cd219_FUN_002ACF68((char *)child + 48, (char *)child + 16, (char *)child + 32, 0,
            F9e2cd219_FUN_002A7798(child->field54));

    child->field54 = child->field54 + child->field58;
    F9e2cd219_FUN_00305310(self, (char *)child + 48);

    if (child->field54 > 0.9f)
        child->field50 = 1;
    else
        child->field50 = 0;

    if (child->field54 >= 1.0f) {
        child->field54 = 1.0f;
        child->field4C = 1;
    }
}



/* Runs the shared cleanup routine for the thrown-object table. */
void projectile_cleanup_table(void) {
    moby_sort_entries_by_distance(g_projectile_cleanup_table);
}

/* The table of hundred objects and the three helpers it uses sit at another
   address in every program, so they have no address of their own. */

/* Walks the table of objects and lets every entry the owner owns move it. */
void projectile_move_owner_entries(void *owner)
{
    s32 i;
    char *base = g_owned_particle_trails;
    float local[4];

    for (i = 0; i < 100; i++) {
        MotionEntry *entry = (MotionEntry *)(base + i * 0x30);
        if (entry->owner == owner) {
            ref_00305798_01(local, base + i * 0x30 + 0x10, 2.1f);
            ref_00305798_02(local, entry, local);
            ref_00305798_03(owner, entry, local);
        }
    }
}

/* Fills an effect packet with default corner positions, colours and drawing settings. */
void gfx_init_effect_packet(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -2.0f;
    *(float *)(packet + 24) = 2.0f;
    *(float *)(packet + 40) = -2.0f;
    *(float *)(packet + 56) = 2.0f;
    *(float *)(packet + 4) = -2.0f;
    *(float *)(packet + 36) = 2.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 20) = -2.0f;
    *(float *)(packet + 52) = 2.0f;
    *(float *)(packet + 60) = 1.0f;
}

/* Draws the thrown object trail effects unless the object is hidden. */
void projectile_draw_effects(void *owner)
{
    void *vars = *(void **)((char *)owner + 0x68);
    if (math_fast_float_d((char *)vars + 0x44) == 0)
        gfx_draw_twin_beam_strips(owner);
    projectile_move_owner_entries(owner);
}

typedef struct { float x, y, z, w; } EffectVector __attribute__((aligned(16)));
typedef struct {
    EffectVector position[4];
    u32 color[4];
    float uv[4][2];
    unsigned long primitive, texture, mode, registers;
} EffectPacket;
typedef struct { u8 prefix[0x140]; EffectVector position; } EffectCameraView;
extern unsigned long GetEffectTextureDescriptor(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float mat_fast_helper_a(float, float);
extern float vec_distance_xy(void *, void *);
extern void euler_to_matrix(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void draw_world_quad(void *, void *, int);

extern EffectCameraView g_facing_glow_camera;

/* Draw three shrinking, independently colored layers facing the camera. */
void gfx_draw_facing_glow(void *owner, float *position)
{
    EffectPacket packet;
    EffectVector matrix[4];
    float rotation[4], offset[4];
    u32 color;
    float distance, scale;
    gfx_init_effect_packet((char *)&packet);
    packet.texture = GetEffectTextureDescriptor(44);
    packet.mode = 0x0000ff9000000260UL;
    packet.registers = 0x0000008000000048UL;
    packet.primitive = 0;
    color = ((u32)math_random_int_range(48,64) << 24) + 0x8183f;
    rotation[3] = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    rotation[2] = mat_fast_helper_a(g_facing_glow_camera.position.x-position[0], g_facing_glow_camera.position.y-position[1]);
    distance = vec_distance_xy(position, &g_facing_glow_camera.position);
    rotation[1] = -mat_fast_helper_a(distance, g_facing_glow_camera.position.z-position[2]);
    rotation[0] = math_random_angle();
    euler_to_matrix(matrix,rotation);
    FastVecSub(offset,&g_facing_glow_camera.position,position);
    vec_scale_to_length(offset,offset,0.25f);
    matrix[3].x = position[0] + offset[0];
    matrix[3].y = position[1] + offset[1];
    matrix[3].z = position[2] + offset[2];
    matrix[3].w = 1.0f;
    scale = math_random_float_range(0.3f,0.4f);
    FastVecScale(&packet.position[0],&packet.position[0],scale);
    FastVecScale(&packet.position[1],&packet.position[1],scale);
    FastVecScale(&packet.position[2],&packet.position[2],scale);
    FastVecScale(&packet.position[3],&packet.position[3],scale);
    draw_world_quad(&packet,matrix,0);
    FastVecScale(&packet.position[0],&packet.position[0],0.5f);
    FastVecScale(&packet.position[1],&packet.position[1],0.5f);
    FastVecScale(&packet.position[2],&packet.position[2],0.5f);
    FastVecScale(&packet.position[3],&packet.position[3],0.5f);
    color = ((u32)math_random_int_range(64,127) << 24) + 0x103080;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    draw_world_quad(&packet,matrix,0);
    FastVecScale(&packet.position[0],&packet.position[0],0.5f);
    FastVecScale(&packet.position[1],&packet.position[1],0.5f);
    FastVecScale(&packet.position[2],&packet.position[2],0.5f);
    FastVecScale(&packet.position[3],&packet.position[3],0.5f);
    color = ((u32)math_random_int_range(64,127) << 24) + 0x7f7f7f;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    draw_world_quad(&packet,matrix,0);
}




extern EffectCameraView g_small_glow_camera;
/* Packet initialization has distinct boot and level catalogue identities. */
extern void ref_00306040_01(void *packet);

/* Draw three shrinking, independently colored layers facing the camera. */
void gfx_draw_facing_glow_small(void *owner, float *position)
{
    EffectPacket packet;
    EffectVector matrix[4];
    float rotation[4], offset[4];
    u32 color;
    float distance, scale;
    ref_00306040_01(&packet);
    packet.texture = GetEffectTextureDescriptor(11);
    packet.mode = 0x0000ff9000000260UL;
    packet.registers = 0x0000008000000048UL;
    packet.primitive = 0;
    color = ((u32)math_random_int_range(48,64) << 24) + 0x80;
    rotation[3] = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    rotation[2] = mat_fast_helper_a(g_small_glow_camera.position.x-position[0], g_small_glow_camera.position.y-position[1]);
    distance = vec_distance_xy(position, &g_small_glow_camera.position);
    rotation[1] = -mat_fast_helper_a(distance, g_small_glow_camera.position.z-position[2]);
    rotation[0] = math_random_angle();
    euler_to_matrix(matrix,rotation);
    FastVecSub(offset,&g_small_glow_camera.position,position);
    vec_scale_to_length(offset,offset,0.25f);
    matrix[3].x = position[0];
    matrix[3].y = position[1];
    matrix[3].z = position[2];
    matrix[3].w = 1.0f;
    scale = math_random_float_range(0.03f,0.0625f);
    FastVecScale(&packet.position[0],&packet.position[0],scale);
    FastVecScale(&packet.position[1],&packet.position[1],scale);
    FastVecScale(&packet.position[2],&packet.position[2],scale);
    FastVecScale(&packet.position[3],&packet.position[3],scale);
    draw_world_quad(&packet,matrix,0);
    FastVecScale(&packet.position[0],&packet.position[0],0.5f);
    FastVecScale(&packet.position[1],&packet.position[1],0.5f);
    FastVecScale(&packet.position[2],&packet.position[2],0.5f);
    FastVecScale(&packet.position[3],&packet.position[3],0.5f);
    color = ((u32)math_random_int_range(64,127) << 24) + 0x1f1f1f;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    draw_world_quad(&packet,matrix,0);
    FastVecScale(&packet.position[0],&packet.position[0],0.5f);
    FastVecScale(&packet.position[1],&packet.position[1],0.5f);
    FastVecScale(&packet.position[2],&packet.position[2],0.5f);
    FastVecScale(&packet.position[3],&packet.position[3],0.5f);
    color = ((u32)math_random_int_range(64,127) << 24) + 0x7f7f7f;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    draw_world_quad(&packet,matrix,0);
}






/* func_00307298 uses the profile in 00307298-g8-qcopy.c. */

/* Gives a nearby object a small random push each frame, unless a random check says to skip it. */
void projectile_apply_random_push_2(char *moby)
{
    char local[16];
    float base;
    int vars = *(int *)(moby + 104);

    if (F6eb4f363_FUN_002A77E0(5))
        return;
    base = F6eb4f363_FUN_002A90F8(moby + 16, local);
    F6eb4f363_FUN_00282D30(local, vars, 0.25f);
    F6eb4f363_FUN_002BF728(moby + 16, local, F6eb4f363_FUN_002A7878(0.05f, 0.1f) * 210000.0f, base);
}

/* Checks if a thrown object has hit something and, if so, switches it to its break state. */
void projectile_check_hit_break_2(void *owner)
{
    char local[16];
    moby_transform_joint_to_world(owner, 0, local);
    if (coll_test_point(local, 2, owner, 0.25f) && g_hit_break_count > 0)
        *((unsigned char *)owner + 0x20) = 8;
}

/* The same as func_00304C78: the retail holds the two copies byte for byte the same. */
void moby_follow_attached_motion_2(void *object)
{
    MotionVector local;
    float tmp[4];
    MotionChild *child;
    MotionState *motion;

    local.w = 0;
    child = *(MotionChild **)((char *)object + 0x68);
    local.x = child->field74;
    local.y = child->field78;
    local.z = child->field7C;
    FastVecSub(tmp, (char *)child->motion + 0x10, &local);
    FastVecAdd((char *)object + 0x10, tmp, (char *)object + 0x10);
    motion = child->motion;
    child->field74 = motion->field10;
    child->field78 = motion->field14;
    child->field7C = motion->field18;
    if (*(short *)((char *)motion->field24 + 0x46) == 0x12) {
        if (*(u8 *)((char *)motion->field68 + 0x14) == 0)
            *(u8 *)((char *)object + 0x20) = 7;
    }
}

/* func_00307500 is defined in 00307500-g8.c. */



/* Advances a growing effect each frame and marks it finished when it reaches full size. */
void part_advance_grow_effect_2(Owner *self)
{
    Worker *child = self->child;

    F9e2cd219_FUN_002ACF68((char *)child + 48, (char *)child + 16, (char *)child + 32, 0,
            F9e2cd219_FUN_002A7798(child->field54));

    child->field54 = child->field54 + child->field58;
    F9e2cd219_FUN_00307AD0(self, (char *)child + 48);

    if (child->field54 > 0.9f)
        child->field50 = 1;
    else
        child->field50 = 0;

    if (child->field54 >= 1.0f) {
        child->field54 = 1.0f;
        child->field4C = 1;
    }
}


/* Runs the shared cleanup routine for the thrown-object table. */
void projectile_cleanup_table_2(void) {
    moby_sort_entries_by_distance(g_projectile_cleanup_table_b);
}

/* Draws the thrown object trail effects unless the object is hidden. */
void projectile_draw_effects_2(void *owner) { void *vars = *(void **)((char *)owner + 0x68); if (math_fast_float_d((char *)vars + 0x44) != 0) return; gfx_draw_twin_beam_strips_2(owner); }

/* Fills an effect packet with default corner positions, colours and drawing settings. */
void gfx_init_effect_packet_2(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -2.0f;
    *(float *)(packet + 24) = 2.0f;
    *(float *)(packet + 40) = -2.0f;
    *(float *)(packet + 56) = 2.0f;
    *(float *)(packet + 4) = -2.0f;
    *(float *)(packet + 36) = 2.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 20) = -2.0f;
    *(float *)(packet + 52) = 2.0f;
    *(float *)(packet + 60) = 1.0f;
}

extern EffectCameraView g_facing_glow_2_camera;

/* Draw three shrinking, independently colored layers facing the camera. */
void gfx_draw_facing_glow_2(void *owner, float *position)
{
    EffectPacket packet;
    EffectVector matrix[4];
    float rotation[4], offset[4];
    u32 color;
    float distance, scale;
    gfx_init_effect_packet_2((char *)&packet);
    packet.texture = GetEffectTextureDescriptor(44);
    packet.mode = 0x0000ff9000000260UL;
    packet.registers = 0x0000008000000048UL;
    packet.primitive = 0;
    color = ((u32)math_random_int_range(48,64) << 24) + 0x8183f;
    rotation[3] = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    rotation[2] = mat_fast_helper_a(g_facing_glow_2_camera.position.x-position[0], g_facing_glow_2_camera.position.y-position[1]);
    distance = vec_distance_xy(position, &g_facing_glow_2_camera.position);
    rotation[1] = -mat_fast_helper_a(distance, g_facing_glow_2_camera.position.z-position[2]);
    rotation[0] = math_random_angle();
    euler_to_matrix(matrix,rotation);
    FastVecSub(offset,&g_facing_glow_2_camera.position,position);
    vec_scale_to_length(offset,offset,0.25f);
    matrix[3].x = position[0] + offset[0];
    matrix[3].y = position[1] + offset[1];
    matrix[3].z = position[2] + offset[2];
    matrix[3].w = 1.0f;
    scale = math_random_float_range(0.3f,0.4f);
    FastVecScale(&packet.position[0],&packet.position[0],scale);
    FastVecScale(&packet.position[1],&packet.position[1],scale);
    FastVecScale(&packet.position[2],&packet.position[2],scale);
    FastVecScale(&packet.position[3],&packet.position[3],scale);
    draw_world_quad(&packet,matrix,0);
    FastVecScale(&packet.position[0],&packet.position[0],0.5f);
    FastVecScale(&packet.position[1],&packet.position[1],0.5f);
    FastVecScale(&packet.position[2],&packet.position[2],0.5f);
    FastVecScale(&packet.position[3],&packet.position[3],0.5f);
    color = ((u32)math_random_int_range(64,127) << 24) + 0x103080;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    draw_world_quad(&packet,matrix,0);
    FastVecScale(&packet.position[0],&packet.position[0],0.5f);
    FastVecScale(&packet.position[1],&packet.position[1],0.5f);
    FastVecScale(&packet.position[2],&packet.position[2],0.5f);
    FastVecScale(&packet.position[3],&packet.position[3],0.5f);
    color = ((u32)math_random_int_range(64,127) << 24) + 0x7f7f7f;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
    draw_world_quad(&packet,matrix,0);
}





