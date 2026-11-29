/**
 * @file type_registry.c
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2024-12-31
 *
 * @copyright Copyright (c) 2024
 *
 */
#include <assert.h>
#include <stdio.h>
#include <library/type_registry/type_registry.h>

#define REGISTRY_TABLE_SIZE 2048
#define REGISTRY_MAX_SIZE 1024
#define ALIASES_LIMIT 256
#define INVALID 0


// we allocate twice the size to minimize collisions (same logic as hashmaps).
static
uint32_t key_to_type[REGISTRY_TABLE_SIZE];
static
uint32_t key_to_index[REGISTRY_TABLE_SIZE];
static
type_id_t type_ids[REGISTRY_TABLE_SIZE];

static
uint8_t vtables[REGISTRY_MAX_SIZE * sizeof(vtable_t)];

static
uint32_t total_registered;

static
uint32_t total_aliases;

inline
uint32_t
get_shifted_key(const type_id_t type)
{
  return type & ((1 << 11) - 1);
}

inline
uint32_t
increment(const uint32_t key)
{
  return (key + 1) % REGISTRY_TABLE_SIZE;
}

// returns the position of the type or a potential insertion point.
inline
uint32_t
get_key(const type_id_t type)
{
  uint32_t key = get_shifted_key(type);
  while (key_to_type[key] != type) {
    if (key_to_type[key] == INVALID)
      break;

    key = increment(key);
  }

  return key;
}

uint32_t
is_type_registered(const type_id_t type)
{
  return (key_to_type[get_key(type)] == type) ? 1 : 0;
}

void
register_type(const type_id_t type, const vtable_t *src)
{
  assert(total_registered < REGISTRY_MAX_SIZE && "no more space to register!");
  assert(!is_type_registered(type) && "type is already registered!");

  {
    vtable_t *dst = NULL;
    uint32_t key = get_key(type);
    key_to_type[key] = type;
    key_to_index[key] = total_registered;
    type_ids[total_registered++] = type;
    dst = (vtable_t*)vtables + key_to_index[key];
    *dst = *src;
  }
}

void
associate_alias(const type_id_t type, const type_id_t alias)
{
  assert(total_aliases < ALIASES_LIMIT && "exceeded aliases limit!");
  assert(is_type_registered(type) && "original type must be registered!");
  assert(!is_type_registered(type) && "alias cannot be registered!");

  ++total_aliases;

  {
    uint32_t key_type = get_key(type);
    uint32_t key_alias = get_key(alias);
    key_to_type[key_alias] = alias;
    key_to_index[key_alias] = key_to_index[key_type];
  }
}

vtable_t *
get_vtable(const type_id_t type)
{
  assert(is_type_registered(type) && "type has to be registered!");

  {
    uint32_t key = get_key(type);
    uint32_t index = key_to_index[key];
    return (vtable_t *)vtables + index;
  }
}

uint32_t
get_unique_shifted_key(const type_id_t type)
{
  // avoid dependency on cvector_t (circular dependency in this case)
  static type_id_t sorted_type_ids[REGISTRY_MAX_SIZE] = { 0 };
  static uint32_t used = 0;
  static uint32_t sorted = 0;
  if (!sorted) {
    sorted = 1;
    used = total_registered;
    memcpy(sorted_type_ids, type_ids, sizeof(type_id_t) * REGISTRY_MAX_SIZE);

    // sort the types, this is simple unoptimized sort that happens once
    for (uint32_t i = 0; i < used; ++i) {
      type_id_t tmp = sorted_type_ids[i];
      for (uint32_t j = i + 1; j < used; ++j) {
        if (sorted_type_ids[j] < sorted_type_ids[i]) {
          uint32_t tmp = sorted_type_ids[i];
          sorted_type_ids[i] = sorted_type_ids[j];
          sorted_type_ids[j] = tmp;
        }
      }
    }
  }

  assert(used == total_registered && "no more registrations are allowed!");
  assert(total_registered);

  {
    // a simple binary search
    uint32_t start = 0;
    uint32_t end = used - 1;
    uint32_t mid = start + (end - start) / 2;
    while (end != start) {
      if (sorted_type_ids[mid] < type) {
        start = mid + 1;
      } else {
        end = mid;
      }
      mid = start + (end - start) / 2;
    }

    return start;
  }
}