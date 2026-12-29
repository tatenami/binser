#pragma once

#define DEBUG_ENABLED 0

#if DEBUG_ENABLED
#include <cstdio>
#include <iostream>
#include <string_view>
#endif

#if DEBUG_ENABLED
void print_indent(std::size_t depth) {
  for (std::size_t i = 0; i < depth; ++i) {
    std::printf("  ");
  }
}
#endif