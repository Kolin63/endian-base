#ifndef ENDIAN_BASE_END_TAGS_H_
#define ENDIAN_BASE_END_TAGS_H_

// for each tag:
// END_TAG_%N_%D
enum end_tag;

// struct has members:
//   const end_tag_%n_%d %n_%d;
struct end_tags;

const void* end_tags_get_tag(const struct end_tags* tags, enum end_tag tag);
enum end_tag end_tag_get_id(const char* id_str);

#include "ref/end_tags.ref.h"

#endif
