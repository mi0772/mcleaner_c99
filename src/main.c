/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char* command = argv[1];

    if (strcmp(command, "help") == 0 || strcmp(command, "--help") == 0 || strcmp(command, "-h") == 0) {
        print_usage(argv[0]);
        return 0;
    }

    if (strcmp(command, "scan") == 0) {
        scan_result_t results = scan_system();
        print_scan_results(&results);
        return 0;
    }

    if (strcmp(command, "clean-cache") == 0) {
        printf("WARNING: This will remove cache files. Continue? (y/N): ");
        char confirm = getchar();
        if (confirm != 'y' && confirm != 'Y') {
            printf("Operation cancelled.\n");
            return 0;
        }

        clean_result_t results = clean_cache();
        print_clean_results("CACHE CLEANING", &results);
        return 0;
    }

    if (strcmp(command, "clean-dsstore") == 0) {
        printf("WARNING: This will remove all .DS_Store files. Continue? (y/N): ");
        char confirm = getchar();
        if (confirm != 'y' && confirm != 'Y') {
            printf("Operation cancelled.\n");
            return 0;
        }

        clean_result_t results = clean_dsstore();
        print_clean_results("DS_STORE CLEANING", &results);
        return 0;
    }

    if (strcmp(command, "clean-temp") == 0) {
        printf("WARNING: This will remove temporary files. Continue? (y/N): ");
        char confirm = getchar();
        if (confirm != 'y' && confirm != 'Y') {
            printf("Operation cancelled.\n");
            return 0;
        }

        clean_result_t results = clean_temp();
        print_clean_results("TEMPORARY FILES CLEANING", &results);
        return 0;
    }

    if (strcmp(command, "maintenance") == 0) {
        if (argc < 3) {
            fprintf(stderr, "Error: maintenance command requires a period argument\n");
            fprintf(stderr, "Usage: %s maintenance <daily|weekly|monthly>\n", argv[0]);
            return 1;
        }

        const char* period = argv[2];
        printf("WARNING: This will run system maintenance scripts with sudo. Continue? (y/N): ");
        char confirm = getchar();
        if (confirm != 'y' && confirm != 'Y') {
            printf("Operation cancelled.\n");
            return 0;
        }

        int result = run_maintenance(period);
        if (result == 0) {
            printf("\nMaintenance completed successfully.\n");
        } else {
            printf("\nMaintenance completed with warnings.\n");
        }
        return result;
    }

    fprintf(stderr, "Error: Unknown command '%s'\n", command);
    fprintf(stderr, "Use '%s help' for usage information.\n", argv[0]);
    return 1;
}