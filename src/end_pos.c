#include "end_pos.h"

#include <strint.h>

#include <string.h>

char*
end_pos_hr(char buf[END_POS_HR_BUF_LEN], const struct end_com_endian_pos* pos) {
  char numbuf[STRINT_32];

  strcpy(buf, "(");
  strcat(buf, i32_to_str(numbuf, pos->x));
  strcat(buf, ", ");
  strcat(buf, i32_to_str(numbuf, pos->y));
  strcat(buf, ")");

  return buf;
}

char*
end_pos_hr_with_underscores(char buf[END_POS_HR_BUF_LEN], const struct end_com_endian_pos* pos) {
  char numbuf[STRINT_32];

  strcpy(buf, i32_to_str(numbuf, pos->x));
  strcat(buf, "_");
  strcat(buf, i32_to_str(numbuf, pos->y));

  return buf;
}
