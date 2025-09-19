/*
 * Date: 2025-09-19
 * Project: mcleaner_c99
 * Author: Carlo Di Giuseppe
 */

#include "mcleaner.h"

int run_maintenance(const char* period) {
    char command[MAX_COMMAND_LEN];
    int result = 0;

    if (strcmp(period, "daily") != 0 &&
        strcmp(period, "weekly") != 0 &&
        strcmp(period, "monthly") != 0) {
        fprintf(stderr, "Error: Invalid maintenance period. Use 'daily', 'weekly', or 'monthly'\n");
        return -1;
    }

    printf("Running %s maintenance scripts...\n", period);

    snprintf(command, sizeof(command), "sudo periodic %s", period);

    printf("Executing: %s\n", command);
    result = system(command);

    if (result != 0) {
        fprintf(stderr, "Warning: Maintenance script execution returned code %d\n", result);
    } else {
        printf("✓ %s maintenance scripts completed successfully\n", period);
    }

    printf("Rebuilding locate cache...\n");
    result = system("sudo launchctl load -w /System/Library/LaunchDaemons/com.apple.locate.plist 2>/dev/null || true");

    if (result == 0) {
        printf("✓ Locate cache rebuild initiated\n");
    } else {
        printf("Warning: Could not rebuild locate cache (code %d)\n", result);
    }

    return 0;
}