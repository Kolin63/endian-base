#mir_data << SET_ID>>

#mir_tag_start PREPROC_SRC
#include <string.h>
#mir_tag_end

// char* end_area_lister_%n_%d_gen(const struct end_com_endian_pos* pos);
#mir_tag_start end_area_lister
{
  char* buf = strdup("hello, world!");
  return buf;
}
#mir_tag_end

// char* end_view_lister_%n_%d_gen(const struct end_player* player);
#mir_tag_start end_view_lister
{
  char* buf = strdup("hello, world!");
  return buf;
}
#mir_tag_end
