#mir_tag_start PREPROC
#include <stdlib.h>
#include <string.h>

#define END_NAME_BUF_LEN 64
#mir_tag_end

#mir_tag_start PREPROC_SRC
#include "base/end_name.h"
#mir_tag_end

#mir_tag_start end_com
#mir_tag_data name
{
  char name[END_NAME_BUF_LEN];
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data name
{
  end_name_set(x, "noname");
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
#mir_tag_data name
{
  const char* arr[] = {
    "{" OPEN_QUOTE "name" CLOSED_QUOTE ": " OPEN_QUOTE,
    x->name,
    CLOSED_QUOTE "}",
  };

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
#mir_tag_data name
{
  int error = 0;

  x = &(struct end_com_endian_name){};

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "name") == 0) {
      END_JSON_CHECK_STRING(iter);
      char buf[END_NAME_BUF_LEN];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      end_name_set(x, buf);
    } else {
      error++;
      log_error("endian_name: Unknown object %s", iter.key);
    }
  }

  if (x->name == NULL) {
    log_error("endian_name: name not set");
    error++;
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
#mir_tag_data name
{
}
#mir_tag_end
