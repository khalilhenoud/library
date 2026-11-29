/**
 * @file generator.c
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2026-11-29
 *
 * @copyright Copyright (c) 2026
 *
 */
#include <assert.h>
#include <string.h>
#include <library/objectid/generator.h>
#include <library/os/os.h>
#include <library/type_registry/type_registry.h>

#define MAX_ALLOWED_SEQUENCE_VALUE      ((1 << 12) - 1)
#define MAX_SHIFTED_KEY                 ((1 << 10) - 1)


object_id_t
generate_unique_object_id(type_id_t type)
{
  static uint64_t last_epoch;
  static uint32_t sequences[1024];

  uint64_t relative = get_relative_epoch_ms();
  if (last_epoch != relative)
    memset(sequences, 0, sizeof(sequences));

  last_epoch = relative;
  uint64_t shifted_key = (uint64_t)get_unique_shifted_key(type);
  assert(shifted_key <= MAX_SHIFTED_KEY);
  if (sequences[shifted_key] == MAX_ALLOWED_SEQUENCE_VALUE)
    return OBJECT_ID_INVALID;
  else {
    uint64_t sequence = (uint64_t)++sequences[shifted_key];
    return
      ((relative & ((1ull << 41) - 1)) << 22) |
      ((shifted_key & ((1ull << 10) - 1)) << 12) |
      (sequence & ((1ull << 12) - 1));
  }
}