#ifndef BUFFER_H
#define BUFFER_H

#include <cstdint>

namespace binser
{

class BinaryBuffer {
 protected:
  uint8_t *buf_ = {nullptr};
  uint32_t capacity_ = {0};
  uint32_t position_ = {0};
  
 public:
  BinaryBuffer(uint8_t *buf, uint32_t capacity);

  uint8_t* buf(){ return buf_; };
  uint32_t capacity(){ return capacity_; };
  uint32_t position(){ return position_; };
  void clear();
  void resetPosition(){ position_ = 0; };

  uint32_t remainSize(){ return (capacity_ - position_); };
};

class WriteBuffer: public BinaryBuffer {
 public:
  WriteBuffer(uint8_t *buf, uint32_t capacity): BinaryBuffer(buf, capacity){};
  uint32_t write(const void *data, uint32_t size);
};

class ReadBuffer: public BinaryBuffer {
 public:
  ReadBuffer(uint8_t *buf, uint32_t capacity): BinaryBuffer(buf, capacity){};
  uint32_t read(void *data, uint32_t size);
};

}

#endif // BUFFER_H