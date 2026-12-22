/* EmSetDieCnt__FP3cEm: late load of pG, again behind every store: 31.03%, the operations are the same otherwise. */
void EmSetDieCnt(cEm*)
{
    pG->kill_cnt++;
    pG->kill_cnt_all++;
    if (pG->kill_cnt >= 9999) {
        pG->kill_cnt = 9999;
    }
    if (pG->kill_cnt_all >= 9999) {
        pG->kill_cnt_all = 9999;
    }
}
