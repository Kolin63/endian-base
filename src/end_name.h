#ifndef ENDIAN_BASE_END_NAME_H_
#define ENDIAN_BASE_END_NAME_H_

#include <string.h>

#include "end_coms.h"

static inline void
end_name_set(struct end_com_endian_name* name, const char* val) {
  strlcpy(name->name, val, END_NAME_BUF_LEN);
}

#endif
