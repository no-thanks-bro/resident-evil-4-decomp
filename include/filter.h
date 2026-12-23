#ifndef FILTER_H
#define FILTER_H

#include "types.h"
#include "filter_base.h"
#include "new.h"
#include "vector.h"

class ADJUSTSCREEN : public FILTER {
public:
    virtual void Trans();
    virtual void Init() {}
    virtual void Draw();

    static void Render(void*);
};

/* Their places in the list */
enum FILTER_NO {
    FILTER_NO_00,
    FILTER_NO_03,
    FILTER_NO_01,
    FILTER_NO_0C,
    FILTER_NO_09,
    FILTER_NO_06,
    FILTER_NO_ADJUST,
    FILTER_NO_07,
    FILTER_NO_0A,
    FILTER_NO_0D
};

/* The list of all filters. */
class FILTER_LIST {
public:
    _STL::vector<FILTER*, cAllocator<FILTER*> >* list;

    FILTER_LIST() : list(NULL) {}
    ~FILTER_LIST() {}
    void init(u32 max)
    {
        if (list) {
            delete list;
            list = NULL;
        }
        cAllocator<FILTER*> allocator;
        list = new _STL::vector<FILTER*, cAllocator<FILTER*> >(allocator);
        list->reserve(max);
    }
    void free()
    {
        if (list) {
            delete list;
            list = NULL;
        }
    }
    void add(FILTER* filter) { list->push_back(filter); }
    FILTER* get(u32 no)
    {
        if (no >= list->size()) {
            return NULL;
        }
        return list->at(no);
    }
};

extern FILTER_LIST g_filter;

extern int filter_test;

int FilterInit();
int FilterRoomInit();
void FilterTrans();

#endif
