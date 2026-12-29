#pragma once

#include <cstddef>
#include <cstdint>
#include <meta>
#include <type_traits>

#include "debug.hpp"

#include "buffer.hpp"

uint32_t deserialize_array(void *array, uint32_t elem_size, uint32_t num_elem, binser::ReadBuffer& buffer) {
  uint32_t byte_size = elem_size * num_elem;
  uint32_t remaining_size = buffer.remainSize();

  if (remaining_size < byte_size) {
    return 0;
  }

  remaining_size = buffer.read(array, byte_size);

  return remaining_size;
}

template <typename T>
uint32_t deserialize(T& value, binser::ReadBuffer& buffer, std::size_t depth = 0) {
  uint32_t remaining_size = buffer.remainSize();

  #if DEBUG_ENABLED
  constexpr std::string_view type_name = std::meta::display_string_of(^^T);
  #endif

  if constexpr (std::is_class<T>::value) {
    #if DEBUG_ENABLED
    std::printf("<%s> {\n", type_name.data());
    #endif

    static constexpr auto members_info_array = std::define_static_array(
      std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked())
    );

    template for (constexpr auto member_info : members_info_array) {
      #if DEBUG_ENABLED 
      print_indent(depth + 1);
      #endif

      constexpr auto member_name = std::meta::identifier_of(member_info);

      #if DEBUG_ENABLED
      std::printf("%s: ", member_name.data());
      #endif

      remaining_size = deserialize(value.[:member_info:], buffer, depth + 1);

      #if DEBUG_ENABLED
      std::printf("\n");
      #endif
    }

    #if DEBUG_ENABLED
    print_indent(depth);
    std::printf("}");
    #endif
  }
  else if constexpr (std::is_array<T>::value) { // T が配列
    // 配列の要素数を取得
    constexpr std::size_t size = std::extent<T>::value;
    // 配列の要素型を取得
    using elem_t = std::remove_extent<T>::type;

    if constexpr ( // 配列要素が 配列 or 構造体(class)
      std::is_array_v<elem_t> || std::is_class_v<elem_t>
    ) {
      #if DEBUG_ENABLED
      std::printf("<%s> [\n", type_name.data());
      #endif

      for (std::size_t i = 0; i < size; ++i) {
        #if DEBUG_ENABLED
        print_indent(depth + 1);
        #endif

        remaining_size = deserialize(value[i], buffer, depth + 1);

        if (remaining_size == 0) {
          #if DEBUG_ENABLED
          std::printf("Error: Buffer overflow while writing array element.\n");
          #endif
          return 0;
        }

        #if DEBUG_ENABLED
        if (i + 1 < size) {
          std::printf(",");
        }
        #endif

        #if DEBUG_ENABLED
        std::printf("\n");
        #endif
      }

      #if DEBUG_ENABLED
      print_indent(depth);
      std::printf("]");
      #endif
    } 
    else { // 配列の要素 elem_t が配列でなく，かつ is_class でないなら，直の for で展開
      if (remaining_size == 0) {
        #if DEBUG_ENABLED
        std::printf("Error: Buffer overflow while reading array (basic-elem).\n");
        #endif
        return 0;
      }

      #if DEBUG_ENABLED
      std::printf("<%s> ", type_name.data());
      #endif

      remaining_size = deserialize_array(value, sizeof(elem_t), size, buffer);

      #if DEBUG_ENABLED
      std::printf("[");
      for (uint32_t i = 0; i < size; i++) {
        std::cout << value[i];
        if (i != size - 1) {
          std::printf(", ");
        }
      }
      std::printf("]");
      #endif
    }
  } 
  else { // 基本型
    remaining_size = buffer.read(reinterpret_cast<uint8_t *>(&value), sizeof(T));

    #if DEBUG_ENABLED
    std::printf("<%s> ", type_name.data());
    std::cout << value;
    #endif
  }

  if (remaining_size == 0) {
    #if DEBUG_ENABLED
    std::printf("Error: Buffer overflow while writing value.\n");
    #endif
    return 0;
  }

  return remaining_size;
}
