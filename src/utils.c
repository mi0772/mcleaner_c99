/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

char* get_home_directory(void) {
    char* home = getenv("HOME");
    if (home == NULL) {
        struct passwd *pw = getpwuid(getuid());
        if (pw != NULL) {
            home = pw->pw_dir;
        }
    }
    return home;
}

long long get_file_size(const char* path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return (long long)st.st_size;
    }
    return 0;
}

int is_file_older_than_days(const char* path, int days) {
    struct stat st;
    if (stat(path, &st) != 0) {
        return 0;
    }

    time_t now = time(NULL);
    time_t threshold = now - (days * 24 * 3600);

    return st.st_mtime < threshold;
}

void format_size(long long bytes, char* output) {
    const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    int unit = 0;
    double size = (double)bytes;

    while (size >= 1024.0 && unit < 4) {
        size /= 1024.0;
        unit++;
    }

    if (unit == 0) {
        snprintf(output, 32, "%lld %s", bytes, units[unit]);
    } else {
        snprintf(output, 32, "%.2f %s", size, units[unit]);
    }
}

int walk_directory(const char* path, int (*callback)(const char*, void*), void* data) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        return -1;
    }

    struct dirent* entry;
    char full_path[MAX_PATH_LEN];
    int result = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        if (callback(full_path, data) != 0) {
            result = -1;
            break;
        }

        struct stat st;
        if (stat(full_path, &st) == 0 && S_ISDIR(st.st_mode)) {
            if (walk_directory(full_path, callback, data) != 0) {
                result = -1;
                break;
            }
        }
    }

    closedir(dir);
    return result;
}