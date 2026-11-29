#mir_tag_start PREPROC
#include <time.h>
#mir_tag_end

#mir_tag_start end_com
#mir_tag_data stats
{
  time_t birth_date;
  int distance_travelled;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data stats
{
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
#mir_tag_data stats
{
  char buf[STRINT_64];

  const char* arr[] = {
    "{" OPEN_QUOTE "birth_date" CLOSED_QUOTE ": ",
    u64_to_str(buf, x->birth_date),
    ", " OPEN_QUOTE "distance_travelled: " CLOSED_QUOTE,
    i32_to_str(buf, x->distance_travelled),
    "}",
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
#mir_tag_data stats
{
  int error = 0;

  x = &(struct end_com_endian_stats){};

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "birth_date") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_64];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->birth_date = str_to_u64(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("stats.birth_date: strint error %i", this_error);
        error += this_error;
        continue;
      }
    } else if (strcmp(iter.key, "distance_travelled") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_32];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->distance_travelled = str_to_i32(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("stats.distance_travelled: strint error %i", this_error);
        error += this_error;
        continue;
      }
    } else {
      error++;
      log_error("stats: Unknown object %s", iter.key);
    }
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
#mir_tag_data stats
{
}
#mir_tag_end
