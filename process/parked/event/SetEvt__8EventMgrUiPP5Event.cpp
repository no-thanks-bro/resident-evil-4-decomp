/* 72.92%, 48 of 48 instructions, class [flow]: the failing tests jump to different `return 0`, and adr is copied to $a3 first,
 * then to $a1 behind the first test (ours uses the parameter itself). Tried: head or adr for the tests, `||` or two ifs for the
 * calls, `if (a && b) { ...; return 1; }`. Next idea: the test of the id is an inline function shared with SetEvd that takes a char*. */
int EventMgr::SetEvt(u32 adr, Event** out)
{
    EVD_HEAD* head = (EVD_HEAD*)adr;
    Event* event;

    if (pG->stop_flag[0] & 0x400) {
        return 0;
    }
    if (out) {
        *out = NULL;
    }
    if (head->id != EVD_ID || head->id2 != 't') {
        return 0;
    }
    char* evt_name = (char*)adr;
    if (!EvtMgr.SetEvd(evt_name, adr, 0, 2)) {
        return 0;
    }
    if (!EvtMgr.SetEvt(evt_name, &event)) {
        return 0;
    }
    if (out) {
        *out = event;
    }
    return 1;
}
