#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern char *g_moby_group_lists_l02[];
extern int g_moby_group_count_l02 __attribute__((sda));

typedef struct L02PairWordB {
    int a;
    int b;
} L02PairWordB;

extern L02PairWordB g_chickenbot_spark_params;

typedef struct L02PushBlock {
    char pad0[0x220];
    char m[0x104];
    float f324;
    char pad1[4];
    float f32C;
} L02PushBlock;

/* Draws a glowing billboard for every live Megacorp chickenbot in the owner's group. Each one's
   position comes from a fixed offset scaled by the bot's value at pvars +0x324 and run through
   its matrix at +0x220; the color blends between two colors by the value at +0x32C. */
void chickenbot_emit_sparks(Moby *owner)
{
    Vec4f offset;
    L02PairWordB spark_colors;
    float spark_position[4];
    unsigned short *group_list;
    unsigned short *entry;
    Moby *bot;
    L02PushBlock *bot_vars;
    int color;

    if (owner->group == 0xFF)
        return;
    group_list = (unsigned short *)g_moby_group_lists_l02[owner->group];
    if (group_list == 0)
        return;
    *(VecQuad *)&offset = 0;
    offset.x = 0.25f;
    offset.z = 0.1f;
    offset.w = 1.0f;
    spark_colors = g_chickenbot_spark_params;
    entry = (unsigned short *)g_moby_group_lists_l02[owner->group];
    while (owner->group != 0xFF && owner->group <= g_moby_group_count_l02 && entry != 0 &&
           ((entry != 0 && (short)entry[-1] >= 0) || entry == (unsigned short *)g_moby_group_lists_l02[owner->group])) {
        bot = &g_moby_pool_start_l02[*entry & 0x7FFF];
        if (bot == 0)
            break;
        if (bot->in_view != 0 && bot->oclass == MOBY_CLASS_MEGACORP_CHICKENBOT && bot->state != MOBY_FREE && bot->state != MOBY_DELETED) {
            bot_vars = bot->pvars;
            FastVecScale(spark_position, &offset, bot_vars->f324);
            transform_vector(spark_position, spark_position, bot_vars->m);
            color = FastTweenColor(spark_colors.a, spark_colors.b, bot_vars->f32C);
            gfx_l00_draw_billboard_quad(spark_position, color, bot_vars->f324 * 0.2f, 0.08f);
        }
        entry++;
    }
}
