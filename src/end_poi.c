#include "end_poi.h"

#include <stdlib.h>

#define JSMN_HEADER
#include <concord/jsmn.h>
#include <jsmn_iterator.h>
#include <log.h>
#include <registry.h>
#include <strint.h>
#include <stdio.h>

#include "end_pos.h"
#include "ref/end_poi_types.ref.h"
#include "str_cat_arr.h"
#include "engine/json_macros.h"
#include "engine/save.h"
#include "engine/fileio.h"
#include "ref/instance_dir.h"

// forward decl
void end_poi_cleanup_coms(enum end_poi_type_id type, end_com_group_generic* coms);

static struct registry reg;
typedef struct end_poi* end_poi_ptr;

static int
end_poi_cmp(const end_poi_ptr* a, const end_poi_ptr* b) {
  const struct end_poi* a1 = *a;
  const struct end_poi* b1 = *b;

  const struct end_com_endian_pos* a_pos = end_poi_get_com((void*)a1, END_COM_ENDIAN_POS);
  const struct end_com_endian_pos* b_pos = end_poi_get_com((void*)b1, END_COM_ENDIAN_POS);

  if (a_pos == NULL && b_pos == NULL) return 0;
  if (a_pos == NULL) return -1;
  if (b_pos == NULL) return 1;

  const int alat = a_pos->lat;
  const int alon = a_pos->lon;
  const int blat = b_pos->lat;
  const int blon = b_pos->lon;

  const int lat_cmp = (alat < blat) * -1 + (alat > blat) * 1;
  const int lon_cmp = (alon < blon) * -1 + (alon > blon) * 1;

  return (lat_cmp != 0) * lat_cmp + (lat_cmp == 0) * lon_cmp;
}

static void
end_poi_cleanup(end_poi_ptr* elem) {
  struct end_poi* poi = *elem;
  end_poi_coms_cleanup(poi->type, poi->coms);
  free(poi->coms);
  free(poi);
}

void
end_poi_reg_init() {
  registry_init(&reg, sizeof(struct end_poi),
                (int (*)(const void*, const void*))end_poi_cmp,
                (void (*)(void*))end_poi_cleanup);
}

void
end_poi_reg_cleanup() {
  registry_cleanup(&reg);
}

const struct registry*
end_poi_reg_get() {
  return &reg;
}

struct end_poi*
end_poi_add(enum end_poi_type_id type, end_com_group_generic* coms) {
  if (coms == NULL) {
    log_error("Could not add POI; coms are NULL. type %i", type);
    return NULL;
  }
  if (!end_poi_type_verify(type)) {
    log_error("Unknown POI type %i", type);
    return NULL;
  }
  struct end_poi poi = {
    .type = type,
    .coms = coms,
  };
  struct end_com_endian_pos* pos = end_poi_get_com(&poi, END_COM_ENDIAN_POS);
  if (pos == NULL) {
    log_error("Could not add POI; Type %i has no endian_pos", type);
    return NULL;
  }

  struct end_poi* poi_heap = malloc(sizeof(struct end_poi));
  poi_heap->type = type;
  poi_heap->coms = coms;

  // passes all checks:
  if (registry_add(&reg, &poi_heap) == NULL) {
    char posbuf[END_POS_HR_BUF_LEN];
    end_pos_hr(posbuf, pos);
    log_error("Could not register POI %s", posbuf);
    return NULL;
  }

  return poi_heap;
}

void
end_poi_save(const struct end_poi* poi) {
  const struct end_com_endian_pos* pos;
  pos = end_poi_get_com((void*)poi, END_COM_ENDIAN_POS);
  if (pos == NULL) {
    log_error("POI has no endian pos (type %i)", poi->type);
    return;
  }

  char* json = end_poi_to_json(poi);
  char* pretty = fileio_prettify_json(json);
  if (pretty == NULL) {
    log_error("Invalid JSON: %s", json);
    free(json);
    return;
  }

  free(json);

  char filename[END_POS_HR_BUF_LEN];
  end_pos_hr_with_underscores(filename, pos);
  int err = save_write("endian", "pois", filename, "json", pretty);

  if (err != 0) {
    log_error("Could not write POI. type %i. json:\n", poi->type, pretty);
  }

  free(pretty);
}

