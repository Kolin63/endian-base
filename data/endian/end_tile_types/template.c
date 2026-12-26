#mir_tag_start end_tile_type
#mir_tag_data << SET_ID>>
(struct end_tile_type){
  .coms = (struct end_com_group_endian_tile_type){
    .name = "Biome Name",
    .terrain = END_TERRAIN_FLAT,  // or WATER or MOUNTAINS
  },
}
#mir_tag_end
