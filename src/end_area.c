#include "end_area.h"

#include <string.h>

#include <concord/discord.h>
#include <log.h>

#include "end_coms.h"
#include "end_poi.h"
#include "end_assets.h"
#include "end_player.h"
#include "engine/command.h"

enum end_area_scale
end_area_scale_get(const char* str) {
  if (strcmp(str, "tile") == 0) {
    return END_AREA_TILE;
  } else if (strcmp(str, "planet") == 0) {
    return END_AREA_PLANET;
  } else if (strcmp(str, "system") == 0) {
    return END_AREA_SYSTEM;
  } else {
    return END_AREA_UNKNOWN_;
  }
}

void
end_area_get_tile_info(struct command_response* params, const struct end_com_endian_pos* pos) {
  if (params->embeds.size != 1) return;
  struct discord_embed* embed = params->embeds.array + 0;

  const char* title = "Tile";
  const char* thumbnail = NULL;

  struct end_poi* poi = end_poi_get(pos);
  if (poi != NULL) {
    struct end_com_endian_name* name = end_poi_get_com(poi, END_COM_ENDIAN_NAME);
    if (name != NULL) {
      title = name->name;
    }
    if (poi->type = END_POI_ENDIAN_CITY) thumbnail = end_asset("city");
    else if (poi->type = END_POI_ENDIAN_QUARRY) thumbnail = end_asset("quarry");
  }

  if (thumbnail == NULL) thumbnail = end_asset("template-poi");

  embed->title = (char*)title;
  embed->color = 0xcddf6c;
  embed->thumbnail->url = (char*)thumbnail;

  return;
}

void
end_area_get_planet_info(struct command_response* params) {
  params->content = "Coming Soon:tm:";
  params->flags = DISCORD_MESSAGE_EPHEMERAL;
}

void
end_area_get_system_info(struct command_response* params) {
  params->content = "Coming Soon:tm:";
  params->flags = DISCORD_MESSAGE_EPHEMERAL;
}

void
end_area_get_info(struct command_response* params, enum end_area_scale scale, unsigned long uuid) {
  struct end_player* player = end_player_get(uuid);
  const struct end_com_endian_pos* pos = end_com_group_endian_player_get_com(&player->coms, END_COM_ENDIAN_POS);
  if (pos == NULL) {
    params->content = "bad position";
    params->flags = DISCORD_MESSAGE_EPHEMERAL;
    return;
  }

  switch (scale) {
  case END_AREA_TILE:
    return end_area_get_tile_info(params, pos);
  case END_AREA_PLANET:
    return end_area_get_planet_info(params);
  case END_AREA_SYSTEM:
    return end_area_get_system_info(params);
  }
}
