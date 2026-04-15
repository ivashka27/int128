#include "int128.hpp"

int128::int128() : lo(0), hi(0) {}
int128::int128(int64_t number) : lo(number), hi(number < 0 ? 0ULL : 0) {}