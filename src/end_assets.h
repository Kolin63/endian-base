#ifndef ENDIAN_BASE_END_ASSETS_H_
#define ENDIAN_BASE_END_ASSETS_H_

static inline char*
end_asset(const char* name) {
  char* str = malloc(77 + strlen(name) + 4 + 1);
  strcpy(str, "https://raw.githubusercontent.com/Kolin63/endian-base/refs/heads/main/assets/");
  strcat(str, name);
  strcat(str, ".png");
  return str;
}

#endif
