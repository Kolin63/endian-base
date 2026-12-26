#ifndef END_BASE_END_TILE_H_
#define END_BASE_END_TILE_H_

#include "end_com_groups.h"

struct end_tile_type {
  struct end_com_group_endian_tile_type coms;
};

static const struct end_tile_type end_tile_types[];

// END_TILE_UNKNOWN_
// END_TILE_%N_%D
enum end_tile_type_id;

const char* end_tile_type_to_str(enum end_tile_type_id type);
enum end_tile_type_id end_tile_type_get(const char* str);

#include "ref/end_tile_types.h"

#endif
