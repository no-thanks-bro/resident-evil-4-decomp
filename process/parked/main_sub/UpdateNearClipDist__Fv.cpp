/* UpdateNearClipDist__Fv, src/main_sub.cpp. Best: 56.25% [flow], 15 instructions, the original 16. The original loads pG again behind
   the store to ZNEAR, ours keeps the value: also with the compiler that has lost the alias rule (SetGameTime matched with it).
   Tried: == 0, == false, STA_OFF in both branches, the flag word directly, ZNEAR through an inline function, a reference, a pointer.
   Next idea: STA_CK or STA_OFF in another form here (its other users in matched code), ZNEAR as a member of something. */
void UpdateNearClipDist()
{
    if (!STA_CK(STATUS_FLAG_33)) {
        ZNEAR = 100.0f;
    }
    STA_OFF(STATUS_FLAG_33);
}
