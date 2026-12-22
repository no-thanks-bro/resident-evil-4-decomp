/* late load. 82.8%, class code: only `pG` that the game loads again after each store to a member of it (4 places) is missing; everything else fits. */
void ReadAreaData()
{
    char name[0x40];
    char low[0x40];
    int no;
    int req;

    sprintf(name, "st%x/r%03x.dat", pG->stage, pG->room_no);
    if (SYS_CK(SYSTEM_FLAG_06)) {
        SYS_OFF(SYSTEM_FLAG_06);
    } else {
        StopwatchStart();
        if (SCF_CK(SCENARIO_FLAG_36) && (pG->room_no == 0x331 || pG->room_no == 0x333)) {
            sprintf(low, "ST%x\\R%03x.DAT", pG->stage, pG->room_no);
            no = 0x1202;
            for (;;) {
                if (!(no & 0xFFF)) {
                    no = DVDNameToIndex(0, name);
                    break;
                }
                if (strcmp(low, DVDIndexToName(no)) == 0) {
                    break;
                }
                no--;
            }
        } else {
            no = DVDNameToIndex(0, name);
        }
        if (isSndFile(no)) {
            req = DvdRead(no - 1, 0, 0, 0, 0, 0x8100, SOURCE_FILE, 385);
            while (Dvd.ReadCheck(req, NULL, NULL, NULL) != 1) {
                TaskSleep(1);
            }
        }
        req = DvdRead(no, 0, 0, 0, 0, 0x104, SOURCE_FILE, 392);
        while (Dvd.ReadCheck(req, NULL, NULL, (u32*)&pG->room_data) != 1) {
            TaskSleep(1);
        }
        StopwatchStop(NULL);
    }
    pG->field_0x7e14 = (u32*)GetDataExt(pG->room_data, "RTP", 0);
    pG->field_0x7e08 = (u32*)GetDataExt(pG->room_data, "MDT", 0);
    pG->field_0x7e1c = (u32*)GetDataExt(pG->room_data, "OSD", 0);
    pG->field_0x7e18 = (u32*)GetDataExt(pG->room_data, "EMI", 0);
}
