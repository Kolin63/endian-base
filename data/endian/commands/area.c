// https://docs.discord.com/developers/interactions/application-commands

#mir_tag_start PREPROC
#mir_tag_end

#mir_tag_start PREPROC_SRC
#include "base/end_assets.h"
#include "base/end_area.h"
#mir_tag_end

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

// void (struct discord* client, const struct discord_interaction* event)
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

  struct discord_embed embeds[] = {
    end_area_get_info(scale, uuid),
  };

  struct discord_interaction_response params = {
    .type = DISCORD_INTERACTION_CHANNEL_MESSAGE_WITH_SOURCE,
    .data = &(struct discord_interaction_callback_data){
      .embeds = &(struct discord_embeds){
        .size = 1,
        .array = embeds,
      },
    },
  };

  discord_create_interaction_response(client, event->id, event->token, &params, NULL);
}
#mir_tag_end
