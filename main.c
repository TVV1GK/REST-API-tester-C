#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define false 0
#define true 1

#define MAX_METHOD_LEN 8
#define MAX_URL_LEN 512
#define MAX_HEADERS 16
#define MAX_HEADER_LEN 1024
#define MAX_BODY_LEN 2048

#define MAX_PATH_LEN 260

struct APIRequest {
    char method[MAX_METHOD_LEN];
    char url[MAX_URL_LEN];
    char headers[MAX_HEADERS][MAX_HEADER_LEN];
    int header_count;
    char body[MAX_BODY_LEN];
};

struct ResponseData {
    char* data;
    size_t size;
};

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

void clear_input_buffer_file(FILE* file) {
    int c;
    do {
        c = fgetc(file);
    }
    while (c != '\n' && c != EOF);
}

void clear_input_buffer() {
    clear_input_buffer_file(stdin);
}

int has_fgets_overflown_file(char* buffer, int max_len, const char* name, FILE* file) {
    if (buffer[strcspn(buffer, "\n")] == '\0') {
        int c = fgetc(file);
        if (c != '\n' && c != EOF) {
            clear_input_buffer_file(file);
            if (name != NULL) {
                printf("Error: %s too long! Maximum length is %d characters.\n", name, max_len - 1);
            }
            return true;
        }
    }
    return false;
}

int has_fgets_overflown(char* buffer, int max_len, const char* name) {
    return has_fgets_overflown_file(buffer, max_len, name, stdin);
}

void change_method(struct APIRequest* request) {
    display_method_menu();

    int choice;
    int result = scanf("%d", &choice);

    clear_input_buffer();

    if (result != 1) {
        printf("Error: Invalid choice. Method has not been changed.\n");
        return;
    }
    
    switch (choice) {
        case 1:
            strcpy_s(request->method, MAX_METHOD_LEN, "GET");
            break;
        case 2:
            strcpy_s(request->method, MAX_METHOD_LEN, "POST");
            break;
        case 3:
            strcpy_s(request->method, MAX_METHOD_LEN, "PUT");
            break;
        case 4:
            strcpy_s(request->method, MAX_METHOD_LEN, "DELETE");
            break;
        case 5:
            strcpy_s(request->method, MAX_METHOD_LEN, "PATCH");
            break;
        default:
            printf("Error: Invalid choice. Method has not been changed.\n");
            return;
    }
    printf("Method set to: %s\n", request->method);
}

void change_url(struct APIRequest* request) {
    printf("\nEnter request URL (leave empty to cancel): ");
    char temp_url[MAX_URL_LEN];
    fgets(temp_url, MAX_URL_LEN, stdin);

    if (has_fgets_overflown(temp_url, MAX_URL_LEN, "URL")) {
        printf("URL has not been changed.\n");
        return;
    } else if (temp_url[0] == '\n') {
        printf("Cancelled. URL has not been changed.\n");
        return;
    }

    temp_url[strcspn(temp_url, "\n")] = '\0';
    strcpy_s(request->url, MAX_URL_LEN, temp_url);
    printf("URL set to: %s\n", request->url);
}

