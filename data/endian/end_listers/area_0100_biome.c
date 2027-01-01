#mir_data biome

#mir_tag_start PREPROC_SRC
#include <string.h>

#include "base/end_tile.h"
#include "base/str_cat_arr.h"
#mir_tag_end

// char* end_area_lister_%n_%d_gen(const struct end_com_endian_pos* pos);
#mir_tag_start end_area_lister
{
  enum end_tile_type_id tile_id = end_tilemap_get_tile_from_pos(pos);
  if (tile_id == END_TILE_UNKNOWN_) return NULL;
  const struct end_tile_type* tile = end_tile_types + tile_id;

  const char* arr[] = {
    tile->tags.endian_name,
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end
