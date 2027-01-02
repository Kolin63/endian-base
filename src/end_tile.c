#include "end_tile.h"

#include <stddef.h>
#include <assert.h>

#include <log.h>

#include "end_body.h"

int
end_tilemap_fix_pos(struct end_com_endian_pos* pos) {
  const enum end_body_id body_id = pos->body;
  if (body_id == END_BODY_UNKNOWN_) return 1;

  const end_body_def* body = end_body_defs + body_id;
  const struct end_tag_endian_body_info* body_info = &body->endian_body_info;

  const int half_height = body_info->half_height;
  const int half_width = half_height * 2;
  const int height = half_height * 2;
  const int width = half_width * 2;

  // -181 -> 179 ; 180 - 181 + 180 ; 360 - 181
  if (pos->lon < -1 * half_width) pos->lon = width + pos->lon;

  // 180 -> -180, 181 -> -179
  else if (pos->lon >= half_width) pos->lon = pos->lon - width;

  // 90 -> 88, 91 -> 87
  if (pos->lat >= half_height) pos->lat = height - pos->lat - 2;

  // -91 -> -89, -92 -> -88
  else if (pos->lat < -1 * half_height) pos->lat = -1 * (height + pos->lat);

  return 0;
}

enum end_tile_type_id
end_tilemap_get_tile_from_pos(const struct end_com_endian_pos* pos) {
  const enum end_body_id body_id = pos->body;
  if (body_id == END_BODY_UNKNOWN_) return END_TILE_UNKNOWN_;

  const end_body_def* body = end_body_defs + body_id;
  const struct end_tag_endian_body_info* body_info = &body->endian_body_info;

  const int half_height = body_info->half_height;
  const int half_width = half_height * 2;
  const int height = half_height * 2;
  const int width = half_width * 2;

  const enum end_tile_type_id* tilemap = end_tilemap_earth_get();
  if (tilemap == NULL) return END_TILE_UNKNOWN_;

  // const int x = ((pos->lon < 0) * half_width + pos->lon) +
  //               ((pos->lon >= 0) * pos->lon + half_width);
  // const int y = ((pos->lat >= 0) * half_height - pos->lat - 1) +
  //               ((pos->lat < 0) * half_height - pos->lat - 1);
  const int x = pos->lon + half_width;
  const int y = half_height - 1 - pos->lat;

  const int tile_index = y * width + x;

  if (tile_index >= width * height) return END_TILE_UNKNOWN_;

  return tilemap[tile_index];
}

enum end_tile_type_id
end_tilemap_get_tile_from_rel_pos(const struct end_com_endian_pos* pos, int offlat, int offlon) {
  struct end_com_endian_pos new_pos = {
    .lat = pos->lat + offlat,
    .lon = pos->lon + offlon,
    .body = pos->body,
  };

  if (end_tilemap_fix_pos(&new_pos) != 0) return END_TILE_UNKNOWN_;

  return end_tilemap_get_tile_from_pos(&new_pos);
}