void add_header(struct APIRequest* request) {
    if (request->header_count >= MAX_HEADERS) {
        printf("Error: Maximum headers reached! (%d)\n", MAX_HEADERS);
        return;
    }

    printf("\nEnter header (e.g., Content-Type: application/json) (leave empty to cancel): ");
    char temp_header[MAX_HEADER_LEN];
    fgets(temp_header, MAX_HEADER_LEN, stdin);

    if (has_fgets_overflown(temp_header, MAX_HEADER_LEN, "Header")) {
        printf("Header has not been added.\n");
        return;
    } else if (temp_header[0] == '\n') {
        printf("Cancelled. No header added.\n");
        return;
    }

    temp_header[strcspn(temp_header, "\n")] = '\0';
    strcpy_s(request->headers[request->header_count], MAX_HEADER_LEN, temp_header);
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

    if(result && choice == 0) {
        printf("Cancelled. No header deleted.\n");
        return;
    } else if (result != 1 || choice < 1 || choice > request->header_count) {
        printf("Error: Invalid choice. No header deleted.\n");
        return;
    }

    char deleted_header[MAX_HEADER_LEN];
    strcpy_s(deleted_header, MAX_HEADER_LEN, request->headers[choice - 1]);
    for (int i = choice - 1; i < request->header_count - 1; i++) {
        strcpy_s(request->headers[i], MAX_HEADER_LEN, request->headers[i + 1]);
    }
    request->header_count--;
    printf("Header %d deleted: %s\n", choice, deleted_header);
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
            printf("Error: Invalid choice.\n");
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
                printf("Error: Invalid choice.\n");
        }
    }
}

void change_body(struct APIRequest* request) {
    printf("\nEnter request body (press Enter twice to finish):\n");
    
    char line[MAX_BODY_LEN];
    char temp_body[MAX_BODY_LEN] = "";
    
    while (true) {
        printf("> ");
        fgets(line, MAX_BODY_LEN, stdin);

        if (has_fgets_overflown(line, MAX_BODY_LEN, "Body")) {
            printf("Body has not been changed.\n");
            return;
        } else if (line[0] == '\n') {
            break;
        } else if (strlen(temp_body) + strlen(line) >= MAX_BODY_LEN) {
            printf("Error: Body too long! Maximum length is %d characters.\n", MAX_BODY_LEN - 1);
            return;
        }

        if (strlen(temp_body) > 0) {
            strcat_s(temp_body, MAX_BODY_LEN, "\n");
        }
        line[strcspn(line, "\n")] = '\0';
        strcat_s(temp_body, MAX_BODY_LEN, line);
    }

    strcpy_s(request->body, MAX_BODY_LEN, temp_body);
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
        printf("Error: Not enough memory for response\n");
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
    char filename[MAX_PATH_LEN];
    time_t now = time(NULL);
    strftime(filename, sizeof(filename), "request_config_%Y%m%d_%H%M%S.txt", localtime(&now));

    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file for writing\n");
        return;
    }

    fprintf(file, "%s\n", request->method);
    fprintf(file, "%s\n", request->url);
    fprintf(file, "%d\n", request->header_count);
    for (int i = 0; i < request->header_count; i++) {
        fprintf(file, "%s\n", request->headers[i]);
    }
    fprintf(file, "%s\n", request->body);

    fclose(file);
    printf("Request configuration has been saved to %s\n", filename);
}

int load_method_from_file(FILE* file, char* temp_method) {
    if (fgets(temp_method, MAX_METHOD_LEN, file) == NULL) {
        printf("Error: Invalid file format (missing method)\n");
        return false;
    }
    temp_method[strcspn(temp_method, "\n")] = '\0';

    if (strcmp(temp_method, "GET") != 0 &&
        strcmp(temp_method, "POST") != 0 &&
        strcmp(temp_method, "PUT") != 0 &&
        strcmp(temp_method, "DELETE") != 0 &&
        strcmp(temp_method, "PATCH") != 0)
    {
        printf("Error: Invalid method in configuration file.\n");
        return false;
    }

    return true;
}

int load_url_from_file(FILE* file, char* temp_url) {
    fgets(temp_url, MAX_URL_LEN, file);
    if (has_fgets_overflown_file(temp_url, MAX_URL_LEN, "URL", file)) {
        return false;
    }
    temp_url[strcspn(temp_url, "\n")] = '\0';

    return true;
}

