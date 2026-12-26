// https://docs.discord.com/developers/interactions/application-commands

#mir_tag_start PREPROC
#include <stdlib.h>

#include "base/end_player.h"
#include "base/end_listers.h"
#mir_tag_end

#mir_tag_start command
#mir_tag_data view
(struct command) {
  .type = DISCORD_APPLICATION_CHAT_INPUT,

  .name = "view",
  .description = "View information about a player",

  .options = (struct command_options) {
    .len = 1,
    .arr = (struct command_option[]) {
      (struct command_option) {
        .type = DISCORD_APPLICATION_OPTION_USER,
        .name = "player",
        .description = "The player to view",
        .required = false,
        .optionally_required = true,
      }
    }
  }
}
#mir_tag_end

// void (struct discord* client, const struct command_event* event)
#mir_tag_start command_cb
#mir_tag_data view
{
  unsigned long uuid = command_event_get_uuid(event);

  GET_COMMAND_OPTIONS(event) {
    GET_COMMAND_OPTION("player") {
      uuid = string_to_uuid(value);
    }
  }

  struct end_player* player = end_player_get(uuid);
  if (player == NULL) {
    command_basic_response(client, event, true, "Could not get provided player");
    log_error("Could not get player %zi", uuid);
    return;
  }

  char* buf = end_view_listers_gen(player);

  struct discord_embed embeds[] = {
    {
      .title = player->user->username,
      .description = buf,
      .color = 0x3498DB,
      .thumbnail = &(struct discord_embed_thumbnail){
        .url = player->user->avatar,
      },
    },
  };

  struct command_response params = {
    .embeds = (struct discord_embeds){
      .size = sizeof(embeds) / sizeof *embeds,
      .array = embeds,
    },
  };

  command_response(client, event, &params);

  free(buf);
}
#mir_tag_end
