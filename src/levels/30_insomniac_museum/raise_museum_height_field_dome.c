#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
extern int g_copy_source_index_l30 __attribute__((sda));
extern float g_museum_water_grids_l30[2][24][24];
/* Raises a round bump in the museum water surface around a point. */
void RaiseMuseumHeightFieldDome(int x, int y, float radius, float height) {
    int extent = FloatToInt(radius);
    int i,j;
    float rr = 2 * (radius * radius);
    for(j=y-extent;j<=y;j++) {
        for(i=x-extent;i<=x;i++) {
            float d = square_root((float)((x-i)*(x-i)+(y-j)*(y-j)));
            float h = height * square_root(rr-d*d);
            if(h < g_museum_water_grids_l30[g_copy_source_index_l30][i][j]) h=g_museum_water_grids_l30[g_copy_source_index_l30][i][j];
            g_museum_water_grids_l30[g_copy_source_index_l30][i][j]=h;
            g_museum_water_grids_l30[g_copy_source_index_l30][x+(x-i)][j]=h;
            g_museum_water_grids_l30[g_copy_source_index_l30][i][y+(y-j)]=h;
            g_museum_water_grids_l30[g_copy_source_index_l30][x+(x-i)][y+(y-j)]=h;
        }
    }
}
