#mir_data pos

#mir_tag_start PREPROC
#include <time.h>
#include <stddef.h>

#include "ref/end_body_ids.ref.h"
#include "base/end_move_queue.h"

enum end_pos_state {
  END_POS_IDLE,
  END_POS_MOVING,
};

const char* end_pos_state_to_str(enum end_pos_state state);
enum end_pos_state end_pos_state_from_str(const char* str);
#mir_tag_end

#mir_tag_start PREPROC_SRC
const char*
end_pos_state_to_str(enum end_pos_state state) {
  switch (state) {
  case END_POS_IDLE:   return "idle";
  case END_POS_MOVING: return "moving";
  default:             return "idle";
  }
}

enum end_pos_state
end_pos_state_from_str(const char* str) {
  switch (str[0]) {
  case 'i': return END_POS_IDLE;
  case 'm': return END_POS_MOVING;
  default:  return END_POS_IDLE;
  }
}
#mir_tag_end

#mir_tag_start end_com
{
  int lat;
  int lon;
  enum end_body_id body;
  enum end_pos_state state;
  struct end_move_queue queue;
}
#mir_tag_end

// void end_com_%n_%d_new(struct end_com_%n_%d* x)
#mir_tag_start end_com_new
{
  x->lat = 40;
  x->lon = -74;
  x->body = END_BODY_ENDIAN_EARTH;
}
#mir_tag_end

// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
#mir_tag_start end_com_to_json
{
  char lat[STRINT_32];
  char lon[STRINT_32];
  const char* body = end_body_id_to_str(x->body);
  if (body == NULL) body = "";
  char* queue = end_move_queue_to_json(&x->queue);

  const char* arr[] = {
    "{" OPEN_QUOTE "lat" CLOSED_QUOTE ": ",
    i32_to_str(lat, x->lat),
    ", " OPEN_QUOTE "lon" CLOSED_QUOTE ": ",
    i32_to_str(lon, x->lon),
    ", " OPEN_QUOTE "body" CLOSED_QUOTE ": ",
    OPEN_QUOTE,
    body,
    CLOSED_QUOTE,
    ", " OPEN_QUOTE "state" CLOSED_QUOTE ": ",
    OPEN_QUOTE,
    end_pos_state_to_str(x->state),
    CLOSED_QUOTE,
    ", " OPEN_QUOTE "queue" CLOSED_QUOTE ": ",
    queue,
    "}",
  };

  char* cat = str_cat_arr(arr, sizeof(arr));

  free(queue);

  return cat;
}
#mir_tag_end

// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
#mir_tag_start end_com_from_json
{
  int error = 0;

  bool lat_set = false;
  bool lon_set = false;
  bool body_set = false;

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
    } else if (strcmp(iter.key, "body") == 0) {
      END_JSON_CHECK_STRING(iter);
      char* str = jsmn_iterator_get_string_heap(json, iter.val);
      x->body = end_body_id_from_str(str);
      if (x->body == END_BODY_UNKNOWN_) {
        log_error("endian_pos: unknown body %s", str);
        error++;
        free(str);
        continue;
      }
      body_set = true;
      free(str);
    } else if (strcmp(iter.key, "state") == 0) {
      END_JSON_CHECK_STRING(iter);
      char* str = jsmn_iterator_get_string_heap(json, iter.val);
      x->state = end_pos_state_from_str(str);
      free(str);
    } else if (strcmp(iter.key, "queue") == 0) {
      END_JSON_CHECK_ARRAY(iter);
      if (end_move_queue_from_json(&x->queue, iter.val, json) != 0) {
        log_error("endian_pos.queue: could not parse json. json: %s", json);
        error++;
        continue;
      }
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
  if (!body_set) {
    log_error("endian_pos: body not set");
    error++;
  }

  return error;
}
#mir_tag_end

// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
#mir_tag_start end_com_cleanup
{
}
#mir_tag_end
