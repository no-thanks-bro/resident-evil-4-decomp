#include "ps2ot.h"
#include "new.h"

u32 PS2OT::m_num;
OT_ENTRY PS2OT::ot_buff[ENTRY_NUM];

/* Takes entries from the buffer that all tables share. */
OT_ENTRY* PS2OT::create(u32 num)
{
    if (m_num >= ENTRY_NUM) {
        return NULL;
    }
    OT_ENTRY* top = &ot_buff[m_num];
    OT_ENTRY* entry = top;
    for (u32 i = 0; i < num; i++) {
        entry->data = NULL;
        entry->func = NULL;
        entry->next = NULL;
        entry++;
    }
    m_num += num;
    return top;
}

void PS2OT::reset()
{
    m_ot = create(m_size + 1);
    for (u32 i = 0; i < m_size; i++) {
        m_ot[i].next = &m_ot[i + 1];
    }
}

/* The entries with high numbers are drawn first. */
void PS2OT::append(void* data, void (*func)(void*), u16 no)
{
    OT_ENTRY* entry = create(1);

    if (entry != NULL) {
        if (no >= m_size) {
            no = m_size - 1;
        }
        no = m_size - no;
        entry->data = data;
        entry->func = func;
        entry->next = m_ot[no].next;
        m_ot[no].next = entry;
    }
}

void PS2OT::exec()
{
    OT_ENTRY* entry = m_ot;

    while (entry != NULL) {
        if (entry->data != NULL) {
            entry->func(entry->data);
        }
        entry = entry->next;
    }
}
