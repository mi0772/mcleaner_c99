/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

typedef struct {
    int files_removed;
    long long space_freed;
} clean_temp_data_t;

static int is_temp_file(const char* path) {
    const char* filename = strrchr(path, '/');
    if (filename) filename++;
    else filename = path;

    if (strstr(filename, ".tmp") || strstr(filename, ".temp") ||
        strstr(filename, "temp")) {
        return 1;
    }

    if (strstr(path, "Downloads")) {
        if ((strstr(filename, ".dmg") || strstr(filename, ".pkg") ||
             strstr(filename, ".zip") || strstr(filename, ".tar") ||
             strstr(filename, ".gz") || strstr(filename, ".iso")) &&
            is_file_older_than_days(path, 30)) {
            return 1;
        }
    }

    return 0;
}

static int remove_temp_file(const char* path, void* data) {
    clean_temp_data_t* clean_data = (clean_temp_data_t*)data;
    struct stat st;

    if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
        if (is_temp_file(path)) {
            long long file_size = st.st_size;

            if (unlink(path) == 0) {
                clean_data->files_removed++;
                clean_data->space_freed += file_size;
                printf("Removed: %s\n", path);
            } else {
                perror(path);
            }
        }
    }
    return 0;
}

clean_result_t clean_temp(void) {
    char* home = get_home_directory();
    clean_result_t result = {0, 0};

    if (home == NULL) {
        fprintf(stderr, "Error: Could not determine home directory\n");
        return result;
    }

    char temp_paths[4][MAX_PATH_LEN];
    snprintf(temp_paths[0], sizeof(temp_paths[0]), "/tmp");
    snprintf(temp_paths[1], sizeof(temp_paths[1]), "/var/tmp");
    snprintf(temp_paths[2], sizeof(temp_paths[2]), "%s/Downloads", home);
    snprintf(temp_paths[3], sizeof(temp_paths[3]), "%s/Library/Application Support/TemporaryItems", home);

    const char* temp_names[] = {
        "System Temp (/tmp)",
        "Variable Temp (/var/tmp)",
        "Downloads",
        "Temporary Items"
    };

    clean_temp_data_t clean_data = {0, 0};

    printf("Cleaning temporary files...\n");

    for (int i = 0; i < 4; i++) {
        printf("Cleaning %s...\n", temp_names[i]);

        if (walk_directory(temp_paths[i], remove_temp_file, &clean_data) != 0) {
            printf("Warning: Could not access %s\n", temp_paths[i]);
        }
    }

    result.files_removed = clean_data.files_removed;
    result.space_freed = clean_data.space_freed;

    return result;
}