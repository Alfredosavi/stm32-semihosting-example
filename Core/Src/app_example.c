/*
 * app_example.c
 *
 *  Created on: Oct 16, 2025
 *      Author: Alfredo Savi
 */

#include "app_example.h"

#include "stdio.h"
#include "stdbool.h"

#include "data.h"


// Set the root path to your project folder on the host machine. Example for Windows:
// #define	ROOT_PATH	        "C:/Users/your_user/.../semihosting_example/" // FIXME: Uncomment this line and set the absolute path to your project's root directory.

#define NAME_FILE_READ      "example_data.txt"
#define NAME_FILE_WRITE     "example.txt"
#define NAME_DIR_WRITE      "Output/"
#define MAX_BUFFER_SIZE     128



extern void initialise_monitor_handles(void);
void write_file(void);
void read_file(void);



void app_example(void)
{
    // Without this call, the semihosting functions (like printf, fopen, etc.)
    // may not work correctly because the debugger needs to
    // set up the communication channel between the target and host.
	initialise_monitor_handles();

    // Example usage of semihosting functions
    printf("Semihosting example started.\n");

    // Read a file from the host filesystem
    read_file();

    // Write a file to the host filesystem
    write_file();

    // End of example
    printf("Semihosting example completed.\n");


    while (true) {
        // LOOP
    }

}



void read_file(void)
{
    printf("\n=== Starting semihosting file read example ===\n");

    // Build full file path
    const char *filename = ROOT_PATH NAME_FILE_READ;

    // Attempt to open the file for reading
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("[ERROR] Could not open file: %s\n", filename);
        printf("Make sure the file exists in your project directory.\n");
        // Optionally print current working directory (if semihosting supports)
        // system("pwd");
        while (1); // Stop execution for debugging
    }else {
        printf("[INFO] File opened successfully.\n");
    }

    printf("[INFO] Reading file: %s\n\n", filename);

    char buffer[MAX_BUFFER_SIZE];

    // Read line by line until EOF
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);  // show line number (useful for demo)
    }

    if (ferror(fp)) {
        printf("\n[WARNING] An error occurred while reading the file.\n");
    }

    fclose(fp);
    printf("\n=== End of file ===\n\n");
}



void write_file(void)
{
    printf("\n=== Starting semihosting file write example ===\n");

    // Build full file path
    const char *filename = ROOT_PATH NAME_DIR_WRITE NAME_FILE_WRITE;

    // Attempt to open the file for writing
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not create %s\n", filename);
        printf("Make sure semihosting is enabled and writable.\n");
        while (1);
    }

    printf("Writing %d bytes to %s ...\n", sizeof(data), filename);

    // Write data array to file
    size_t written = 0;
    for (size_t i = 0; i < sizeof(data); i++) {
        if (fputc(data[i], fp) == EOF) {
            printf("Error while writing at byte %d.\n", i);
            fclose(fp);
            while (1);
        }
        written++;
    }

    fclose(fp);
    printf("File written successfully (%d bytes).\n", written);
    printf("End of write operation.\n");

	printf("\nCheck your project folder on the host PC.\n\n");
}
