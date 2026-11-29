#mir_tag_start end_com
#mir_tag_data << SET_ID>>
{
  int x;
  int y;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
#mir_tag_data << SET_ID>>
{
  x->foo = 10;
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
#mir_tag_data << SET_ID>>
{
  char buf[STRINT_32];

  const char* arr[] = {
    "{\"x\": ",
    i32_to_str(buf, x->foo),
    "}",
  };

  // or if you had anything in arr that was on the heap:
  // char* cat = str_cat_arr(arr, sizeof(arr));
  // free(thing_that_was_on_heap);
  // return cat;

  return str_cat_arr(arr, sizeof(arr));
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
#mir_tag_data << SET_ID>>
{
  int error = 0;

  x = &(struct foo){};

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "name") == 0) {
      END_JSON_CHECK_STRING(iter);
      x->name = jsmn_iterator_get_string_heap(json, iter.val);
    } else if (strcmp(iter.key, "x") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_32];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->x = str_to_i32(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("foo.x: strint error %i", this_error);
        error += this_error;
        continue;
      }
    } else if (strcmp(iter.key, "little-children") == 0) {
      END_JSON_CHECK_ARRAY(iter);
      // make new functions to parse child objects/arrays to keep code clean
      error += foo_little_children_from_json(&m->files, iter.val, json);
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
#mir_tag_data << SET_ID>>
{
  free(x->str);
}
#mir_tag_end
