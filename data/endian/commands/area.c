#mir_data area

// https://docs.discord.com/developers/interactions/application-commands

#mir_tag_start command
{
  .type = DISCORD_APPLICATION_CHAT_INPUT,
  .name = "area",
  .description = "Get information about your current area",

  .options = {
    .len = 1,
    .arr = (struct command_option[]){
      {
        .type = DISCORD_APPLICATION_OPTION_STRING,
        .name = "scale",
        .description = "The scale of the area",
        .required = false,
        .optionally_required = true,
        .choices = {
          .size = 3,
          .array = (struct discord_application_command_option_choice[]){
            {
              .name = "tile",
              .value = "tile",
            },
            {
              .name = "planet",
              .value = "planet",
            },
            {
              .name = "system",
              .value = "system",
            },
          },
        },
      },
    },
  },
}
#mir_tag_end

#mir_tag_start PREPROC_SRC
#include "base/end_assets.h"
#include "base/end_body.h"
#include "base/end_tile.h"
#include "base/end_tilemaps.h"

enum end_area_scale {
  END_AREA_UNKNOWN_,
  END_AREA_TILE,
  END_AREA_PLANET,
  END_AREA_SYSTEM,
};

static enum end_area_scale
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

static void
end_area_get_tile_info(struct discord* client,
                       const struct command_event* event,
                       const struct end_com_endian_pos* pos) {
  const char* title = "Tile";
  char* thumbnail = NULL;

  enum end_tile_type_id tile = end_tilemap_get_tile_from_pos(pos);
  if (tile == END_TILE_UNKNOWN_) {
    unsigned long uuid = command_event_get_uuid(event);
    command_basic_response(client, event, true, "Invalid position on body's tilemap");
    log_error("Player %zu has invalid position [%i, %i] on body %s",
              uuid, pos->lat, pos->lon, end_body_id_to_str(pos->body));
    return;
  }

  struct end_poi* poi = end_poi_get(pos);
  if (poi != NULL) {
    end_com_endian_name* name = end_poi_get_com(poi, END_COM_ENDIAN_NAME);
    if (name != NULL) {
      title = *name;
    }
    thumbnail = end_asset(end_poi_type_to_str(poi->type));
  }

  if (thumbnail == NULL) thumbnail = end_asset(end_tile_type_id_to_str(tile));

  char* lists = end_area_listers_gen(pos);

  struct command_response params = {
    .embeds = {
      .size = 1,
      .array = (struct discord_embed[]){
        {
          .title = (char*)title,
          .description = lists,
          .color = 0xcddf6c,
          .thumbnail =
            (thumbnail == NULL)
              ? NULL
              : &(struct discord_embed_thumbnail){.url = (char*)thumbnail},
        },
      },
    },
  };

  log_debug("%s", thumbnail);

  command_response(client, event, &params);

  if (thumbnail != NULL) free(thumbnail);
  free(lists);
}

static void
end_area_get_planet_info(struct discord* client, const struct command_event* event) {
  struct command_response params = {
    .content = "Coming Soon:tm:",
    .flags = DISCORD_MESSAGE_EPHEMERAL,
  };
  command_response(client, event, &params);
}

static void
end_area_get_system_info(struct discord* client, const struct command_event* event) {
  struct command_response params = {
    .content = "Coming Soon:tm:",
    .flags = DISCORD_MESSAGE_EPHEMERAL,
  };
  command_response(client, event, &params);
}
#mir_tag_end

// void (struct discord* client, const struct command_event* event)
#mir_tag_start command_cb
{
  enum end_area_scale scale = END_AREA_TILE;

  unsigned long uuid = command_event_get_uuid(event);

  GET_COMMAND_OPTIONS(event) {
    GET_COMMAND_OPTION("scale") {
      scale = end_area_scale_get(value);
    }
  }

  if (scale == END_AREA_UNKNOWN_) {
    command_basic_response(client, event, true, "Unknown scale");
    return;
  }

  struct end_player* player = end_player_get(uuid);
  if (player == NULL) {
    command_basic_response(client, event, true, "Bad UUID");
    return;
  }

  const struct end_com_endian_pos* pos = end_com_group_endian_player_get_com(&player->coms, END_COM_ENDIAN_POS);
  if (pos == NULL) {
    command_basic_response(client, event, true, "Bad position");
    return;
  }

  switch (scale) {
  case END_AREA_TILE:   end_area_get_tile_info(client, event, pos); return;
  case END_AREA_PLANET: end_area_get_planet_info(client, event); return;
  case END_AREA_SYSTEM: end_area_get_system_info(client, event); return;
  default:              return;
  }
}
#mir_tag_end
