#include "Cursor.h"

// TODO Реализуй методы и определи поля в Cursor.h.
Cursor::Cursor(std::size_t length) {}
std::size_t Cursor::length() const { return 0; }
std::size_t Cursor::position() const { return 0; }
std::size_t Cursor::remaining() const { return 0; }
bool Cursor::seek(std::size_t pos) { return false; }
std::size_t Cursor::take(std::size_t requested) { return 0; }
void Cursor::reset(std::size_t length) {}
