#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdint.h>

typedef struct Payload {
  int8_t humidity;
  int8_t temp;
  int8_t current;
  int8_t target;
  int16_t power;
  char mode[];
} Payload;

Payload *init_payload_from_bytes(const char *bytes, int length);
#endif
