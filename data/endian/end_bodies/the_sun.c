#mir_data the_sun

#mir_tag_start end_body
(end_body_def){
  .endian_body_info = (struct end_tag_endian_body_info){
    .type = END_BODY_TYPE_STAR,

    .primary = END_BODY_ENDIAN_SGRAX,
    // .system = ...,

    .mass = 21820661100,  // one mass = earth_mass/65536
    .radius = 695500,     // km

    .semi_major_axis = 0,              // km
    .orbital_period = 0,               // seconds (sidereal)
    .orbital_dir = END_BODY_DIR_NONE,  // dir
    .epoch = 0,                        // time_t
    .epoch_angle = 0,                  // angle (see below)

    .rotation_period = 0,               // seconds (sidereal)
    .rotation_dir = END_BODY_DIR_NONE,  // dir

    .width = 0,   // tiles
    .height = 0,  // tiles
  },
}
#mir_tag_end
