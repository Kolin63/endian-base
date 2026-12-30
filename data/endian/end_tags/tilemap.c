#mir_data tilemap

#mir_tag_start PREPROC
#include "ref/end_tile_type_ids.ref.h"

#define END_TILEMAP_LENGTH(width, height) width * height
#mir_tag_end

#mir_tag_start end_rich_tag_type
const enum end_tile_type_id*
#mir_tag_end
