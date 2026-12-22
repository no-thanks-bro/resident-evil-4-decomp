/* SetGameTime__Fv, src/main_sub.cpp. Best: 72.41% [flow]. late load: the original loads pG again
   after the store before it, ours keeps the value (process/notes/F2_compiler.md, "A rule that is too much").
   The plain form below fits otherwise. Next: try it again when the compiler has lost the rule. */
void SetGameTime()
{
    pG->game_time += (int)OSGetTime() - pG->start_time;
    pG->start_time = (int)OSGetTime();
    if (pG->game_time > GAME_TIME_MAX) {
        pG->game_time = GAME_TIME_MAX;
    }
}
