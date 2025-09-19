/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#ifndef MCLEANER_H
#define MCLEANER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <time.h>
#include <pwd.h>

#define MAX_PATH_LEN 4096
#define MAX_COMMAND_LEN 1024

typedef struct {
    long long cache_size;
    int dsstore_count;
    long long temp_size;
    long long total_size;
} scan_result_t;

typedef struct {
    int files_removed;
    long long space_freed;
} clean_result_t;

/* Function prototypes */

/* Utility functions */
char* get_home_directory(void);
long long get_file_size(const char* path);
int is_file_older_than_days(const char* path, int days);
void format_size(long long bytes, char* output);

/* Scanning functions */
scan_result_t scan_system(void);
long long scan_cache_directories(void);
int count_dsstore_files(void);
long long scan_temp_files(void);

/* Cleaning functions */
clean_result_t clean_cache(void);
clean_result_t clean_dsstore(void);
clean_result_t clean_temp(void);

/* Maintenance functions */
int run_maintenance(const char* period);

/* Directory walking functions */
int walk_directory(const char* path, int (*callback)(const char*, void*), void* data);

/* Command line interface */
void print_usage(const char* program_name);
void print_scan_results(const scan_result_t* results);
void print_clean_results(const char* operation, const clean_result_t* results);

#endif /* MCLEANER_H */