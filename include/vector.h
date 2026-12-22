/* The growing array of the C++ library (STLport), as far as the game uses it. */
#ifndef VECTOR_H
#define VECTOR_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "new.h"

/* The game's allocator: the memory comes from its own heap. */
template <class T> class cAllocator {
public:
    T* allocate(u32 n) { return (T*)mem_alloc(n * sizeof(T), NULL, 0, true, 13, 16); }
    void deallocate(T* p, u32) { Mem_free(p); }
};

namespace _STL {

inline void __stl_throw_range_error(const char* msg)
{
    puts(msg);
    abort();
}

/* The end of the storage together with the allocator, which has no data of its own. */
template <class Value, class T, class Alloc> class _STLP_alloc_proxy : public Alloc {
public:
    Value _M_data;

    _STLP_alloc_proxy(const Alloc& a, Value p) : Alloc(a), _M_data(p) {}
};

template <class T, class Alloc> class _Vector_base {
public:
    _Vector_base(const Alloc& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0) {}
    ~_Vector_base()
    {
        if (_M_start) {
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
        }
    }

protected:
    T* _M_start;                                         /* 0x00 */
    T* _M_finish;                                        /* 0x04 */
    _STLP_alloc_proxy<T*, T, Alloc> _M_end_of_storage;   /* 0x08 */
};

template <class T, class Alloc> class vector : public _Vector_base<T, Alloc> {
public:
    typedef u32 size_type;
    typedef T* iterator;

    explicit vector(const Alloc& a = Alloc()) : _Vector_base<T, Alloc>(a) {}

    iterator begin() { return _M_start; }
    iterator end() { return _M_finish; }
    size_type size() const { return size_type(_M_finish - _M_start); }
    T& operator[](size_type n) { return *(begin() + n); }
    T& at(size_type n)
    {
        _M_range_check(n);
        return (*this)[n];
    }

    void reserve(size_type n);

protected:
    void _M_range_check(size_type n) const
    {
        if (n >= size()) {
            __stl_throw_range_error("vector");
        }
    }
};

}

#endif
