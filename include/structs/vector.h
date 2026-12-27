#ifndef STRUCTS_VECTOR_H
#define STRUCTS_VECTOR_H

/*
 * The game's two vectors: Vec4f, four floats with 4-byte alignment, and
 * Vec4, the 16-byte vector it moves with lq/sq (one quadword, four floats
 * or four words). One definition for every source file.
 *
 * rac1-decomp's include/structs/vector.h, which is adapted from Lombyte's project (GPL-3.0).
 */

#include "common.h"

/* A float vector with 4-byte alignment (no 128-bit member). */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4f;

/* Three floats, 4-byte aligned: a position or direction stored without a w. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* A place on the screen or on the ground. */
typedef struct {
    f32 x;
    f32 y;
} Vec2f;

/* The same in whole numbers. */
typedef struct {
    s32 x;
    s32 y;
} Vec2i;

/* A place in a texture, 0 to 1 is all of it. */
typedef struct {
    f32 u;
    f32 v;
} TexCoord;

/* The quadword. Not called u128: source files declare their own u128,
   and a second typedef of one name is an error. */
typedef u32 VecQuad __attribute__((mode(TI), aligned(16)));

/* Copies a vector as one quadword. The compiler may move it like any other store; qcopy() stays where it is. */
#define vec_copy(to, from) (*(VecQuad *)(to) = *(VecQuad *)(from))

/* The vector at p as one quadword inside a struct: the compiler may move loads of plain globals past a store to it. */
typedef struct {
    VecQuad q;
} VecBox;
#define VEC_QUAD(p) (((VecBox *)(p))->q)

/* Four floats aligned to 16 bytes, the layout moved by one lq/sq. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4A;

typedef union {
    VecQuad q;
    f32 f[4];
    s32 i[4];
} Vec4;

#endif /* STRUCTS_VECTOR_H */
