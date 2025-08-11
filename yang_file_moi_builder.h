#ifndef YANG_FILE_MOI_BUILDER_H
#define YANG_FILE_MOI_BUILDER_H

#include <libyang/libyang.h>
#include "file_yang_data.h"

int build_file_moi_lyd(struct ly_ctx *ctx, const YangFileInfo *info, struct lyd_node **out_root);

#endif
