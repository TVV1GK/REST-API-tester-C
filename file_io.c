#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "file_io.h"

#define false 0
#define true 1

#define INITIAL_BUFFER_SIZE 256

static void printf_e_malloc_failed() {
    printf("Error: Memory allocation failed.\n");
}

static void printf_e_read_failed() {
    printf("Error: Reading input failed.\n");
}

static int read_next_char(char* ch) {
    *ch = fgetc(stdin);
    if (*ch == EOF || *ch == '\n') {
        return false;
    }
    return true;
}
 
static int write_string(FILE* file, const char* str) {
    size_t len = strlen(str);
    if (fwrite(&len, sizeof(size_t), 1, file) != 1) {
        return false;
    }
    if (len > 0 && fwrite(str, sizeof(char), len, file) != len) {
        return false;
    }
    return true;
}

static char* read_string(FILE* file) {
    size_t len;
    if (fread(&len, sizeof(size_t), 1, file) != 1) {
        return NULL;
    }
    
    char* str = (char*)malloc(len + 1);
    if (!str) {
        printf_e_malloc_failed();
        return NULL;
    }
    
    if (len > 0) {
        if (fread(str, sizeof(char), len, file) != len) {
            free(str);
            return NULL;
        }
    }
    str[len] = '\0';
    
    return str;
}

static void cleanup_temp_resources(char* path, FILE* file, char* method, char* url,
                            char** headers, int header_count, char* body) {
    if (path) free(path);
    if (file) fclose(file);
    if (method) free(method);
    if (url) free(url);
    if (headers) {
        for (int i = 0; i < header_count; i++) {
            if (headers[i]) free(headers[i]);
        }
        free(headers);
    }
    if (body) free(body);

    printf("Loading request configuration cancelled.\n");
}

int save_request_to_file(struct APIRequest* request) {
    char filename[512];
    time_t now = time(NULL);
    strftime(filename, sizeof(filename), "request_config_%Y%m%d_%H%M%S.bin", localtime(&now));

    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error: Could not open file for writing\n");
        return false;
    }

    if (!write_string(file, request->method)) {
        printf("Error: Failed to write method\n");
        fclose(file);
        return false;
    }

    if (!write_string(file, request->url)) {
        printf("Error: Failed to write URL\n");
        fclose(file);
        return false;
    }

    if (fwrite(&request->header_count, sizeof(int), 1, file) != 1) {
        printf("Error: Failed to write header count\n");
        fclose(file);
        return false;
    }

    for (int i = 0; i < request->header_count; i++) {
        if (!write_string(file, request->headers[i])) {
            printf("Error: Failed to write header %d\n", i + 1);
            fclose(file);
            return false;
        }
    }

    if (!write_string(file, request->body)) {
        printf("Error: Failed to write body\n");
        fclose(file);
        return false;
    }

    fclose(file);
    printf("Request configuration has been saved to %s\n", filename);
    return true;
}

int load_request_from_file(struct APIRequest* request) {
    printf("\nEnter request configuration filepath (leave empty to cancel): ");
    size_t path_size = INITIAL_BUFFER_SIZE;
    char* path = (char*)malloc(path_size);
    if (!path) {
        printf_e_malloc_failed();
        printf("Loading request configuration cancelled.\n");
        return false;
    }

    if (!fgets(path, path_size, stdin)) {
        printf_e_read_failed();
        cleanup_temp_resources(path, NULL, NULL, NULL, NULL, 0, NULL);
        return false;
    }

    while (path[strcspn(path, "\n")] == '\0') {
        char c;
        if (!read_next_char(&c)) {
            break;
        }
        
        size_t len = strlen(path);
        path_size *= 2;
        char* new_path = (char*)realloc(path, path_size);
        if (!new_path) {
            printf_e_malloc_failed();
            cleanup_temp_resources(path, NULL, NULL, NULL, NULL, 0, NULL);
            return false;
        }
        path = new_path;
        path[len] = c;
        
        if (!fgets(path + len + 1, path_size - len - 1, stdin)) {
            printf_e_read_failed();
            cleanup_temp_resources(path, NULL, NULL, NULL, NULL, 0, NULL);
            return false;
        }
    }

    if (path[0] == '\n') {
        cleanup_temp_resources(path, NULL, NULL, NULL, NULL, 0, NULL);
        return false;
    }

    path[strcspn(path, "\n")] = '\0';

    FILE* file = fopen(path, "rb");
    if (!file) {
        printf("Error: Could not open file for reading\n");
        cleanup_temp_resources(path, NULL, NULL, NULL, NULL, 0, NULL);
        return false;
    }

    char* temp_method = read_string(file);
    if (!temp_method) {
        printf("Error: Invalid file format (missing or invalid method)\n");
        cleanup_temp_resources(path, file, NULL, NULL, NULL, 0, NULL);
        return false;
    }

    if (strcmp(temp_method, "GET") != 0 &&
        strcmp(temp_method, "POST") != 0 &&
        strcmp(temp_method, "PUT") != 0 &&
        strcmp(temp_method, "DELETE") != 0 &&
        strcmp(temp_method, "PATCH") != 0)
    {
        printf("Error: Invalid method in configuration file.\n");
        cleanup_temp_resources(path, file, temp_method, NULL, NULL, 0, NULL);
        return false;
    }

    char* temp_url = read_string(file);
    if (!temp_url) {
        printf("Error: Invalid file format (missing or invalid URL)\n");
        cleanup_temp_resources(path, file, temp_method, NULL, NULL, 0, NULL);
        return false;
    }

    int temp_header_count;
    if (fread(&temp_header_count, sizeof(int), 1, file) != 1) {
        printf("Error: Invalid file format (missing or invalid header count)\n");
        cleanup_temp_resources(path, file, temp_method, temp_url, NULL, 0, NULL);
        return false;
    }

    if (temp_header_count < 0) {
        printf("Error: Header count cannot be negative.\n");
        cleanup_temp_resources(path, file, temp_method, temp_url, NULL, 0, NULL);
        return false;
    }

    char** temp_headers = (char**)malloc(temp_header_count * sizeof(char*));
    if (!temp_headers && temp_header_count > 0) {
        printf_e_malloc_failed();
        cleanup_temp_resources(path, file, temp_method, temp_url, NULL, 0, NULL);
        return false;
    }

    for (int i = 0; i < temp_header_count; i++) {
        temp_headers[i] = read_string(file);
        if (!temp_headers[i]) {
            printf("Error: Invalid file format (missing or invalid header %d)\n", i + 1);
            cleanup_temp_resources(path, file, temp_method, temp_url, temp_headers, i, NULL);
            return false;
        }
    }

    char* temp_body = read_string(file);
    if (!temp_body) {
        printf("Error: Invalid file format (missing or invalid body)\n");
        cleanup_temp_resources(path, file, temp_method, temp_url, temp_headers, temp_header_count, NULL);
        return false;
    }

    free(request->method);
    free(request->url);
    for (int i = 0; i < request->header_count; i++) {
        free(request->headers[i]);
    }
    free(request->headers);
    free(request->body);

    request->method = temp_method;
    request->url = temp_url;
    request->header_count = temp_header_count;
    request->header_capacity = temp_header_count;
    request->headers = temp_headers;
    request->body = temp_body;

    fclose(file);
    printf("Request configuration loaded successfully from %s\n", path);
    free(path);
    
    return true;
}
