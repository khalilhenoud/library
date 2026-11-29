/**
 * @file generator.h
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2026-11-29
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef LIBRARY_OBJECT_ID_GENERATOR_H
#define LIBRARY_OBJECT_ID_GENERATOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <library/objectid/objectid.h>


typedef uint32_t type_id_t;

/*
snowflake derived id generator:
[ 1 bit (reserved) | 41 bits (epoch delta ms) | 10 bits (type) | 12 bits (seq) ]
1 bit:      1 for invalid values, 0 otherwise
41 bits:    delta in ms from epoch jan 1 2020 (69 years capacity)
10 bits:    unique type id (1024)
12 bits:    sequence id, supports 4096 ids per ms

NOTE: will return an invalid id if the cap is cross per ms (4096), shouldn't
happen as this is used in the editor context, but sleeping for a ms would solve
that.
*/
object_id_t
generate_unique_object_id(type_id_t type);

#ifdef __cplusplus
}
#endif

#endif