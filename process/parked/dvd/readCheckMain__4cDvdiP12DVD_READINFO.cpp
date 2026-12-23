/* 98.7%, class flow, 149 instructions as the original: only the branch of `case 2` without DVD_LEAVE goes one instruction too far
   (the game: to the shared `ret = 0` of case 0/1, like case 3 and 4).
   With `else ret = 0;` in all three the branches are right, but info and ret exchange $s1 and $s2 (87.3%): ret then has one use too many.
   With the else missing in one of case 3 / case 4: 99.3%, that branch is the wrong one then.
   Tried: goto to one `ret = 0`, fall through from case 4, no start value, early returns, struct copies instead of memcpy. */
/* Returns 1 when the file is there, 0 when not yet, or an error (< 0). */
int cDvd::readCheckMain(int id, DVD_READINFO* info)
{
    int ret = 0;

    if (id >= 0) {
        cDvdQueue* q = getQueuePtr(id);
        if (q) {
            switch (q->getResult()) {
            case 2:
                if (q->flag & DVD_LEAVE) {
                    if (info) {
                        memcpy(info->addr, q->block_addr, sizeof(info->addr));
                        memcpy(info->size, q->block_size, sizeof(info->size));
                        info->mram_size = q->mram_size;
                        info->aram_size = q->aram_size;
                    }
                    q->PushQueue();
                    ret = 1;
                }
                break;
            case 3:
                if (q->flag & DVD_LEAVE) {
                    ret = -4;
                    q->ErrMemFree();
                    q->PushQueue();
                } else {
                    ret = 0;
                }
                break;
            case 4:
                if (q->flag & DVD_LEAVE) {
                    ret = q->error;
                    q->ErrMemFree();
                    q->PushQueue();
                } else {
                    ret = 0;
                }
                break;
            case 0:
            case 1:
                ret = 0;
                break;
            }
        } else {
            ret = -5;
        }
    } else {
        ret = id;
    }
    return ret;
}
