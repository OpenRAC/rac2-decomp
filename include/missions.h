#ifndef MISSIONS_H
#define MISSIONS_H

/*
 * Every level has 16 missions, and the save keeps one byte for each (g_saved_mission_flags).
 * Moby.mission says which one a moby belongs to, or MISSION_NONE (structs/moby.h).
 * mission_set_done sets the bit.
 */
#define MISSION_DONE 0x80

/* Not zero when a mission of a level is done. The file declares the table and the level index. */
#define MISSION_IS_DONE_ON(level, mission) (D_0019B2E8[(mission) + (level) * 16] & MISSION_DONE)
#define MISSION_IS_DONE(mission) MISSION_IS_DONE_ON(g_current_map_index, mission)

#endif /* MISSIONS_H */
