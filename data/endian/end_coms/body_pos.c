#mir_data body_pos

#mir_tag_start PREPROC
#include "ref/end_body_ids.ref.h"
#mir_tag_end

#mir_tag_start end_com
{
  enum end_body_id body;
  enum end_body_id primary;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
{
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
{
  return "{}";
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
{
  int error = 0;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
{
}
#mir_tag_end
