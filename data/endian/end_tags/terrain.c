#mir_data terrain

#mir_tag_start PREPROC
#include <stdint.h>

enum end_terrain_type : uint8_t {
  END_TERRAIN_WATER,
  END_TERRAIN_MOUNTAINS,
  END_TERRAIN_MASSIVE_MOUNTAINS,
  END_TERRAIN_FOREST,
  END_TERRAIN_MOUNTAINS_FOREST,
  END_TERRAIN_SWAMP,
  END_TERRAIN_SWAMP_FOREST,
  END_TERRAIN_FLAT,
};
#mir_tag_end

#mir_tag_start end_rich_tag_type
enum end_terrain_type
#mir_tag_end
