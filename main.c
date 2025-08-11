#include <stdio.h>
#include "args.h"
#include "watcher.h"
#include "state_table.h"

int main(int argc, char *argv[]) {
    ProgramOptions opts;
    parse_args(argc, argv, &opts);

    if (opts.showHelp) {
        show_usage();
        return 0;
    }

    if (opts.cleanUpAction) {
        state_table_init();
        state_table_load_from_folder(opts.watchedFolder);
        state_table_cleanup();  // optional cleanup if implemented
        state_table_save_to_folder(opts.watchedFolder);
        state_table_free();
        return 0;
    }

    state_table_init();
    state_table_load(".");
    watcher_run(opts.watchedFolder, opts.pollingInterval);
    state_table_free();

    return 0;
}
