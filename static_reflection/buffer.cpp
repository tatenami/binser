#include "buffer.hpp"
#include <cstddef>
#include <cstdint>

namespace binser 
{

BinaryBuffer::BinaryBuffer(uint8_t *buf, uint32_t capacity) {
  this->buf_ = buf;
  this->capacity_ = capacity;
}

void BinaryBuffer::clear() {
  for (uint32_t i = 0; i < capacity_; i++) {
    buf_[i] = static_cast<uint8_t>(0);
  }
  position_ = 0;
}

uint32_t WriteBuffer::write(const void *data, uint32_t size) {
  if (size == 0) {
    return 0;
  }

  if (this->remainSize() < size) {
    return 0;
  }

  for (uint32_t i = 0; i < size; i++) {
    buf_[position_] = static_cast<const uint8_t *>(data)[i];
    position_++; 
  }

  return this->remainSize();
}

uint32_t ReadBuffer::read(void *data, uint32_t size) {
  if (size == 0) {
    return 0;
  }

  if (this->remainSize() < size) {
    return 0;
  }

  for (uint32_t i = 0; i < size; i++) {
    static_cast<uint8_t *>(data)[i] = buf_[position_];
    position_++;
  }

  return this->remainSize();
}

}