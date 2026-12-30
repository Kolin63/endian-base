#mir_data body_id

#mir_tag_start PREPROC_SRC
#include "base/end_body.h"
#mir_tag_end

#mir_tag_start end_com_mono
enum end_body_id
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
{
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
{
  const char* arr[] = {
    OPEN_QUOTE,
    end_body_id_to_str(*x),
    CLOSED_QUOTE,
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
{
  int error = 0;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_STRING_RET(iter, error++; return error);

  char* str = jsmn_iterator_get_string_heap(json, iter.val);
  *x = end_body_id_from_str(str);
  free(str);

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
{
}
#mir_tag_end
