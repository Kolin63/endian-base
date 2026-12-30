#mir_data << SET_ID>>

#mir_tag_start end_tag
#mir_tag_end

/* OR */

#mir_tag_start end_rich_tag
{
  int x;
  int y;
}
#mir_tag_end

/* OR */

#mir_tag_start end_rich_tag_type
int
#mir_tag_end

/* OR */

#mir_tag_start end_rich_tag_custom_typedef
typedef int end_tag_%n_%d;
#mir_tag_end
