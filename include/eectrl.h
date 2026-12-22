/* System control instructions, for which the compiler has no way of its own. */
#ifndef EECTRL_H
#define EECTRL_H

/* Waits until everything written before is in memory. */
inline void SyncL()
{
    asm volatile("sync");
}

/* Waits until the pipeline is empty. */
inline void SyncP()
{
    asm volatile("sync.p");
}

/* The end of an interrupt handler */
inline void ExitHandler()
{
    asm volatile("sync\n"
                 "ei");
}

/* Waits for the DMA channels that are chosen in D_PCR. */
inline void WaitDma()
{
    asm volatile("bc0t 1f\n"
                 "0:\n"
                 "nop\n"
                 "nop\n"
                 "nop\n"
                 "nop\n"
                 "bc0f 0b\n"
                 "nop\n"
                 "1:");
}

/* Waits until the vector unit 1 has ended its program. */
inline void WaitVu1()
{
    asm volatile("0:\n"
                 "cfc2 $6, $vi29\n"
                 "andi $2, $6, 0x100\n"
                 "nop\n"
                 "nop\n"
                 "nop\n"
                 "nop\n"
                 "bnez $2, 0b\n"
                 "nop"
                 : : : "$2", "$6");
}

#endif
