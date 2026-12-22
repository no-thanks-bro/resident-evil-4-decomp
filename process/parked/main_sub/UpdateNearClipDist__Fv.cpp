/* UpdateNearClipDist__Fv, src/main_sub.cpp. Best: 56.25% [flow]. late load: the original loads pG again
   after the store before it, ours keeps the value (process/notes/F2_compiler.md, "A rule that is too much").
   The plain form below fits otherwise. Next: try it again when the compiler has lost the rule. */
void UpdateNearClipDist()
{
    if (!STA_CK(STATUS_FLAG_33)) {
        ZNEAR = 100.0f;
    }
    STA_OFF(STATUS_FLAG_33);
}
