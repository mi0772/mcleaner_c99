/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

typedef struct {
    int files_removed;
    long long space_freed;
} clean_cache_data_t;

static int remove_cache_file(const char* path, void* data) {
    clean_cache_data_t* clean_data = (clean_cache_data_t*)data;
    struct stat st;

    if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
        long long file_size = st.st_size;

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

clean_result_t clean_cache(void) {
    char* home = get_home_directory();
    clean_result_t result = {0, 0};

    if (home == NULL) {
        fprintf(stderr, "Error: Could not determine home directory\n");
        return result;
    }

    char cache_paths[3][MAX_PATH_LEN];
    snprintf(cache_paths[0], sizeof(cache_paths[0]), "%s/Library/Caches", home);
    snprintf(cache_paths[1], sizeof(cache_paths[1]), "/Library/Caches");
    snprintf(cache_paths[2], sizeof(cache_paths[2]), "/tmp");

    const char* cache_names[] = {
        "User Cache",
        "System Cache",
        "Temporary Files"
    };

    clean_cache_data_t clean_data = {0, 0};

    printf("Cleaning cache directories...\n");

    for (int i = 0; i < 3; i++) {
        printf("Cleaning %s (%s)...\n", cache_names[i], cache_paths[i]);

        if (walk_directory(cache_paths[i], remove_cache_file, &clean_data) != 0) {
            printf("Warning: Could not access %s\n", cache_paths[i]);
        }
    }

    result.files_removed = clean_data.files_removed;
    result.space_freed = clean_data.space_freed;

    return result;
}