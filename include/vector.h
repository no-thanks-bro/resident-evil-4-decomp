/* The growing array of the C++ library (STLport), as far as the game uses it. */
#ifndef VECTOR_H
#define VECTOR_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "new_place.h"

/* The game's allocator: the memory comes from its own heap. */
template <class T> class cAllocator {
public:
    cAllocator() {}
    ~cAllocator() {}
    T* allocate(u32 n) { return (T*)mem_alloc(n * sizeof(T), NULL, 0, true, 0, 16); }
    void deallocate(T* p, u32) { Mem_free(p); }
};

namespace _STL {

inline void __stl_throw_range_error(const char* msg)
{
    puts(msg);
    abort();
}

template <class T> inline const T& max(const T& a, const T& b) { return a < b ? b : a; }

template <class T> inline void _Construct(T* p, const T& value) { new (p) T(value); }

inline void* __copy_trivial(const void* first, const void* last, void* result)
{
    return last == first ? result : (char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first);
}

/* Says that a type needs no destructor. */
struct __true_type {};

template <class T> inline void __destroy_aux(T*, T*, const __true_type&) {}
template <class T> inline void _Destroy(T* first, T* last) { __destroy_aux(first, last, __true_type()); }

template <class T, class Size> inline T* fill_n(T* first, Size n, const T& value)
{
    for (; n > 0; --n, ++first) {
        *first = value;
    }
    return first;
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
    ~vector() { _Destroy(_M_start, _M_finish); }

    iterator begin() { return _M_start; }
    iterator end() { return _M_finish; }
    size_type size() const { return size_type(_M_finish - _M_start); }
    size_type capacity() const { return size_type(_M_end_of_storage._M_data - _M_start); }
    T& operator[](size_type n) { return *(begin() + n); }
    T& at(size_type n)
    {
        _M_range_check(n);
        return (*this)[n];
    }

    void reserve(size_type n);
    void push_back(const T& x)
    {
        if (_M_finish != _M_end_of_storage._M_data) {
            _Construct(_M_finish, x);
            ++_M_finish;
        } else {
            _M_insert_overflow(_M_finish, x, 1);
        }
    }

protected:
    /* Puts n elements at the end when the storage is full: into a new one of at least twice the size. */
    void _M_insert_overflow(T* position, const T& x, size_type n)
    {
        const size_type old_size = size();
        const size_type len = old_size + max(old_size, n);
        T* new_start = _M_end_of_storage.allocate(len);
        T* new_finish = (T*)__copy_trivial(_M_start, position, new_start);
        new_finish = fill_n(new_finish, n, x);
        _M_clear();
        _M_set(new_start, new_finish, new_start + len);
    }
    T* _M_allocate_and_copy(size_type n, T* first, T* last)
    {
        T* result = _M_end_of_storage.allocate(n);
        __copy_trivial(first, last, result);
        return result;
    }
    void _M_clear()
    {
        if (_M_start) {
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
        }
    }
    void _M_set(T* start, T* finish, T* end_of_storage)
    {
        _M_start = start;
        _M_finish = finish;
        _M_end_of_storage._M_data = end_of_storage;
    }
    void _M_range_check(size_type n) const
    {
        if (n >= size()) {
            __stl_throw_range_error("vector");
        }
    }
};

/* Makes the storage at least n elements big. */
template <class T, class Alloc> void vector<T, Alloc>::reserve(size_type n)
{
    if (capacity() < n) {
        const size_type old_size = size();
        T* tmp;
        if (_M_start) {
            tmp = _M_allocate_and_copy(n, _M_start, _M_finish);
            _M_clear();
        } else {
            tmp = _M_end_of_storage.allocate(n);
        }
        _M_set(tmp, tmp + old_size, tmp + n);
    }
}

}

#endif
