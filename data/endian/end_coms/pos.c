#mir_tag_start end_com
#mir_tag_data pos
{
  int lat;
  int lon;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data pos
{
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
#mir_tag_data pos
{
  char lat[STRINT_32];
  char lon[STRINT_32];

  const char* arr[] = {
    "{" OPEN_QUOTE "lat" CLOSED_QUOTE ": ",
    i32_to_str(lat, x->lat),
    ", " OPEN_QUOTE "lon" CLOSED_QUOTE ": ",
    i32_to_str(lon, x->lon),
    "}",
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
#mir_tag_data pos
{
  int error = 0;

  bool lat_set = false;
  bool lon_set = false;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "lat") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_32];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->lat = str_to_i32(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("endian_pos.lat: strint error %i", this_error);
        error += this_error;
        continue;
      }
      lat_set = true;
    } else if (strcmp(iter.key, "lon") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_32];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->lon = str_to_i32(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("endian_pos.lon: strint error %i", this_error);
        error += this_error;
        continue;
      }
      lon_set = true;
    } else {
      error++;
      log_error("endian_pos: Unknown object %s", iter.key);
    }
  }

  if (!lat_set) {
    log_error("endian_pos: lat not set");
    error++;
  }
  if (!lon_set) {
    log_error("endian_pos: lon not set");
    error++;
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
#mir_tag_data pos
{
}
#mir_tag_end
