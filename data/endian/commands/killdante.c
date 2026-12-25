#mir_tag_start command
#mir_tag_data killdante
(struct command){
  .type = DISCORD_APPLICATION_CHAT_INPUT,
  .name = "killdante",
  .description = "Kill Dante (only when in slime form)",

  .options = (struct command_options){
    .len = 7,
    .arr = (struct command_option[]){
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "all",
        .description = "kill every dante",
        .aliases = (struct command_aliases){.len = 1, .arr = (const char*[]){"a"}},
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "adrien",
        .description = "accredit kill to adrien",
        .aliases = (struct command_aliases){.len = 1, .arr = (const char*[]){"A"}},
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "colin",
        .description = "accredit kill to colin",
        .aliases = (struct command_aliases){.len = 1, .arr = (const char*[]){"C"}},
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "elliot",
        .description = "accredit kill to elliot",
        .aliases = (struct command_aliases){.len = 1, .arr = (const char*[]){"E"}},
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "rio",
        .description = "accredit kill to rio",
        .aliases = (struct command_aliases){.len = 1, .arr = (const char*[]){"R"}},
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "black",
        .description = "accredit kill to the black thing",
        .aliases = (struct command_aliases){.len = 1, .arr = (const char*[]){"B"}},
      },
      (struct command_option){
        .type = DISCORD_APPLICATION_OPTION_STRING,
        .name = "message",
        .description = "death message",
        .aliases = (struct command_aliases){.len = 2, .arr = (const char*[]){"msg", "m"}},
      },
    }},

  .owner_only = true,
}
#mir_tag_end

// void (struct discord* client, const struct command_event* event)
#mir_tag_start command_cb
#mir_tag_data killdante
{
  command_basic_response(client, event, false, "Could not find entity");
}
#mir_tag_end
