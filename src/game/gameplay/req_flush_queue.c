#include "common.h"
#include "game/gameplay.h"
#include "game/save.h"

void req_mark_queued_in_flag_table(int);

void req_reset_owner_queue(void*);

/* Ordinary integer controller and queue-launch algorithm; static proposals. */

/* Marks every request in the queue as used, clears its first word and resets the queue. */
void req_flush_queue(void *queue)
{
  req_mark_queued_in_flag_table((int)queue);
  *(unsigned int *)queue = 0;
  req_reset_owner_queue(queue);
}
