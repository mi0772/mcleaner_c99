/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

void print_usage(const char* program_name) {
    printf("mcleaner_c99 - A utility to clean junk files on macOS\n\n");
    printf("USAGE:\n");
    printf("    %s <COMMAND>\n\n", program_name);
    printf("COMMANDS:\n");
    printf("    scan                 Scan system for junk files without removing them\n");
    printf("    clean-cache          Clean system and user cache files\n");
    printf("    clean-dsstore        Remove .DS_Store files recursively\n");
    printf("    clean-temp           Clean temporary files and old downloads\n");
    printf("    maintenance <period> Run system maintenance scripts\n");
    printf("                        <period> can be: daily, weekly, monthly\n");
    printf("    help                 Show this help message\n\n");
    printf("EXAMPLES:\n");
    printf("    %s scan                    # Show what would be cleaned\n", program_name);
    printf("    %s clean-cache             # Remove cache files\n", program_name);
    printf("    %s maintenance daily       # Run daily maintenance\n", program_name);
    printf("\nNOTE: Always run 'scan' first to see what will be removed.\n");
    printf("      Some operations require sudo privileges.\n");
}

void print_scan_results(const scan_result_t* results) {
    char cache_size_str[32], temp_size_str[32], total_size_str[32];

    format_size(results->cache_size, cache_size_str);
    format_size(results->temp_size, temp_size_str);
    format_size(results->total_size, total_size_str);

    printf("\n=== SCAN RESULTS ===\n");
    printf("Cache files:     %s\n", cache_size_str);
    printf(".DS_Store files: %d files\n", results->dsstore_count);
    printf("Temporary files: %s\n", temp_size_str);
    printf("-------------------\n");
    printf("Total recoverable: %s\n", total_size_str);
    printf("\nRun specific clean commands to remove these files.\n");
}

void print_clean_results(const char* operation, const clean_result_t* results) {
    char space_freed_str[32];
    format_size(results->space_freed, space_freed_str);

    printf("\n=== %s RESULTS ===\n", operation);
    printf("Files removed: %d\n", results->files_removed);
    printf("Space freed:   %s\n", space_freed_str);
    printf("Operation completed successfully.\n");
}