#ifndef END_BASE_END_BODY_H_
#define END_BASE_END_BODY_H_

#include <time.h>

#include "end_coms.h"
#include "end_tags.h"

// enum end_body_id;
//   END_BODY_UNKNOWN_
//   END_BODY_NONE
//   END_BODY_%N_%D

const char* end_body_id_to_str(enum end_body_id id);
enum end_body_id end_body_id_from_str(const char* str);

#include "ref/end_body_ids.ref.h"

typedef struct end_tag_group_endian_body_def end_body_def;

// static const end_body_def end_body_defs[];

#include "ref/end_body_defs.ref.h"

#endif
