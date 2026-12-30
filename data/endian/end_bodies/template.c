#mir_data << SET_ID>>

#mir_tag_start end_body
(end_body_def){
  .endian_body_info = (struct end_tag_endian_body_info){
    .type = END_BODY_TYPE_TERRESTRIAL,

    .primary = END_BODY_ENDIAN_THE_SUN,
    // .system = ...,

    .mass = 0,    // one mass = earth_mass/65536
    .radius = 0,  // km

    .semi_major_axis = 0,             // km
    .orbital_period = 0,              // seconds (sidereal)
    .orbital_dir = END_BODY_DIR_CCW,  // dir
    .epoch = 0,                       // time_t
    .epoch_angle = 0,                 // angle (see below)

    .rotation_period = 0,              // seconds (sidereal)
    .rotation_dir = END_BODY_DIR_CCW,  // dir

    .width = 0,   // tiles
    .height = 0,  // tiles

    // epoch angle: unit circle style. 2pi=65536. the positive y axis is a ray
    // cast from the center of the body's primary to the center of that primary's
    // primary. for example, positive y for the moon means a ray cast from the
    // earth to the sun.
  },

  .tilemap = (end_tile_type[END_TILEMAP_LENGTH(0, 0)]){

  },
}
#mir_tag_end
