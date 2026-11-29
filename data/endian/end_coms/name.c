#mir_tag_start PREPROC
#include <stdlib.h>
#include <string.h>

#define END_NAME_BUF_LEN 64
#mir_tag_end

#mir_tag_start end_com
#mir_tag_data name
{
  char name[END_NAME_BUF_LEN];
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data name
{
#include "base/end_name.h"
  end_name_set(x, "noname");
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
#mir_tag_data name
{
}
#mir_tag_end
