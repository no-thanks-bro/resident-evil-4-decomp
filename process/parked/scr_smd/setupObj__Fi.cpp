/* main:0x275330 setupObj(int), src/scr_smd.cpp. Best: 98.02% [referent], and every byte is equal.
   The only two places are +0xB0 / +0xB8, "the original has two: main:0x450000 and 0x4568B0": the
   comparison reads the original wrongly. At +0xA4 `lui $v1, 0x45` stands in the delay slot of a `bnel`
   (it belongs to the load at +0xB8, behind the branch target); Image._walk_regs in tools/image.py lets
   it flow on to `sw $s0, 0x0($v1)` at +0xAC, which is only reached when the slot was not executed.
   Next: the write in the slot of a branch-likely must count on the way to the target only. Then this
   text is a match as it stands: put it in place of the INCLUDE_ASM line, and
   make setupObj, initObj, setObj, setSmx and setSmxData static (without a user in C they would be removed). */
static int setupObj(int no)
{
    SMD_WORK* wk = pSmd->getWorkPtr(0);

    for (int i = 0; i < pSmd->num; i++, wk++) {
        if (wk->group == SMD_GROUP_OFF) {
            continue;
        }
        cObjScr* obj = (cObjScr*)ScrMgr.createBack(cObjMgr::ID_SCR);
        if (obj == NULL) {
            continue;
        }
        initObj(obj);
        if (pGroupObj[wk->group] == NULL && wk->group != SMD_GROUP_NO) {
            pGroupObj[wk->group] = obj;
        }
        pObj[i] = obj;
        if (obj->smd_no != -2 && obj->smd_no != no) {
            continue;
        }
        obj->smd_no = no;
        if (!setObj(obj, wk)) {
            return -1;
        }
        if (pSmx) {
            if (wk->group != SMD_GROUP_NO) {
                setSmx(obj, wk->group);
            }
        }
        if (obj->field_0x11d == 0) {
            obj->be_flag &= ~0x20;
        }
        obj->matUpdate();
    }
    return 0;
}
