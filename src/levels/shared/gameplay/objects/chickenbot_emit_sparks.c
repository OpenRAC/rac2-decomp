#include "common.h"
#include "structs/vector.h"


extern char *g_moby_l02_pool __attribute__((sda));
extern char *g_entity_group_lists[];
extern int g_group_max_index __attribute__((sda));

typedef struct L02PairWordB {
    int a;
    int b;
} L02PairWordB;

extern L02PairWordB g_chickenbot_spark_params;

extern void FastVecScale(void *, void *, float);
extern void transform_vector(void *, void *, void *);
extern int FastTweenColor(int, int, float);
extern void gfx_l00_draw_billboard_quad(void *, int, float, float);

typedef struct L02Vec4 {
    float x, y, z, w;
} L02Vec4;

typedef struct L02PushBlock {
    char pad0[0x220];
    char m[0x104];
    float f324;
    char pad1[4];
    float f32C;
} L02PushBlock;

typedef struct L02PushEntity {
    char pad0[0x20];
    unsigned char state;
    char pad1[0x10];
    unsigned char f31;
    char pad2[0x36];
    L02PushBlock *obj;
    char pad3[0x3E];
    short type;
} L02PushEntity;

typedef struct L02PushObject {
    char pad[0x21];
    unsigned char group;
} L02PushObject;

/* Draws a glowing billboard for every live Megacorp chickenbot in the owner's group. Each one's
   position comes from a fixed offset scaled by the bot's value at pvars +0x324 and run through
   its matrix at +0x220; the color blends between two colors by the value at +0x32C. */
void chickenbot_emit_sparks(L02PushObject *owner)
{
    L02Vec4 offset;
    L02PairWordB spark_colors;
    float spark_position[4];
    unsigned short *group_list;
    unsigned short *entry;
    L02PushEntity *bot;
    L02PushBlock *bot_vars;
    int color;

    if (owner->group == 0xFF)
        return;
    group_list = (unsigned short *)g_entity_group_lists[owner->group];
    if (group_list == 0)
        return;
    *(VecQuad *)&offset = 0;
    offset.x = 0.25f;
    offset.z = 0.1f;
    offset.w = 1.0f;
    spark_colors = g_chickenbot_spark_params;
    entry = (unsigned short *)g_entity_group_lists[owner->group];
    while (owner->group != 0xFF && owner->group <= g_group_max_index && entry != 0 &&
           ((entry != 0 && (short)entry[-1] >= 0) || entry == (unsigned short *)g_entity_group_lists[owner->group])) {
        bot = (L02PushEntity *)(g_moby_l02_pool + ((*entry & 0x7FFF) << 8));
        if (bot == 0)
            break;
        if (bot->f31 != 0 && bot->type == MOBY_CLASS_MEGACORP_CHICKENBOT && bot->state != 0xFE && bot->state != 0xFD) {
            bot_vars = bot->obj;
            FastVecScale(spark_position, &offset, bot_vars->f324);
            transform_vector(spark_position, spark_position, (char *)bot_vars + 0x220);
            color = FastTweenColor(spark_colors.a, spark_colors.b, bot_vars->f32C);
            gfx_l00_draw_billboard_quad(spark_position, color, bot_vars->f324 * 0.2f, 0.08f);
        }
        entry++;
    }
}
