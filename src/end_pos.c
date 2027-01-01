#include "end_pos.h"

#include <strint.h>

#include <string.h>

#include "end_body.h"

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

int
end_pos_set_to_tile(struct end_com_endian_pos* pos, int lat, int lon) {
  const enum end_body_id body_id = pos->body;
  if (body_id == END_BODY_UNKNOWN_) return 1;

  const end_body_def* body = end_body_defs + body_id;
  const struct end_tag_endian_body_info* body_info = &body->endian_body_info;
  const int half_height = body_info->half_height;
  const int half_width = 2 * half_height;

  if (lat >= half_height || lat < (-1 * half_height) ||
      lon >= half_width || lon < (-1 * half_width)) {
    return 1;
  }

  pos->lat = lat;
  pos->lon = lon;

  return 0;
}