int load_header_count_from_file(FILE* file, int* temp_header_count) {
    int result = fscanf(file, "%d", temp_header_count);
    if (result != 1) {
        printf("Error: Invalid file format (missing or invalid header count)\n");
        return false;
    }
    if (*temp_header_count < 0 || *temp_header_count > MAX_HEADERS) {
        printf("Error: Header count is out of valid range (0-%d).\n", MAX_HEADERS);
        return false;
    }

    clear_input_buffer_file(file);
    return true;
}

int load_headers_from_file(FILE* file, char temp_headers[MAX_HEADERS][MAX_HEADER_LEN], int header_count) {
    char buffer[MAX_HEADER_LEN];
    
    for (int i = 0; i < header_count; i++) {
        if (fgets(buffer, MAX_HEADER_LEN, file) == NULL) {
            printf("Error: Invalid file format (missing header %d)\n", i + 1);
            return false;
        }
        if (has_fgets_overflown_file(buffer, MAX_HEADER_LEN, "Header", file)) {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy_s(temp_headers[i], MAX_HEADER_LEN, buffer);
    }

    return true;
}

int load_body_from_file(FILE* file, char* temp_body) {
    temp_body[0] = '\0';
    char line[MAX_BODY_LEN];
    
    while (fgets(line, MAX_BODY_LEN, file) != NULL) {
        if (has_fgets_overflown_file(line, MAX_BODY_LEN, "Body", file)) {
            return false;
        } else if (strlen(temp_body) + strlen(line) >= MAX_BODY_LEN) {
            printf("Error: Body too long! Maximum length is %d characters.\n", MAX_BODY_LEN - 1);
            return false;
        }
        
        if (strlen(temp_body) > 0) {
            strcat_s(temp_body, MAX_BODY_LEN, "\n");
        }
        line[strcspn(line, "\n")] = '\0';
        strcat_s(temp_body, MAX_BODY_LEN, line);
    }

    return true;
}

void load_request(struct APIRequest* request) {
    printf("\nEnter request configuration filepath (leave empty to cancel): ");
    char path[MAX_PATH_LEN];
    fgets(path, MAX_PATH_LEN, stdin);

    if (has_fgets_overflown(path, MAX_PATH_LEN, "Path")) {
        printf("Loading request configuration cancelled.\n");
        return;
    } else if (path[0] == '\n') {
        printf("Cancelled.\n");
        return;
    }

    path[strcspn(path, "\n")] = '\0';

    FILE* file = fopen(path, "r");
    if (!file) {
        printf("Error: Could not open file for reading\n");
        return;
    }

    struct APIRequest temp_request = {0};

    if (!load_method_from_file(file, temp_request.method) ||
        !load_url_from_file(file, temp_request.url) ||
        !load_header_count_from_file(file, &temp_request.header_count) || 
        !load_headers_from_file(file, temp_request.headers, temp_request.header_count) ||
        !load_body_from_file(file, temp_request.body))
    {
        printf("Loading request configuration cancelled.\n");
        fclose(file);
        return;
    }

    strcpy_s(request->method, MAX_METHOD_LEN, temp_request.method);
    strcpy_s(request->url, MAX_URL_LEN, temp_request.url);
    request->header_count = temp_request.header_count;
    for (int i = 0; i < temp_request.header_count; i++) {
        strcpy_s(request->headers[i], MAX_HEADER_LEN, temp_request.headers[i]);
    }
    strcpy_s(request->body, MAX_BODY_LEN, temp_request.body);

    fclose(file);
    printf("Request configuration loaded successfully from %s\n", path);
    display_request(request);
}

int main() {
    struct APIRequest request = {0};
    strcpy_s(request.method, MAX_METHOD_LEN, "GET");
    printf("Welcome to REST API Tester\n");

    int choice;
    int result;
    while (true) {
        display_main_menu();
        result = scanf("%d", &choice);
        
        clear_input_buffer();
        
        if (result != 1) {
            printf("Error: Invalid choice. Please try again.\n");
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
                return 0;
            default:
                printf("Error: Invalid choice. Please try again.\n");
        }
    }
    return 0;
}