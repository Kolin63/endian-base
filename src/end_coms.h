#ifndef ENDIAN_BASE_COMS_H_
#define ENDIAN_BASE_COMS_H_

#define JSMN_HEADER
#include <concord/jsmn.h>

// enum value defined for each com:
// END_COM_%N_%D
enum end_com_id;

// structs defined for each com:
//   struct end_com_%n_%d %t;
// functions for each com:
// void end_com_%n_%d_new(struct end_com_%n_%d* x)
// char* end_com_%n_%d_to_json(const struct end_com_%n_%d* x)
// int end_com_%n_%d_from_json(struct end_com_%n_%d* x, const jsmntok_t* jsmn, const char* json)
// void end_com_%n_%d_cleanup(struct end_com_%n_%d* x)
enum end_com_id end_com_get_id(const char* str);

// structs defined for each com group:
//   struct end_com_group_%n_%d %n_%d {%t};
// struct has members:
//   struct end_com_%n_%d %n_%d;
// functions for each com group:
// void end_com_group_%n_%d_new(struct end_com_group_%n_%d* coms)
// char* end_com_group_%n_%d_to_json(const struct end_com_group_%n_%d* coms)
// int end_com_group_%n_%d_from_json(struct end_com_group_%n_%d* coms, const jsmntok_t* jsmn, const char* json)
// void end_com_group_%n_%d_cleanup(struct end_com_group_%n_%d* coms)
// end_com* end_com_group_%n_%d_get_com(struct end_com_group_%n_%d* coms, enum end_com_id com_id);

typedef void end_com_generic;
typedef void end_com_group_generic;

#include "ref/end_coms.ref.h"
#include "ref/end_com_groups.ref.h"

#endif
