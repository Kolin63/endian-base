#ifndef ENDIAN_BASE_END_POI_H_
#define ENDIAN_BASE_END_POI_H_

#include <registry.h>

#include "end_coms.h"
#include "ref/end_poi_types.ref.h"

// for each type: END_POI_%N_%D
// enum end_poi_type_id;

struct end_poi {
  enum end_poi_type_id type;
  end_com_group_generic* coms;
};

void end_poi_reg_init();
void end_poi_reg_cleanup();
const struct registry* end_poi_reg_get();  // TODO: migrate poi registries into one per system

struct end_poi* end_poi_add(enum end_poi_type_id type, end_com_group_generic* coms);
void end_poi_save(const struct end_poi* poi);
void end_poi_save_all();
struct end_poi* end_poi_load(const char* file_path);
void end_poi_load_all();
struct end_poi* end_poi_get(const struct end_com_endian_pos* pos);
char* end_poi_to_json(const struct end_poi* poi);
int end_poi_from_json(struct end_poi* poi, const jsmntok_t* jsmn, const char* json);

end_com_group_generic* end_poi_coms_init(enum end_poi_type_id type);  // allocates block and calls new func, then returns block
char* end_poi_coms_to_json(enum end_poi_type_id type, const end_com_group_generic* coms);
int end_poi_coms_from_json(enum end_poi_type_id type, end_com_group_generic* coms, const jsmntok_t* jsmn, const char* json);
void end_poi_coms_cleanup(enum end_poi_type_id type, end_com_group_generic* coms);
end_com_generic* end_poi_coms_get_com(enum end_poi_type_id type, end_com_group_generic* coms, enum end_com_id com_id);
end_com_generic* end_poi_get_com(struct end_poi* poi, enum end_com_id com_id);

enum end_poi_type_id end_poi_type_id_get(const char* id_str);
bool end_poi_type_verify(enum end_poi_type_id type);
const char* end_poi_type_to_str(enum end_poi_type_id type);

#endif
