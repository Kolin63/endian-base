#ifndef ENDIAN_BASE_END_TAGS_H_
#define ENDIAN_BASE_END_TAGS_H_

typedef void end_tag_generic;
typedef void end_tag_group_generic;

#include "ref/end_tags.ref.h"
#include "ref/end_tag_groups.ref.h"

// for each tag:
// enum end_tag_id;
//   END_TAG_%N_%D

// structs defined for each tag group:
//   struct end_tag_group_%n_%d;
// struct has members:
//   struct end_tag_%n_%d %n_%d;
// functions for each com group:
//   end_com* end_com_group_%n_%d_get_com(struct end_com_group_%n_%d* coms, enum end_com_id com_id);

enum end_tag_id end_tag_get_id(const char* id_str);

#endif
