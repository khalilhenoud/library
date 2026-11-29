/**
 * @file objectid.h
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2026-11-29
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef LIBRARY_OBJECT_ID_H
#define LIBRARY_OBJECT_ID_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define OBJECT_ID_INVALID 0x8000000000000000ull


typedef uint64_t object_id_t;

inline
uint32_t
is_valid_object_id(object_id_t id)
{
  return (id & (1ull << 63)) == 0;
}

#ifdef __cplusplus
}
#endif

#endif