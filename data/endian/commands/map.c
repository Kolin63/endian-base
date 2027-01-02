#mir_data map

// https://docs.discord.com/developers/interactions/application-commands

#mir_tag_start command
{
  .type = DISCORD_APPLICATION_CHAT_INPUT,

  .name = "map",

  .description = "Displays a map of the nearby area",

  .options = {
    .len = 1,
    .arr = (struct command_option[]){
      {
        .type = DISCORD_APPLICATION_OPTION_STRING,
        .name = "biome",
        .description = "Filter a specific biome",

        .required = false,
        .optionally_required = true,
      },
    },
  },
}
#mir_tag_end
;

#mir_tag_start PREPROC_SRC
#include "base/end_tile.h"
#include "base/end_pos.h"

#define END_MAP_BUF_SIZE 65536
#define END_MAP_R 7
#define END_MAP_W (2 * END_MAP_R + 1)

static int
end_map_make(char buf[END_MAP_BUF_SIZE], const struct end_player* player,
             enum end_tile_type_id tile_filter) {
  const int radius = END_MAP_R;
  const int width = END_MAP_W;
  const char char_space = ' ';
  const char char_floor = '.';
  const char char_water = ' ';
  const char char_prev = '_';
  const char char_next = '#';
  const char char_start = 'O';
  const char char_end = 'X';
  const char char_poi = '*';
  const char char_self = '@';
  const char char_filter = '\\';

  const struct end_com_endian_pos* player_pos = &player->coms.endian_pos;
  struct end_move_queue_construct q = end_move_queue_construct(
    &player_pos->queue, player_pos->lat, player_pos->lon, player_pos->body);

  bool tiles_found[END_TILE_MAX_] = {};
  enum end_tile_type_id player_tile = END_TILE_UNKNOWN_;

  char* mapbuf = malloc(END_MAP_BUF_SIZE);
  memset(mapbuf, 0, END_MAP_BUF_SIZE);
  for (int y = 0; y < width; y++) {
    for (int x = 0; x < width; x++) {
      int offlat = radius - y;
      int offlon = x - radius;

      struct end_com_endian_pos pos = {
        .lat = player_pos->lat + offlat,
        .lon = player_pos->lon + offlon,
        .body = player_pos->body,
      };
      end_tilemap_fix_pos(&pos);

      enum end_tile_type_id tile = end_tilemap_get_tile_from_pos(&pos);
      tiles_found[tile] = true;
      player_tile = player_tile +
                    (player_pos->lat == pos.lat && player_pos->lon == pos.lon) * tile;

      char c = char_floor;
      const struct end_poi* poi = NULL;
      const struct end_move_queue_construct_item* item = NULL;
      if (tile == END_TILE_UNKNOWN_) {
        c = char_space;
      } else if (tile_filter != END_TILE_UNKNOWN_) {
        if (tile == tile_filter) {
          c = char_filter;
        } else if (player_pos->lat == pos.lat && player_pos->lon == pos.lon) {
          c = char_self;
        } else if (end_tile_types[tile].tags.endian_terrain == END_TERRAIN_WATER) {
          c = char_water;
        }
      } else if (player_pos->lat == pos.lat && player_pos->lon == pos.lon) {
        c = char_self;
      } else if ((poi = end_poi_get(&pos)) != NULL) {
        c = char_poi;
      } else if ((item = end_move_queue_construct_item_get(&q, offlat, offlon, pos.body)) != NULL) {
        size_t i = item - q.arr;
        time_t now = time(NULL);
        if (i == 0) c = char_start;
        else if (i == q.len - 1) c = char_end;
        else if (item->time > now) c = char_next;
        else c = char_prev;
      } else if (end_tile_types[tile].tags.endian_terrain == END_TERRAIN_WATER) {
        c = char_water;
      }

      size_t mapbufi = y * (width * 2) + x * 2;
      mapbuf[mapbufi] = c;
      mapbuf[mapbufi + 1] = char_space;
    }
    size_t mapbufi = y * (width * 2) + width * 2 - 1;
    mapbuf[mapbufi] = '\n';
  }

  char* player_info = malloc(END_MAP_BUF_SIZE);
  char player_pos_str[END_POS_HR_BUF_LEN];
  end_pos_hr(player_pos_str, player_pos);
  strcpy(player_info, player->user->username);
  strcat(player_info, " @ ");
  strcat(player_info, player_pos_str);
  strcat(player_info, "\n");

  char* biomes_pictured = malloc(END_MAP_BUF_SIZE);
  strcpy(biomes_pictured, "");
  for (enum end_tile_type_id i = 0; i < END_TILE_MAX_; i++) {
    if (tiles_found[i] == false) continue;

    if (biomes_pictured[0] == '\0') {
      strcpy(biomes_pictured, "Biomes Pictured:\n");
    }

    char str[256];
    strcpy(str, "- ");

    if (i == tile_filter) strcat(str, "`\\`");
    if (i == player_tile) strcat(str, "`@`");

    strcat(str, end_tile_types[i].tags.endian_name);
    strcat(str, " (*");
    strcat(str, end_tile_type_to_str(i));
    strcat(str, "*)\n");

    strcat(biomes_pictured, str);
  }
  strcpy(buf, "```\n");
  strcat(buf, mapbuf);
  strcat(buf, "```\n");
  strcat(buf, player_info);
  strcat(buf, biomes_pictured);

  end_move_queue_construct_cleanup(&q);
  free(player_info);
  free(biomes_pictured);
  free(mapbuf);

  return 0;
}
#mir_tag_end

// void (struct discord* client, const struct command_event* event)
#mir_tag_start command_cb
{
  unsigned long uuid = command_event_get_uuid(event);
  const struct end_player* player = end_player_get(uuid);

  enum end_tile_type_id tile = END_TILE_UNKNOWN_;

  GET_COMMAND_OPTIONS(event) {
    GET_COMMAND_OPTION("biome") {
      tile = end_tile_type_from_str(value);
      if (tile == END_TILE_UNKNOWN_) {
        command_basic_response(client, event, true, "Unknown biome");
        return;
      }
    }
  }

  char* buf = malloc(END_MAP_BUF_SIZE);
  memset(buf, 0, END_MAP_BUF_SIZE);
  if (end_map_make(buf, player, tile) != 0) {
    command_basic_response(client, event, true, "Error");
    free(buf);
    return;
  }

  command_basic_response(client, event, false, buf);

  free(buf);
}
#mir_tag_end
