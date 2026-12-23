/* Best 91.3%, code: ours has dsll32, dsra32 behind the lhu of flag and time. Tried: bool and int as return type, the inline
   cDmgInfo::isDamage and its text written out. */

int cEmWrap::isDamage()
{
    if (isAlive() == true) {
        return em->dmg_info.isDamage();
    }
    err("EM_SET_NO(%d) cEmWrap::isDamage error", no);
    return 0;
}
