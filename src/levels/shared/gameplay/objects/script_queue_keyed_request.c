#include "common.h"
#include "structs/music.h"
/* Unless 0x48 already holds the key with no pending value at 0x3C, stores the key at 0x48
   when 0x4E and 0x96 are clear, and otherwise queues it at 0x3C/0x3E. Own unit:
   -frac2-gcse-unsplit-edges lets PRE share the table's high half between the head and
   the tail block. */


/* Queues a request key and value in a small table, unless the same key is already set and nothing is waiting. */
void script_queue_keyed_request(int request_key, int request_value)
{
    MusicStreamState *request_table = &g_music_state;

    if (request_table->primary.track == request_key && request_table->requested_track == -1)
        return;
    if (request_key != -1)
        request_key &= 0xFF;
    if (request_value != -1)
        request_key &= 0xFF;
    if (request_table->primary.state == 0 && request_table->transition.state == 0) {
        request_table->primary.track = request_key;
        return;
    }
    {
        MusicStreamState *table_again = &g_music_state;

        table_again->requested_track = request_key;
        table_again->requested_transition_track = request_value;
    }
}
