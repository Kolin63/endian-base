#mir_data init_data

#mir_tag_start PREPROC
#include "base/end_data.h"
#mir_tag_end

#mir_tag_start function_init
end_init_data();
#mir_tag_end

#mir_tag_start function_load
end_load_data();
#mir_tag_end

#mir_tag_start function_save
end_save_data();
#mir_tag_end

#mir_tag_start function_cleanup
end_cleanup_data();
#mir_tag_end
