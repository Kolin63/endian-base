#ifndef ENDIAN_BASE_END_LISTERS_H_
#define ENDIAN_BASE_END_LISTERS_H_

#include "end_player.h"

// caller is responsible for freeing returned buf

char* end_view_listers_gen(const struct end_player* player);
char* end_area_listers_gen(const struct end_com_endian_pos* pos);

#endif
