#include "common.h"
#include "structs/vector.h"
#include "structs/path.h"
#include "vector_math.h"
/* Own unit for -frac2-gcse-unsplit-edges: PRE puts j + 1 at the end of the first test's block
   and the test's body keeps its own copy. The if/else arms end cse's block, so 0.5f is loaded
   again and j + 1 is not reused. PRE makes its registers in hash order, so j is declared first
   for j + 1 to take the lower stack slot. */
extern LevelPath *g_paths_l02[];

/* Checks whether two polygons touch by comparing their corners. Returns 1 and the touching corner numbers if they do, otherwise 0. */
int path_find_touching_polygon_corners(int first, int second, int *firstIndex, int *secondIndex) {
    LevelPath *a = g_paths_l02[first];
    LevelPath *b = g_paths_l02[second];
    int j, i, previousA, previousB;
    char *nextA, *nextB;
    Vec4A *priorA;
    Vec4A *priorB;
    for (i = 0; i < a->count - 1; ++i) {
        for (j = 0; j < b->count - 1; ++j) {
            if (vec_distance_xy((char *)&a->points[i], &b->points[j]) < 0.5f) {
                if (i == 0) previousA = a->count - 2;
                else previousA = i - 1;
                if (j == 0) previousB = b->count - 2;
                else previousB = j - 1;
                nextA = (char *)((u8 *)a + 0x10 + ((i + 1)) * 16);
                nextB = (char *)((u8 *)b + 0x10 + ((j + 1)) * 16);
                if (vec_distance_xy(nextA, nextB) < 0.5f) {
                    *firstIndex = i; *secondIndex = j; return 1;
                }
                priorA = &a->points[previousA];
                if (vec_distance_xy(priorA, nextB) < 0.5f) {
                    *firstIndex = previousA; *secondIndex = j; return 1;
                }
                priorB = &b->points[previousB];
                if (vec_distance_xy(nextA, priorB) < 0.5f) {
                    *firstIndex = i; *secondIndex = previousB; return 1;
                }
                if (vec_distance_xy(priorA, priorB) < 0.5f) {
                    *firstIndex = previousA; *secondIndex = previousB; return 1;
                }
            }
        }
    }
    return 0;
}
