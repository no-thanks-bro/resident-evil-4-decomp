#ifndef NEW_PLACE_H
#define NEW_PLACE_H

/* An object is made in memory that is there already. */
inline void* operator new(unsigned int, void* p) throw() { return p; }
inline void* operator new[](unsigned int, void* p) throw() { return p; }

#endif
