#mir_data earth

#mir_tag_start end_body
(end_body_def){
  .endian_body_info = (struct end_tag_endian_body_info){
    .type = END_BODY_TYPE_TERRESTRIAL,

    .primary = END_BODY_ENDIAN_THE_SUN,
    // .system = ...,

    .mass = 65536,   // one mass = earth_mass/65536
    .radius = 6371,  // km

    .semi_major_axis = 149598023,     // km
    .orbital_period = 31558150,       // seconds (sidereal)
    .orbital_dir = END_BODY_DIR_CCW,  // dir
    .epoch = 1797886200,              // 2026 winter solstice = north
    .epoch_angle = 16384,             // 90 deg.

    .rotation_period = 24 * 60 * 60,   // seconds (sidereal)
    .rotation_dir = END_BODY_DIR_CCW,  // dir

    .width = 0,   // tiles
    .height = 0,  // tiles
  },


}
#mir_tag_end
