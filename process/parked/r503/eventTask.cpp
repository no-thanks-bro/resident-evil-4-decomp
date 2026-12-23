/* func_000113F0 of r503 (0xA8 bytes): MATCH, 100%, not parked for its code.
 * The function is in the game but has no user (refs.py: 0 users), so tools/check_rules.py refuses it ("nothing in the source uses it").
 * Its GUESS mark would be false: the game did not remove this function. Needs a decision of the main session about the rule;
 * then this text replaces the INCLUDE_ASM line at the end of src/modules/r503.cpp and the room is complete. */
static void eventTask()
{
    EvtMgr.EvtReadExec("event/evd/r503s00.evd", 0, 0x10);
    FadeOut(1, 0);
    SceSleep(10);
    SYS_ON(SYSTEM_FLAG_05);
    SceExit();
}
