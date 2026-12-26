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

  struct command_response params = (struct command_response){
    .embeds = (struct discord_embeds){
      .size = 1,
      .array = (struct discord_embed[]){
        (struct discord_embed){
          .thumbnail = &(struct discord_embed_thumbnail){},
        },
      },
    },
  };

  end_area_get_info(&params, scale, uuid);

  command_response(client, event, &params);
}
#mir_tag_end
