#mir_data body_info

#mir_tag_start PREPROC
#include <time.h>

#include "ref/end_body_ids.ref.h"
#include "ref/end_tile_type_ids.ref.h"

enum end_body_type {
  END_BODY_TYPE_BLACK_HOLE,
  END_BODY_TYPE_STAR,
  END_BODY_TYPE_TERRESTRIAL,
  END_BODY_TYPE_GAS_GIANT,
  END_BODY_TYPE_ICE_GIANT,
  END_BODY_TYPE_MOON,
};

enum end_body_dir {
  END_BODY_DIR_NONE,
  END_BODY_DIR_CCW,
  END_BODY_DIR_CW,
};
#mir_tag_end

#mir_tag_start end_rich_tag
{
  enum end_body_type type;

  enum end_body_id primary;
  // TODO: enum end_system_id system;

  unsigned long mass;    // one mass = earth_mass/65536
  unsigned long radius;  // km

  unsigned long semi_major_axis;   // km
  time_t orbital_period;           // seconds
  enum end_body_dir orbital_dir;   // dir
  time_t epoch;                    // time_t (END_J2000)
  unsigned short int epoch_angle;  // angle (see below)

  time_t rotation_period;          // seconds (synodic)
  enum end_body_dir rotation_dir;  // dir

  unsigned short int width;   // tiles
  unsigned short int height;  // tiles
  unsigned short int scale;   // reciprocal tilemap scale; ex) 10% scale: scale=10
  const enum end_tile_type_id* (*tilemap)();

  // epoch angle: unit circle style. 2pi=65536. the positive y axis is a ray
  // cast from the center of the body's primary to the center of that primary's
  // primary. for example, positive y for the moon means a ray cast from the
  // earth to the sun.
}
#mir_tag_end
