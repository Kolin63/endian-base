#mir_data the_moon

#mir_tag_start end_body
{
  .endian_body_info = {
    .type = END_BODY_TYPE_MOON,

    .primary = END_BODY_ENDIAN_EARTH,
    // .system = ...,

    .mass = 806,     // one mass = earth_mass/65536
    .radius = 1737,  // km

    .semi_major_axis = 384399,        // km
    .orbital_period = 2360591,        // seconds (sidereal)
    .orbital_dir = END_BODY_DIR_CCW,  // dir
    .epoch = 963755735,               // july 2000 lunar eclipse
    .epoch_angle = 49152,             // 270* - moon behind earth

    .rotation_period = 2360591,        // seconds (sidereal)
    .rotation_dir = END_BODY_DIR_CCW,  // dir

    .half_height = 0,  // vertical radius in tiles
    .tilemap = NULL,
  },
}
#mir_tag_end
