#mir_data killdante

#mir_tag_start command
{
  .type = DISCORD_APPLICATION_CHAT_INPUT,
  .name = "killdante",
  .description = "Kill Dante (only when in slime form)",

  .options = {
    .len = 7,
    .arr = (struct command_option[]){
      {
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "all",
        .description = "kill every dante",
        .aliases = {.len = 1, .arr = (const char*[]){"a"}},
      },
      {
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "adrien",
        .description = "accredit kill to adrien",
        .aliases = {.len = 1, .arr = (const char*[]){"A"}},
      },
      {
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "colin",
        .description = "accredit kill to colin",
        .aliases = {.len = 1, .arr = (const char*[]){"C"}},
      },
      {
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "elliot",
        .description = "accredit kill to elliot",
        .aliases = {.len = 1, .arr = (const char*[]){"E"}},
      },
      {
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "rio",
        .description = "accredit kill to rio",
        .aliases = {.len = 1, .arr = (const char*[]){"R"}},
      },
      {
        .type = DISCORD_APPLICATION_OPTION_BOOLEAN,
        .name = "black",
        .description = "accredit kill to the black thing",
        .aliases = {.len = 1, .arr = (const char*[]){"B"}},
      },
      {
        .type = DISCORD_APPLICATION_OPTION_STRING,
        .name = "message",
        .description = "death message",
        .aliases = {.len = 2, .arr = (const char*[]){"msg", "m"}},
      },
    }},

  .owner_only = true,
}
#mir_tag_end

// void (struct discord* client, const struct command_event* event)
#mir_tag_start command_cb
{
  command_basic_response(client, event, false, "Could not find entity");
}
#mir_tag_end
