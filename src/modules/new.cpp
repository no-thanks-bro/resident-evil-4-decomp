/* The operator new of the library, in every module. */
#include "angle.h"
#include "main_mem.h"
#include "unit.h"

void* operator new(u32 size)
{
    void* p = mem_calloc(size, "operator new", 0, true, 13, 16);
    return p;
}

void* operator new[](u32 size)
{
    void* p = mem_calloc(size, "operator new", 0, true, 13, 16);
    return p;
}

void operator delete(void* p)
{
    Mem_free(p);
}

void operator delete[](void* p)
{
    Mem_free(p);
}
