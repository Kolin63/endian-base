#ifndef END_BASE_END_MOVE_QUEUE_H_
#define END_BASE_END_MOVE_QUEUE_H_

#define JSMN_HEADER
#include <jsmn.h>
#include <time.h>

#include "ref/end_body_ids.ref.h"

enum end_move_dir {
  END_MOVE_RIGHT = 0,
  END_MOVE_UP_RIGHT = 1,
  END_MOVE_UP = 2,
  END_MOVE_UP_LEFT = 3,
  END_MOVE_LEFT = 4,
  END_MOVE_DOWN_LEFT = 5,
  END_MOVE_DOWN = 6,
  END_MOVE_DOWN_RIGHT = 7,
};

struct end_move_queue_item {
  enum end_move_dir dir;
  time_t time;
};

struct end_move_queue {
  size_t len;
  struct end_move_queue_item* arr;
};

char* end_move_queue_item_to_json(const struct end_move_queue_item* x);
char* end_move_queue_to_json(const struct end_move_queue* x);
int end_move_queue_item_from_json(struct end_move_queue_item* x, const jsmntok_t* jsmn, const char* json);
int end_move_queue_from_json(struct end_move_queue* x, const jsmntok_t* jsmn, const char* json);
void end_move_queue_cleanup(struct end_move_queue* x);

struct end_move_queue_construct_item {
  int lat;
  int lon;
  enum end_body_id body;
  time_t time;
};

struct end_move_queue_construct {
  size_t len;
  struct end_move_queue_construct_item* arr;
};

struct end_move_queue_construct end_move_queue_construct(const struct end_move_queue* x, int lat, int lon, enum end_body_id body);
const struct end_move_queue_construct_item* end_move_queue_construct_item_get(const struct end_move_queue_construct* x, int lat, int lon, enum end_body_id body);
void end_move_queue_construct_cleanup(struct end_move_queue_construct* x);

#endif
