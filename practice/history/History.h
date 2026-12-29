#pragma once
#include <cstddef>

struct History
{
    float* buffer;
    std::size_t capacity;
    std::size_t next;  // Куда писать следующий сэмпл
    std::size_t used;  // Сколько ячеек уже заполнено
};

void remember(History& h, const float* src, std::size_t n);

std::size_t copyRecent(const History& h, float* dst, std::size_t count);
