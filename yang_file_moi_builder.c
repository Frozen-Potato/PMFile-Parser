#include "yang_file_moi_builder.h"
#include "file_yang_data.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define ADD_LEAF(parent, mod, name, val) \
    if (val && strlen(val) > 0) { \
        if (!lyd_new_term(ctx, parent, mod, name, val, 0, NULL)) { \
            fprintf(stderr, "Failed to add leaf %s\n", name); \
            return -1; \
        } \
    }

int build_file_moi_lyd(struct ly_ctx *ctx, const YangFileInfo *info, struct lyd_node **out_root) {
    if (!ctx || !info || !out_root) return -1;

    struct lyd_node *file_node = NULL;
    struct lys_module *mod = ly_ctx_get_module_implemented(ctx, "_3gpp-common-files");
    if (!mod) {
        fprintf(stderr, "YANG module '_3gpp-common-files' not loaded\n");
        return -1;
    }

    const char *ns = mod->name;

    // Create <file> container node
    file_node = lyd_new_inner(ctx, NULL, ns, "file", 0);
    if (!file_node) {
        fprintf(stderr, "Failed to create <file> node\n");
        return -1;
    }

    // Fill basic leaves
    ADD_LEAF(file_node, ns, "file-name", info->pm_info.file_id);
    ADD_LEAF(file_node, ns, "file-location", info->file_location);
    ADD_LEAF(file_node, ns, "file-compression", info->file_compression);

    // Convert file size to string
    char size_buf[32];
    snprintf(size_buf, sizeof(size_buf), "%" PRIu64, info->file_size);
    ADD_LEAF(file_node, ns, "file-size", size_buf);

    ADD_LEAF(file_node, ns, "file-data-type", info->file_data_type);
    ADD_LEAF(file_node, ns, "file-format", info->file_format);
    ADD_LEAF(file_node, ns, "file-ready-time", info->file_ready_time_str);
    ADD_LEAF(file_node, ns, "file-expiration-time", info->file_expiration_time_str);

    // Determine fileContent value based on fileLocation
    char content_buf[1024] = {0};
    if (strncmp(info->file_location, "file://", 7) == 0) {
        strncpy(content_buf, "Local file — see fileLocation", sizeof(content_buf) - 1);
    } else if (strncmp(info->file_location, "sftp://", 7) == 0 ||
               strncmp(info->file_location, "http://", 7) == 0 ||
               strncmp(info->file_location, "https://", 8) == 0) {
        strncpy(content_buf, "Remote file — content not accessible via fileContent", sizeof(content_buf) - 1);
    } else {
        strncpy(content_buf, "Unknown source", sizeof(content_buf) - 1);
    }
    ADD_LEAF(file_node, ns, "file-content", content_buf);

    // Optional fields
    ADD_LEAF(file_node, ns, "job-id", info->job_id);
    ADD_LEAF(file_node, ns, "job-ref", info->job_ref);
    ADD_LEAF(file_node, ns, "reporting-controller", info->pm_info.rc);

    *out_root = file_node;
    return 0;
}
