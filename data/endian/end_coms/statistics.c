#mir_tag_start PREPROC
#include <time.h>
#mir_tag_end

#mir_tag_start end_com
#mir_tag_data statistics
{
  time_t creation_date;
  time_t time_travelled;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data statistics
{
  x->creation_date = time(NULL);
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
#mir_tag_data statistics
{
  char creation_date[STRINT_64];
  char time_travelled[STRINT_64];

  const char* arr[] = {
    "{" OPEN_QUOTE "creation_date" CLOSED_QUOTE ": ",
    u64_to_str(creation_date, x->creation_date),
    ", " OPEN_QUOTE "time_travelled" CLOSED_QUOTE ": ",
    u64_to_str(time_travelled, x->time_travelled),
    "}",
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
#mir_tag_data statistics
{
  int error = 0;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "creation_date") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_64];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->creation_date = str_to_u64(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("statistics.creation_date: strint error %i", this_error);
        error += this_error;
        continue;
      }
    } else if (strcmp(iter.key, "time_travelled") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_32];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->time_travelled = str_to_u64(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("statistics.time_travelled: strint error %i", this_error);
        error += this_error;
        continue;
      }
    } else {
      error++;
      log_error("statistics: Unknown object %s", iter.key);
    }
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
#mir_tag_data statistics
{
}
#mir_tag_end
