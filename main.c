#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include "file_io.h"

#define false 0
#define true 1

#define INITIAL_HEADER_CAPACITY 4
#define INITIAL_BUFFER_SIZE 256

struct ResponseData {
    char* data;
    size_t size;
};

time_t start_time = 0;


void display_main_menu() {
    printf("\n=== REST API Tester ===\n");
    printf("1. Change Method\n");
    printf("2. Change URL\n");
    printf("3. Manage Headers\n");
    printf("4. Change Body\n");
    printf("5. View Current Request\n");
    printf("6. SEND REQUEST\n");
    printf("7. Save Current Request Configuration\n");
    printf("8. Load Request Configuration\n");
    printf("9. Exit\n");
    printf("Select an option (1-9): ");
}

void display_method_menu() {
    printf("\nSelect HTTP Method:\n");
    printf("1. GET\n");
    printf("2. POST\n");
    printf("3. PUT\n");
    printf("4. DELETE\n");
    printf("5. PATCH\n");
    printf("Select method (1-5): ");
}

void display_header_menu() {
    printf("\n--- Header Management ---\n");
    printf("1. Add Header\n");
    printf("2. View Headers\n");
    printf("3. Delete 1 Header\n");
    printf("4. Delete All Headers\n");
    printf("5. Return to Main Menu\n");
    printf("Select option (1-5): ");
}

void printf_e_malloc_failed() {
    printf("Error: Memory allocation failed.\n");
}

void printf_e_invalid_choice() {
    printf("Error: Invalid choice.\n");
}

void printf_e_read_failed() {
    printf("Error: Reading input failed.\n");
}

void write_log() {
    FILE* log_file = fopen("log.txt", "a");
    if (!log_file) {
        printf("Error: Could not open log file.\n");
        return;
    }

    char time_str[50];
    

    if (start_time == 0) {
        start_time = time(NULL);

        struct tm* tm_info = localtime(&start_time);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

        fprintf(log_file, "[%s] Program started\n", time_str);
    } else {
        time_t end_time = time(NULL);
        double duration = difftime(end_time, start_time);

        struct tm* tm_info = localtime(&start_time);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

        fprintf(log_file, "[%s] Program ended. Runtime: %.0f seconds\n", time_str, duration);
    }

    fclose(log_file);
}

char* string_duplicate(const char* str) {
    if (!str)
        return NULL;
    size_t len = strlen(str);
    char* new_str = (char*)malloc(len + 1);
    if(!new_str) {
        return NULL;
    }
    strcpy(new_str, str);
    return new_str;
}

void init_request(struct APIRequest* request) {
    request->method = string_duplicate("GET");
    request->url = string_duplicate("");
    request->headers = (char**)malloc(INITIAL_HEADER_CAPACITY * sizeof(char*));
    request->header_count = 0;
    request->header_capacity = INITIAL_HEADER_CAPACITY;
    request->body = string_duplicate("");

    if (!request->method ||
        !request->url ||
        !request->headers ||
        !request->body
    ) {
        printf_e_malloc_failed();
        printf("Exiting due to failure during initialization...\n");
        exit(EXIT_FAILURE);
    }
}

void free_request(struct APIRequest* request) {
    free(request->method);
    free(request->url);
    for (int i = 0; i < request->header_count; i++) {
        free(request->headers[i]);
    }
    free(request->headers);
    free(request->body);
}

int read_next_char(char* ch) {
    *ch = fgetc(stdin);

    if (*ch == EOF || *ch == '\n') {
        return false;
    }

    return true;
}

void clear_input_buffer() {
    char c;
    while (read_next_char(&c));
}

