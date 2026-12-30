#mir_data desc

#mir_tag_start PREPROC
#include <stdlib.h>
#include <string.h>

#define END_DESC_BUF_LEN 256

typedef char end_com_endian_desc[END_DESC_BUF_LEN];
int end_desc_set(end_com_endian_desc* desc, const char* val);

#mir_tag_end

#mir_tag_start PREPROC_SRC
int
end_desc_set(end_com_endian_desc* desc, const char* val) {
  int err = 0;

  for (int i = 0; i < END_DESC_BUF_LEN; i++) {
    char c = val[i];
    if (c == '\0') break;
    if (c < ' ' || c > '~' || c == '"' || c == '\\') {
      c = '_';
      err++;
    } else {
      (*desc)[i] = c;
    }
  }

  return err;
}
#mir_tag_end

#mir_tag_start end_com_mono_custom_typedef
typedef char end_com_endian_desc[END_DESC_BUF_LEN];
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
{
  end_desc_set(x, "");
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
{
  const char* arr[] = {
    OPEN_QUOTE,
    *x,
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

  char buf[END_DESC_BUF_LEN];
  jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
  end_desc_set(x, buf);

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
{
}
#mir_tag_end
