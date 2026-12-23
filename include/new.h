#ifndef NEW_H
#define NEW_H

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

inline void* operator new(unsigned int, void* p) throw() { return p; }
inline void* operator new[](unsigned int, void* p) throw() { return p; }

#endif
