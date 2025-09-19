/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

typedef struct {
    int files_removed;
    long long space_freed;
} clean_dsstore_data_t;

static int remove_dsstore_file(const char* path, void* data) {
    clean_dsstore_data_t* clean_data = (clean_dsstore_data_t*)data;

    if (strstr(path, ".DS_Store") != NULL) {
        long long file_size = get_file_size(path);

        if (unlink(path) == 0) {
            clean_data->files_removed++;
            clean_data->space_freed += file_size;
            printf("Removed: %s\n", path);
        } else {
            perror(path);
        }
    }
    return 0;
}

clean_result_t clean_dsstore(void) {
    char* home = get_home_directory();
    clean_result_t result = {0, 0};

    if (home == NULL) {
        fprintf(stderr, "Error: Could not determine home directory\n");
        return result;
    }

    clean_dsstore_data_t clean_data = {0, 0};

    printf("Cleaning .DS_Store files from home directory...\n");

    if (walk_directory(home, remove_dsstore_file, &clean_data) != 0) {
        fprintf(stderr, "Error: Could not access home directory\n");
        return result;
    }

    result.files_removed = clean_data.files_removed;
    result.space_freed = clean_data.space_freed;

    return result;
}