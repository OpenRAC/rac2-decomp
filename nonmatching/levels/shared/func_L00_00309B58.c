/* from src/levels/shared/gameplay/level/level_tables_and_ui_calls.c: C that compiles but does not link at its places yet */
/* Write state value 3 when bit 0x40 is clear in the absolute flag word; preserve the existing value otherwise. */
void func_L00_00309B58(void)
{
    if ((D_001A7424_2 & 0x40u) == 0)
        D_001A7420_3 = 3;
}
