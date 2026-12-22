#ifndef PTR_H
#define PTR_H

/* A pointer of the game's global state: a small class, so every use of it reads the variable. */
template <class T> struct cPtr {
    T* p;

    operator T*() { return p; }
    T* operator->() { return p; }
};

#endif
