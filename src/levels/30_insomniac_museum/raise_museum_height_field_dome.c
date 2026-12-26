#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
extern int g_museum_water_current_buffer __attribute__((sda));
extern float g_museum_water_heights[2][24][24];
/* Raises a round bump in the museum water surface around a point. */
void RaiseMuseumHeightFieldDome(int x, int y, float radius, float height) {
    int extent = FloatToInt(radius);
    int i,j;
    float rr = 2 * (radius * radius);
    for(j=y-extent;j<=y;j++) {
        for(i=x-extent;i<=x;i++) {
            float d = square_root((float)((x-i)*(x-i)+(y-j)*(y-j)));
            float h = height * square_root(rr-d*d);
            if(h < g_museum_water_heights[g_museum_water_current_buffer][i][j]) h=g_museum_water_heights[g_museum_water_current_buffer][i][j];
            g_museum_water_heights[g_museum_water_current_buffer][i][j]=h;
            g_museum_water_heights[g_museum_water_current_buffer][x+(x-i)][j]=h;
            g_museum_water_heights[g_museum_water_current_buffer][i][y+(y-j)]=h;
            g_museum_water_heights[g_museum_water_current_buffer][x+(x-i)][y+(y-j)]=h;
        }
    }
}
