#include "end_pos.h"

#include <strint.h>

#include <string.h>

char*
end_pos_hr(char buf[END_POS_HR_BUF_LEN], const struct end_com_endian_pos* pos) {
  char numbuf[STRINT_32];

  const char* latpost = "\u00B0N, ";
  const char* lonpost = "\u00B0E]";

  if (pos->lat < 0) latpost = "\u00B0S, ";
  if (pos->lon < 0) lonpost = "\u00B0W]";

  strcpy(buf, "[");
  strcat(buf, i32_to_str(numbuf, pos->lat));
  strcat(buf, latpost);
  strcat(buf, i32_to_str(numbuf, pos->lon));
  strcat(buf, lonpost);

  return buf;
}

char*
end_pos_hr_with_underscores(char buf[END_POS_HR_BUF_LEN], const struct end_com_endian_pos* pos) {
  char numbuf[STRINT_32];

  strcpy(buf, i32_to_str(numbuf, pos->lat));
  strcat(buf, "_");
  strcat(buf, i32_to_str(numbuf, pos->lon));

  return buf;
}
