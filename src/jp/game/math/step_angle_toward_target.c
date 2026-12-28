#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/bobbing_spinning_object.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/particles.h"
#include "globals/snd_indexed_table.h"
#include "globals/explosion_spark_colors.h"

extern const SndIndexedTable g_snd_indexed_table;

extern void msg_box_show_short_text_id_jp(int, int);

extern int ForceClaimNotice(int, int, int);

/* Plays the entry of the 21-entry table the clamped index picks; entry 3 goes through the
   other player. */
void snd_play_indexed_jp(int index)
{
    SndIndexedTable sounds = g_snd_indexed_table;

    if (index < 0)
        index = 0;
    if (index > 20)
        index = 20;
    if (index == 3)
        msg_box_show_short_text_id_jp(sounds.items[3], 0xF0);
    else
        ForceClaimNotice(8, sounds.items[index], 0xB4);
}
