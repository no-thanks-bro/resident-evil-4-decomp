#include "cstring.h"
#include "libc.h"

/* The text of a string that has none */
const char* const cString::m_null = "";

/* The game removed all functions of this file. They are written here as such a class has them. */

/* An empty text.
   GUESS: the game removed this function; known is only its last instruction, sw v1, 0(a0). */
cString::cString() : m_str((char*)m_null)
{
}

/* A copy of a text.
   GUESS: the game removed this function; known is only that its stack frame has 0x30 bytes and its number of instructions is odd. */
cString::cString(const char* str)
{
    if (str == NULL) {
        m_str = (char*)m_null;
    } else {
        m_str = new char[strlen(str) + 1];
        strcpy(m_str, str);
    }
}

/* Gives the room back.
   GUESS: the game removed this function; nothing of it is left. */
cString::~cString()
{
    if (m_str != m_null) {
        delete[] m_str;
    }
}

/* Takes over another text.
   GUESS: the game removed this function; known is only that its stack frame has 0x40 bytes and its number of instructions is odd. */
cString& cString::operator=(const char* str)
{
    if (str == m_str) {
        return *this;
    }

    char* buf = new char[strlen(str) + 1];

    strcpy(buf, str);
    if (m_str != m_null) {
        delete[] m_str;
    }
    m_str = buf;
    return *this;
}

/* Puts a text behind this one.
   GUESS: the game removed this function; known is only that its stack frame has 0x40 bytes and its number of instructions is odd. */
cString& cString::operator+=(const char* str)
{
    char* buf = new char[strlen(m_str) + strlen(str) + 1];

    strcpy(buf, m_str);
    strcat(buf, str);
    if (m_str != m_null) {
        delete[] m_str;
    }
    m_str = buf;
    return *this;
}

/* Its number of characters.
   GUESS: the game removed this function; known is only that its stack frame has 0x10 bytes and its number of instructions is odd. */
int cString::length() const
{
    return strlen(m_str);
}

/* As strcmp().
   GUESS: the game removed this function; known is only that its stack frame has 0x10 bytes and its number of instructions is odd. */
int cString::compare(const char* str) const
{
    return strcmp(m_str, str);
}
