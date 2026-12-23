#ifndef NEW_H
#define NEW_H

#include "new_place.h"

/* The part of the C++ library's header that the game's files need. */

class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char* what() const;
};

class bad_alloc : public exception {
public:
    virtual const char* what() const { return "bad_alloc"; }
};

#endif