char* read_line_dynamic() {
    size_t buffer_size = INITIAL_BUFFER_SIZE;
    char* buffer = (char*)malloc(buffer_size);
    if (!buffer) {
        printf_e_malloc_failed();
        return NULL;
    }

    if (!fgets(buffer, buffer_size, stdin)) {
        printf_e_read_failed();
        free(buffer);
        return NULL;
    }

    while (buffer[strcspn(buffer, "\n")] == '\0') {
        char c;
        if (!read_next_char(&c)) {
            break;
        }
        
        size_t len = strlen(buffer);
        buffer_size *= 2;
        char* new_buffer = (char*)realloc(buffer, buffer_size);
        if (!new_buffer) {
            printf_e_malloc_failed();
            free(buffer);
            return NULL;
        }
        buffer = new_buffer;
        buffer[len] = c;
        
        if (!fgets(buffer + len + 1, buffer_size - len - 1, stdin)) {
            printf_e_read_failed();
            free(buffer);
            return NULL;
        }
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer;
}

void change_method(struct APIRequest* request) {
    display_method_menu();

    int choice;
    int result = scanf("%d", &choice);

    clear_input_buffer();

    if (result != 1) {
        printf_e_invalid_choice();
        printf("Method has not been changed.\n");
        return;
    }
    
    const char* new_method = NULL;
    switch (choice) {
        case 1:
            new_method = "GET";
            break;
        case 2:
            new_method = "POST";
            break;
        case 3:
            new_method = "PUT";
            break;
        case 4:
            new_method = "DELETE";
            break;
        case 5:
            new_method = "PATCH";
            break;
        default:
            printf_e_invalid_choice();
            printf("Method has not been changed.\n");
            return;
    }
    
    char* new_method_str = string_duplicate(new_method);
    if (!new_method_str) {
        printf_e_malloc_failed();
        printf("Method has not been changed.\n");
        return;
    }

    free(request->method);
    request->method = new_method_str;
    printf("Method set to: %s\n", request->method);
}

void change_url(struct APIRequest* request) {
    printf("\nEnter request URL (leave empty to cancel): ");
    char* temp_url = read_line_dynamic();
    
    if (!temp_url) {
        printf("URL has not been changed.\n");
        return;
    }

    if (temp_url[0] == '\0') {
        printf("Cancelled. URL has not been changed.\n");
        free(temp_url);
        return;
    }

    free(request->url);
    request->url = temp_url;
    printf("URL set to: %s\n", request->url);
}

void add_header(struct APIRequest* request) {
    printf("\nEnter header (e.g., Content-Type: application/json) (leave empty to cancel): ");
    char* temp_header = read_line_dynamic();
    
    if (!temp_header) {
        printf("Header has not been added.\n");
        return;
    }

    if (temp_header[0] == '\0') {
        printf("Cancelled. Header has not been added.\n");
        free(temp_header);
        return;
    }

    if (request->header_count >= request->header_capacity) {
        request->header_capacity *= 2;
        char** new_headers = (char**)realloc(request->headers, request->header_capacity * sizeof(char*));
        if (!new_headers) {
            printf_e_malloc_failed();
            printf("Header has not been added.\n");
            free(temp_header);
            return;
        }
        request->headers = new_headers;
    }

    request->headers[request->header_count] = temp_header;
    request->header_count++;
    printf("Header added: %s\n", request->headers[request->header_count - 1]);
}

void display_headers(struct APIRequest* request) {
    if (request->header_count == 0) {
        printf("\nNo headers set.\n");
    } else {
        printf("\nCurrent Headers:\n");
        for (int i = 0; i < request->header_count; i++) {
            printf("%d. %s\n", i + 1, request->headers[i]);
        }
    }
}

void delete_header(struct APIRequest* request) {
    if (request->header_count == 0) {
        printf("\nNo headers to delete.\n");
        return;
    }
    
    display_headers(request);

    printf("Enter header number to delete (1-%d, 0 to cancel): ", request->header_count);
    int choice;
    int result = scanf("%d", &choice);

    clear_input_buffer();

    if (result && choice == 0) {
        printf("Cancelled. No header deleted.\n");
        return;
    } else if (result != 1 || choice < 1 || choice > request->header_count) {
        printf_e_invalid_choice();
        printf("No header deleted.\n");
        return;
    }

    char* deleted_header = request->headers[choice - 1];
    
    for (int i = choice - 1; i < request->header_count - 1; i++) {
        request->headers[i] = request->headers[i + 1];
    }
    request->header_count--;
    printf("Header %d deleted: %s\n", choice, deleted_header);
    free(deleted_header);
}

void delete_all_headers(struct APIRequest* request) {
    if (request->header_count == 0) {
        printf("\nNo headers to delete.\n");
        return;
    }

    display_headers(request);

    printf("Are you sure you want to delete all headers? (y/n): ");
    char confirm;
    int result = scanf(" %c", &confirm);

    clear_input_buffer();

    if (result != 1 || (confirm != 'y' && confirm != 'Y')) {
        printf("Cancelled. No headers deleted.\n");
        return;
    }

    for (int i = 0; i < request->header_count; i++) {
        free(request->headers[i]);
    }
    request->header_count = 0;
    printf("All headers deleted.\n");
}

void manage_headers(struct APIRequest* request) {
    while (true) {
        display_header_menu();
        
        int choice;
        int result = scanf("%d", &choice);

        clear_input_buffer();

        if (result != 1) {
            printf_e_invalid_choice();
            printf("Please try again.\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                add_header(request);
                break;
            case 2:
                display_headers(request);
                break;
            case 3:
                delete_header(request);
                break;
            case 4:
                delete_all_headers(request);
                break;
            case 5:
                return;
            default:
                printf_e_invalid_choice();
                printf("Please try again.\n");
        }
    }
}

void change_body(struct APIRequest* request) {
    printf("\nEnter request body (press Enter twice to finish):\n");
    
    size_t body_capacity = INITIAL_BUFFER_SIZE;
    char* temp_body = (char*)malloc(body_capacity);
    if (!temp_body) {
        printf_e_malloc_failed();
        printf("Body has not been changed.\n");
        return;
    }
    temp_body[0] = '\0';
    
    while (true) {
        printf("> ");
        char* line = read_line_dynamic();
        if (!line) {
            printf("Body has not been changed.\n");
            free(temp_body);
            return;
        }

        if (line[0] == '\0') {
            free(line);
            break;
        }

        size_t current_len = strlen(temp_body);
        size_t line_len = strlen(line);
        size_t needed = current_len + line_len + 2;
        
        if (needed > body_capacity) {
            while (body_capacity < needed) {
                body_capacity *= 2;
            }
            char* new_body = (char*)realloc(temp_body, body_capacity);
            if (!new_body) {
                printf_e_malloc_failed();
                printf("Body has not been changed.\n");
                free(line);
                free(temp_body);
                return;
            }
            temp_body = new_body;
        }

        if (current_len > 0) {
            strcat(temp_body, "\n");
        }
        strcat(temp_body, line);
        free(line);
    }

    free(request->body);
    request->body = temp_body;
    printf("\nBody set to:\n%s", strlen(request->body) > 0 ? request->body : "[empty]");
    printf("\n");
}

void display_request(struct APIRequest* request) {
    printf("\n--- Current Request ---\n");
    printf("Method: %s\n", request->method);
    printf("URL: %s\n", strlen(request->url) > 0 ? request->url : "[not set]");
    printf("Headers (%d):\n", request->header_count);
    for (int i = 0; i < request->header_count; i++) {
        printf("  %s\n", request->headers[i]);
    }
    printf("Body:\n%s\n", strlen(request->body) > 0 ? request->body : "[empty]");
    printf("-----------------------\n");
}

static size_t write_callback(void* data, size_t size, size_t nmemb, void* clientp) {
    size_t realsize = nmemb;
    struct ResponseData* mem = (struct ResponseData*)clientp;
    char* ptr = realloc(mem->data, mem->size + realsize + 1);
    
    if (!ptr) {
        printf_e_malloc_failed();
        return 0;
    }
    
    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), data, realsize);
    mem->size += realsize;
    mem->data[mem->size] = 0;
    
    return realsize;
}

