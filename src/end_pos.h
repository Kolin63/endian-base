#ifndef ENDIAN_BASE_POS_H_
#define ENDIAN_BASE_POS_H_

#include "base/end_coms.h"

struct end_com_endian_pos;

#define END_POS_HR_BUF_LEN 48

// formats pos into string of (x, y). buf must be length END_POS_HR_BUF_LEN.
char* end_pos_hr(char buf[END_POS_HR_BUF_LEN], const struct end_com_endian_pos* pos);

// formats pos into string of x_y. buf must be length END_POS_HR_BUF_LEN.
char* end_pos_hr_with_underscores(char buf[END_POS_HR_BUF_LEN], const struct end_com_endian_pos* pos);

int end_pos_set_to_tile(struct end_com_endian_pos* pos, int lat, int lon);

#endif