void
end_poi_save_all() {
  log_info("Saving POI's...");
  for (int i = 0; i < reg.length; i++) {
    end_poi_ptr* ptr = registry_itov(&reg, i);
    const struct end_poi* poi = *ptr;
    end_poi_save(poi);
  }
}

struct end_poi*
end_poi_load(const char* file_path) {
  FILE* file = fopen(file_path, "r");
  if (file == NULL) {
    log_error("Could not open POI save at %s", file_path);
    return NULL;
  }
  char* json = fileio_read_all(file);
  fclose(file);
  jsmntok_t* jsmn = fileio_read_json(json);

  if (jsmn == NULL) {
    log_error("Could not load POI.\nfile: %s\njson: %s", file_path, json);
    free(json);
    return NULL;
  }

  struct end_poi poi;
  int err = end_poi_from_json(&poi, jsmn, json);
  if (err != 0) {
    log_error("Could not load POI.\nfile: %s\njson: %s", file_path, json);
    free(jsmn);
    free(json);
    return NULL;
  }

  free(jsmn);
  free(json);

  return end_poi_add(poi.type, poi.coms);
}

void
end_poi_load_all() {
  log_info("Loading POI's...");
  dir_load(INSTANCE_DIR "/save/endian/pois", end_poi_load(file_path));
}

struct end_poi*
end_poi_get(const struct end_com_endian_pos* pos) {
  struct end_poi key = {
    .type = END_POI_ENDIAN_GENERIC_POI,
    .coms = &(struct end_com_group_endian_generic_poi){
      .endian_pos = *pos,
    },
  };
  end_poi_ptr ptr = &key;
  end_poi_ptr* result = registry_ktov(&reg, &ptr);
  if (result == NULL) return NULL;
  return *result;
}

char*
end_poi_to_json(const struct end_poi* poi) {
  const char* type = end_poi_type_to_str(poi->type);
  char* coms = end_poi_coms_to_json(poi->type, poi->coms);

  if (coms == NULL) {
    log_error("POI has null coms");
    coms = strdup("{" OPEN_QUOTE "error" CLOSED_QUOTE ": " OPEN_QUOTE "NULL" CLOSED_QUOTE "}");
  }
  if (type == NULL) {
    log_error("POI has null type");
    type = "NULL";
  }

  const char* arr[] = {
    "{\n"
    "  " OPEN_QUOTE "type" CLOSED_QUOTE ": ",
    OPEN_QUOTE,
    type,
    CLOSED_QUOTE ",\n",
    "  " OPEN_QUOTE "coms" CLOSED_QUOTE ": ",
    coms,
    "\n"
    "}\n",
  };

  char* cat = str_cat_arr(arr, sizeof(arr));

  free(coms);

  return cat;
}

int
end_poi_from_json(struct end_poi* poi, const jsmntok_t* jsmn, const char* json) {
  int error = 0;

  poi->type = END_POI_UNKNOWN_;

  const jsmntok_t* coms_jsmn = NULL;

  struct jsmn_iterator iter;
  jsmn_iterator_init(&iter, jsmn, json);

  END_JSON_CHECK_OBJECT_RET(iter, error++; return error);

  while (jsmn_iterator_next(&iter)) {
    if (strcmp(iter.key, "type") == 0) {
      END_JSON_CHECK_STRING(iter);
      char* str = jsmn_iterator_get_string_heap(json, iter.val);
      poi->type = end_poi_type_id_get(str);
      free(str);
    } else if (strcmp(iter.key, "coms") == 0) {
      END_JSON_CHECK_OBJECT(iter);
      coms_jsmn = iter.val;
    } else {
      error++;
      log_error("Unknown object %s", iter.key);
    }
  }

  if (!end_poi_type_verify(poi->type)) {
    log_error("Invalid POI type %i", poi->type);
    return 1;
  }

  poi->coms = end_poi_coms_init(poi->type);
  error += end_poi_coms_from_json(poi->type, poi->coms, coms_jsmn, json);

  return error;
}

end_com_generic*
end_poi_coms_get_com(enum end_poi_type_id type, end_com_group_generic* coms, enum end_com_id com_id) {
  return end_poi_get_com(&(struct end_poi){.type = type, .coms = coms}, com_id);
}

bool
end_poi_type_verify(enum end_poi_type_id type) {
  return type > END_POI_UNKNOWN_ && type < END_POI_MAX_;
}
