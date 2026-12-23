#ifndef CSTRING_H
#define CSTRING_H

#include "types.h"

/* A text that takes its room from the heap */
class cString {
public:
    char* m_str; /* 0x00 */

    static const char* const m_null;

    cString();
    cString(const char* str);
    ~cString();
    cString& operator=(const char* str);
    cString& operator+=(const char* str);
    int length() const;
    int compare(const char* str) const;
};

#endif
