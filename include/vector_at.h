#ifndef VECTOR_AT_H
#define VECTOR_AT_H

#include "vector.h"

/* The element of a list of pointers; a number that is too big ends the game. */
inline void* VectorAt(_STL::vector<void*, cAllocator<void*> >* list, u32 no)
{
    return list->at(no);
}

#endif
