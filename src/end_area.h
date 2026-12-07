#ifndef ENDIAN_BASE_END_AREA_H_
#define ENDIAN_BASE_END_AREA_H_

#include <concord/discord.h>

enum end_area_scale {
  END_AREA_UNKNOWN_,
  END_AREA_TILE,
  END_AREA_PLANET,
  END_AREA_SYSTEM,
};

enum end_area_scale end_area_scale_get(const char* str);
struct discord_embed end_area_get_info(enum end_area_scale scale, unsigned long uuid);

#endif
