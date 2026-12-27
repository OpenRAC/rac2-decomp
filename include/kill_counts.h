#ifndef KILL_COUNTS_H
#define KILL_COUNTS_H

/*
 * How often each moby was killed (g_moby_kill_counts): 1024 bytes for a level, two mobys in a byte.
 * An odd uid has bits 4 to 6, an even one bits 0 to 2, so the count stops at 7. Rewards go down with
 * it (scale_by_kill_count).
 */
#define KILL_COUNT_BYTE_ON(level, uid) g_moby_kill_counts[((s16)(uid) >> 1) + (level) * 0x400]
#define KILL_COUNT_BYTE(uid) KILL_COUNT_BYTE_ON(g_current_map_index, uid)

/* The count of a uid in its byte. */
#define KILL_COUNT_IN(byte, uid) (((uid) & 1) ? (((byte) >> 4) & 7) : ((byte) & 7))

#endif /* KILL_COUNTS_H */
