#mir_data pos

#mir_tag_start PREPROC_SRC
#include "base/end_pos.h"
#mir_tag_end

// char* end_area_lister_%n_%d_gen(const struct end_com_endian_pos* pos);
#mir_tag_start end_area_lister
{
  char* buf = malloc(END_POS_HR_BUF_LEN);
  end_pos_hr(buf, pos);
  return buf;
}
#mir_tag_end
