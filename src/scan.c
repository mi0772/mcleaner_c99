/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

typedef struct {
    long long total_size;
    int count;
} scan_data_t;

static int cache_callback(const char* path, void* data) {
    scan_data_t* scan_data = (scan_data_t*)data;
    struct stat st;

    if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
        scan_data->total_size += st.st_size;
        scan_data->count++;
    }
    return 0;
}

static int dsstore_callback(const char* path, void* data) {
    scan_data_t* scan_data = (scan_data_t*)data;

    if (strstr(path, ".DS_Store") != NULL) {
        scan_data->count++;
        scan_data->total_size += get_file_size(path);
    }
    return 0;
}

static int temp_callback(const char* path, void* data) {
    scan_data_t* scan_data = (scan_data_t*)data;
    struct stat st;

    if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
        const char* filename = strrchr(path, '/');
        if (filename) filename++;
        else filename = path;

        if (strstr(filename, ".tmp") || strstr(filename, ".temp") ||
            strstr(filename, "temp") || strstr(filename, ".dmg") ||
            strstr(filename, ".pkg") || strstr(filename, ".zip")) {

            if (strstr(path, "Downloads") && is_file_older_than_days(path, 30)) {
                scan_data->total_size += st.st_size;
                scan_data->count++;
            } else if (!strstr(path, "Downloads")) {
                scan_data->total_size += st.st_size;
                scan_data->count++;
            }
        }
    }
    return 0;
}

long long scan_cache_directories(void) {
    char* home = get_home_directory();
    if (home == NULL) {
        return 0;
    }

    char cache_paths[3][MAX_PATH_LEN];
    snprintf(cache_paths[0], sizeof(cache_paths[0]), "%s/Library/Caches", home);
    snprintf(cache_paths[1], sizeof(cache_paths[1]), "/Library/Caches");
    snprintf(cache_paths[2], sizeof(cache_paths[2]), "/tmp");

    scan_data_t scan_data = {0, 0};

    for (int i = 0; i < 3; i++) {
        walk_directory(cache_paths[i], cache_callback, &scan_data);
    }

    return scan_data.total_size;
}

int count_dsstore_files(void) {
    char* home = get_home_directory();
    if (home == NULL) {
        return 0;
    }

    scan_data_t scan_data = {0, 0};
    walk_directory(home, dsstore_callback, &scan_data);

    return scan_data.count;
}

long long scan_temp_files(void) {
    char* home = get_home_directory();
    if (home == NULL) {
        return 0;
    }

    char temp_paths[4][MAX_PATH_LEN];
    snprintf(temp_paths[0], sizeof(temp_paths[0]), "/tmp");
    snprintf(temp_paths[1], sizeof(temp_paths[1]), "/var/tmp");
    snprintf(temp_paths[2], sizeof(temp_paths[2]), "%s/Downloads", home);
    snprintf(temp_paths[3], sizeof(temp_paths[3]), "%s/Library/Application Support/TemporaryItems", home);

    scan_data_t scan_data = {0, 0};

    for (int i = 0; i < 4; i++) {
        walk_directory(temp_paths[i], temp_callback, &scan_data);
    }

    return scan_data.total_size;
}

scan_result_t scan_system(void) {
    scan_result_t result = {0};

    printf("Scanning system for junk files...\n");

    printf("Scanning cache directories...\n");
    result.cache_size = scan_cache_directories();

    printf("Counting .DS_Store files...\n");
    result.dsstore_count = count_dsstore_files();

    printf("Scanning temporary files...\n");
    result.temp_size = scan_temp_files();

    result.total_size = result.cache_size + result.temp_size;

    return result;
}