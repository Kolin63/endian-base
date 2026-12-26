#mir_tag_start PREPROC
enum end_terrain_type {
  END_TERRAIN_WATER,
  END_TERRAIN_FLAT,
  END_TERRAIN_MOUNTAINS,
};
#mir_tag_end

#mir_tag_start end_com
#mir_tag_data terrain_type
{
  enum end_terrain_type terrain;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data terrain_type
{
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
#mir_tag_data terrain_type
{
  const char* str = "water";

  switch (x->terrain) {
  case END_TERRAIN_WATER:
    str = "water";
    break;
  case END_TERRAIN_FLAT:
    str = "flat";
    break;
  case END_TERRAIN_MOUNTAINS:
    str = "mountains";
    break;
  }

  const char* arr[] = {
    "{" OPEN_QUOTE "terrain" CLOSED_QUOTE ": ",
    str,
    "}",
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
#mir_tag_data terrain_type
{
  int error = 0;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "terrain") == 0) {
      END_JSON_CHECK_STRING(iter);
      char* str = jsmn_iterator_get_string_heap(json, iter.val);

      if (strcmp(str, "water") == 0) x->terrain = END_TERRAIN_WATER;
      else if (strcmp(str, "flat") == 0) x->terrain = END_TERRAIN_FLAT;
      else if (strcmp(str, "mountains") == 0) x->terrain = END_TERRAIN_MOUNTAINS;
      else {
        log_error("Unknown terrain type %s. JSON: %s", str, json);
        x->terrain = END_TERRAIN_WATER;
      }

      free(str);
    } else {
      error++;
      log_error("foo: Unknown object %s", iter.key);
    }
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
#mir_tag_data terrain_type
{
}
#mir_tag_end
