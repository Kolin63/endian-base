#include "end_move_queue.h"

#define JSMN_HEADER
#include <jsmn.h>

#include <strint.h>
#include <jsmn_iterator.h>

#include "end_tile.h"
#include "end_coms.h"
#include "str_cat_arr.h"
#include "engine/json_macros.h"

char*
end_move_queue_item_to_json(const struct end_move_queue_item* x) {
  char dir[STRINT_32];
  char time[STRINT_64];

  const char* arr[] = {
    "{" OPEN_QUOTE "dir" CLOSED_QUOTE ": ",
    i32_to_str(dir, x->dir),
    "," OPEN_QUOTE "time" CLOSED_QUOTE ": ",
    u64_to_str(time, x->time),
    "}",
  };

  return str_cat_arr(arr, sizeof(arr));
}

char*
end_move_queue_to_json(const struct end_move_queue* x) {
  size_t cap = x->len * 128;
  size_t len = 1;
  char* buf = malloc(cap);
  strcpy(buf, "");

  for (size_t i = 0; i < x->len; i++) {
    char* line = end_move_queue_item_to_json(x->arr + i);
    len += strlen(line);
    if (len > cap) {
      cap *= 2;
      buf = realloc(buf, cap);
    }
    strcat(buf, line);
    strcat(buf, ",");
    free(line);
  }

  const char* arr[] = {
    "[",
    buf,
    "]",
  };

  char* cat = str_cat_arr(arr, sizeof(arr));
  free(buf);
  return cat;
}

int
end_move_queue_item_from_json(struct end_move_queue_item* x, const jsmntok_t* jsmn, const char* json) {
  int error = 0;

  bool dir_set = false;
  bool time_set = false;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "dir") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_32];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->dir = str_to_i32(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("end_move_queue_item.dir: strint error %i", this_error);
        error += this_error;
        continue;
      }
      dir_set = true;
    } else if (strcmp(iter.key, "time") == 0) {
      END_JSON_CHECK_NUMBER(iter);
      char buf[STRINT_64];
      jsmn_iterator_get_string(buf, sizeof(buf), json, iter.val);
      int this_error;
      x->time = str_to_u64(buf, &this_error);
      if (this_error != STRINT_OK) {
        log_error("end_move_queue_item.time: strint error %i", this_error);
        error += this_error;
        continue;
      }
      time_set = true;
    }
  }

  if (!dir_set) {
    log_error("end_move_queue_item: dir not set");
    error++;
  }
  if (!time_set) {
    log_error("end_move_queue_item: time not set");
    error++;
  }

  return error;
}

int
end_move_queue_from_json(struct end_move_queue* x, const jsmntok_t* jsmn, const char* json) {
  int error = 0;

  x->len = 0;
  x->arr = NULL;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_ARRAY_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    END_JSON_CHECK_OBJECT(iter);

    struct end_move_queue_item item = {};
    if (end_move_queue_item_from_json(&item, iter.val, json) != 0) {
      error++;
      continue;
    }

    x->len++;
    x->arr = realloc(x->arr, x->len * sizeof(struct end_move_queue_item));
    x->arr[x->len - 1] = item;
  }

  return error;
}

void
end_move_queue_cleanup(struct end_move_queue* x) {
  if (x == NULL) return;
  if (x->arr != NULL) free(x->arr);
}

struct end_move_queue_construct
end_move_queue_construct(const struct end_move_queue* x, int lat, int lon,
                         enum end_body_id body) {
  struct end_move_queue_construct ret = {};

  if (x == NULL || x->len == 0 || x->arr == NULL) return ret;

  ret.len = x->len;
  ret.arr = malloc(ret.len * sizeof(struct end_move_queue_construct_item));

  ret.arr[0] = (struct end_move_queue_construct_item){
    .lat = lat,
    .lon = lon,
    .body = body,
    .time = x->arr[0].time,
  };

  for (size_t i = 1; i < ret.len; i++) {
    const struct end_move_queue_construct_item* ref = ret.arr + i - 1;
    int newlat = ref->lat;
    int newlon = ref->lon;

    switch (x->arr[i - 1].dir) {
    case END_MOVE_RIGHT:
      newlon++;
      break;
    case END_MOVE_UP_RIGHT:
      newlat++;
      newlon++;
      break;
    case END_MOVE_UP:
      newlat++;
      break;
    case END_MOVE_UP_LEFT:
      newlat++;
      newlon--;
      break;
    case END_MOVE_LEFT:
      newlon--;
      break;
    case END_MOVE_DOWN_LEFT:
      newlat--;
      newlon--;
      break;
    case END_MOVE_DOWN:
      newlon--;
      break;
    case END_MOVE_DOWN_RIGHT:
      newlat--;
      newlon++;
      break;
    }

    struct end_com_endian_pos newpos = {
      .lat = newlat,
      .lon = newlon,
      .body = body,
    };

    end_tilemap_fix_pos(&newpos);

    ret.arr[i] = (struct end_move_queue_construct_item){
      .lat = newpos.lat,
      .lon = newpos.lon,
      .body = newpos.body,
      .time = x->arr[i].time,
    };
  }

  return ret;
}

const struct end_move_queue_construct_item*
end_move_queue_construct_item_get(const struct end_move_queue_construct* x,
                                  int lat, int lon, enum end_body_id body) {
  for (size_t i = 0; i < x->len; i++) {
    const struct end_move_queue_construct_item* it = x->arr + i;
    if (it->lat == lat && it->lon == lon && it->body == body) {
      return it;
    }
  }
  return NULL;
}

void
end_move_queue_construct_cleanup(struct end_move_queue_construct* x) {
  if (x == NULL) return;
  if (x->arr != NULL) free(x->arr);
}
