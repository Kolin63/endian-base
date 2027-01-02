#ifndef END_BASE_END_TILE_H_
#define END_BASE_END_TILE_H_

#include <stdint.h>

#include "end_tags.h"
#include "end_coms.h"

struct end_tile_type {
  struct end_tag_group_endian_tile_type tags;
};

// static const struct end_tile_type end_tile_types[];

// END_TILE_UNKNOWN_
// END_TILE_%N_%D
enum end_tile_type_id : uint8_t;

int end_tilemap_fix_pos(struct end_com_endian_pos* pos);
enum end_tile_type_id end_tilemap_get_tile_from_pos(const struct end_com_endian_pos* pos);
enum end_tile_type_id end_tilemap_get_tile_from_rel_pos(const struct end_com_endian_pos* pos, int offlat, int offlon);

const char* end_tile_type_to_str(enum end_tile_type_id type);
enum end_tile_type_id end_tile_type_from_str(const char* str);

#include "ref/end_tile_types.ref.h"

#endif