void send_request(struct APIRequest* request) {
    if (strlen(request->url) == 0) {
        printf("Error: URL is not set\n");
        return;
    }

    CURLcode res = curl_global_init(CURL_GLOBAL_ALL);

    if (res != CURLE_OK) {
        printf("Error: curl global initialization failed: %s\n", curl_easy_strerror(res));
        return;
    }

    CURL* curl = curl_easy_init();
    if (!curl) {
        printf("Error: Failed to initialize curl\n");
        curl_global_cleanup();
        return;
    }

    struct ResponseData response = {0};

    curl_easy_setopt(curl, CURLOPT_URL, request->url);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, request->method);

    struct curl_slist* headers = NULL;
    if (request->header_count > 0) {
        for (int i = 0; i < request->header_count; i++) {
            headers = curl_slist_append(headers, request->headers[i]);
        }
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    }

    if (strlen(request->body) > 0) {
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request->body);
    }

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void*)&response);
    
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    
    printf("\nSending request...\n");
    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        printf("Error: Request failed: %s\n", curl_easy_strerror(res));
    } else {
        long http_code = 0;
        double elapsed = 0.0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &elapsed);

        printf("\n=== Response ===\n");
        printf("HTTP Status: %ld\n", http_code);
        printf("Response Time: %.2f seconds\n", elapsed);
        printf("Response Body:\n%s\n", response.data);
        printf("================\n");
    }

    free(response.data);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
}

void save_request(struct APIRequest* request) {
    save_request_to_file(request);
}

void load_request(struct APIRequest* request) {
    if (load_request_from_file(request)) {
        display_request(request);
    }
}

#ifndef UNIT_TEST
int main() {
    atexit(write_log);
    write_log();
    
    struct APIRequest request;
    init_request(&request);
    printf("Welcome to REST API Tester\n");

    int choice;
    int result;
    while (true) {
        display_main_menu();
        result = scanf("%d", &choice);
        
        clear_input_buffer();
        
        if (result != 1) {
            printf_e_invalid_choice();
            printf("Please try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                change_method(&request);
                break;
            case 2:
                change_url(&request);
                break;
            case 3:
                manage_headers(&request);
                break;
            case 4:
                change_body(&request);
                break;
            case 5:
                display_request(&request);
                break;
            case 6:
                send_request(&request);
                break;
            case 7:
                save_request(&request);
                break;
            case 8:
                load_request(&request);
                break;
            case 9:
                printf("Exiting...\n");
                free_request(&request);
                return 0;
            default:
                printf_e_invalid_choice();
                printf("Please try again.\n");
        }
    }
    return 0;
}
#endif
