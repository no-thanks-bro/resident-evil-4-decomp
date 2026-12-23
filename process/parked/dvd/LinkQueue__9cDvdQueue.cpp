/* 50.0%, class regs, 42 instructions as the original: the whole code is the same, only $a1 and $a2 are exchanged (game: this = a1, p = a2).
   Tried: the ends as goto, return, inline function with a parameter (Dvd.wait then leaves the loop), for with p = q, p->next instead of q,
   order of the comparisons, setResult written out, declarations first. Next: what gives `this` more uses, or p fewer, before register allocation. */
int cDvdQueue::LinkQueue()
{
    if (Dvd.wait == NULL) {
        Dvd.wait = this;
    } else {
        cDvdQueue* p = Dvd.wait;
        for (;;) {
            if (p == Dvd.wait && prio < p->prio) {
                next = p;
                Dvd.wait = this;
                goto done;
            }
            cDvdQueue* q = p->next;
            if (q == NULL) {
                p->next = this;
                break;
            }
            if (prio < q->prio) {
                next = q;
                p->next = this;
                goto done;
            }
            p = q;
        }
    }
    next = NULL;
done:
    setResult(0);
    return id;
}
