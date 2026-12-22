/* late load. 45.6%, class order: the game loads `pSys` behind the store to pG->field_0x54, ours before it, which gives other registers to the copy of the table. */
void OptionDataRead()
{
    DVD_READINFO info;
    int file[12] = { 0x8E9, 0x568, 0x568, 0x692, 0x637, 0x5C3, 0x6ED, 0x568, 0x568 }; /* for each language */
    int req;

    pG->field_0x54 = (u32*)OPTION_DATA_ADDR;
    req = DvdRead(file[pSys->field_0x08], OPTION_DATA_ADDR, 0, 0, 0, 1, SOURCE_FILE, 527);
    Dvd.ReadCheck(req, &info);
}
