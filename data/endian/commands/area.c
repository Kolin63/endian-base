// https://docs.discord.com/developers/interactions/application-commands

#mir_tag_start command
#mir_tag_data area
(struct command){
  .type = DISCORD_APPLICATION_CHAT_INPUT,
  .name = "area",
  .description = "Get information about your current area",

  .options = (struct command_options){
    .len = 1,
    .arr = (struct command_option[]){
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_STRING,
        .name = "scale",
        .description = "The scale of the area",
        .required = false,
        .optionally_required = true,
        .choices = (struct discord_application_command_option_choices){
          .size = 3,
          .array = (struct discord_application_command_option_choice[]){
            (struct discord_application_command_option_choice){
              .name = "tile",
              .value = "tile",
            },
            (struct discord_application_command_option_choice){
              .name = "planet",
              .value = "planet",
            },
            (struct discord_application_command_option_choice){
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

  char* lists = end_area_listers_gen(pos);

  struct command_response params = (struct command_response){
    .embeds = (struct discord_embeds){
      .size = 1,
      .array = (struct discord_embed[]){
        (struct discord_embed){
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

  command_response(client, event, &params);

  free(lists);
}

static void
end_area_get_planet_info(struct discord* client, const struct command_event* event) {
  struct command_response params = (struct command_response){
    .content = "Coming Soon:tm:",
    .flags = DISCORD_MESSAGE_EPHEMERAL,
  };
  command_response(client, event, &params);
}

static void
end_area_get_system_info(struct discord* client, const struct command_event* event) {
  struct command_response params = (struct command_response){
    .content = "Coming Soon:tm:",
    .flags = DISCORD_MESSAGE_EPHEMERAL,
  };
  command_response(client, event, &params);
}
#mir_tag_end

// void (struct discord* client, const struct command_event* event)
#mir_tag_start command_cb
#mir_tag_data area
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
  case END_AREA_TILE:
    return end_area_get_tile_info(client, event, pos);
  case END_AREA_PLANET:
    return end_area_get_planet_info(client, event);
  case END_AREA_SYSTEM:
    return end_area_get_system_info(client, event);
  }
}
#mir_tag_end
