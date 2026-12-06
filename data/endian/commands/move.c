// https://docs.discord.com/developers/interactions/application-commands

#mir_tag_start PREPROC
#include <strint.h>

#include "base/end_player.h"
#include "base/end_pos.h"
#include "endapi/get_command_options.h"
#mir_tag_end

#mir_tag_start command
#mir_tag_data move
(struct command){
  .type = DISCORD_APPLICATION_CHAT_INPUT,
  .name = "move",
  .description = "Move somewhere (see /lspois)",
  .options = (struct command_options){
    .len = 2,
    .arr = (struct command_option[]){
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_INTEGER,
        .name = "lat",
        .description = "Latitude",
        .required = true,
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_INTEGER,
        .name = "lon",
        .description = "Longitude",
        .required = true,
      },
    },
  },
}
#mir_tag_end

// void (struct discord* client, const struct discord_interaction* event)
#mir_tag_start command_cb
#mir_tag_data move
{
  int lat;
  int lon;
  bool lat_set = false;
  bool lon_set = false;

  unsigned long uuid = command_event_get_uuid(event);

  GET_COMMAND_OPTIONS(event) {
    GET_COMMAND_OPTION("lat") {
      int err;
      lat = str_to_i32(value, &err);
      if (err != STRINT_OK) {
        command_basic_response(client, event, true, "Invalid latitude");
        return;
      }
      lat_set = true;
    }
    else GET_COMMAND_OPTION("lon") {
      int err;
      lon = str_to_i32(value, &err);
      if (err != STRINT_OK) {
        command_basic_response(client, event, true, "Invalid longitude");
        return;
      }
      lon_set = true;
    }
  }

  if (lat_set == false || lon_set == false) {
    command_basic_response(client, event, true, "Invalid coordinates");
    return;
  }

  struct end_player* player = end_player_get(uuid);
  struct end_com_endian_pos pos = player->coms.endian_pos;
  pos.lat = lat;
  pos.lon = lon;

  char pos_buf[END_POS_HR_BUF_LEN];
  end_pos_hr(pos_buf, &pos);

  char buf[16 + sizeof(pos_buf)];
  strcpy(buf, "Moved to ");
  strcat(buf, pos_buf);

  struct discord_interaction_response params = {
    .type = DISCORD_INTERACTION_CHANNEL_MESSAGE_WITH_SOURCE,
    .data = &(struct discord_interaction_callback_data){
      .content = buf,
    },
  };

  discord_create_interaction_response(client, event->id, event->token, &params, NULL);
}
#mir_tag_end
