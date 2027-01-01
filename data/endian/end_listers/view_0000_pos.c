#mir_data pos

#mir_tag_start PREPROC_SRC
#include "base/end_pos.h"
#mir_tag_end

// char* end_view_lister_%n_%d_gen(const struct end_player* player);
#mir_tag_start end_view_lister
{
  char* buf = malloc(END_POS_HR_BUF_LEN);
  end_pos_hr(buf, &player->coms.endian_pos);
  return buf;
}
#mir_tag_end
