#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define false 0
#define true 1

#define MAX_METHOD_LEN 10
#define MAX_URL_LEN 512
#define MAX_HEADERS 15
#define MAX_HEADER_LEN 1024
#define MAX_BODY_LEN 2048

struct APIRequest {
    char method[MAX_METHOD_LEN];
    char url[MAX_URL_LEN];
    char headers[MAX_HEADERS][MAX_HEADER_LEN];
    int header_count;
    char body[MAX_BODY_LEN];
};

void display_main_menu() {
    printf("\n=== REST API Tester ===\n");
    printf("1. Change Method\n");
    printf("2. Change URL\n");
    printf("3. Manage Headers\n");
    printf("4. Change Body\n");
    printf("5. View Current Request\n");
    printf("6. Send Request\n");
    printf("7. Exit\n");
    printf("Select an option (1-7): ");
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

void clear_input_buffer() {
    int c;
    do {
        c = getchar();
    }
    while (c != '\n' && c != '\0');
}

int has_fgets_overflown(char* buffer, int max_len, const char* name) {
    if (buffer[strcspn(buffer, "\n")] == '\0') {
        int c = getchar();
        if (c != '\n' && c != '\0') {
            clear_input_buffer();
            printf("%s too long! Maximum length is %d characters.\n", name, max_len - 1);
            return true;
        }
    }
    return false;
}

void change_method(struct APIRequest* request) {
    display_method_menu();

    int choice;
    int result = scanf("%d", &choice);

    clear_input_buffer();

    if (result != 1) {
        printf("Invalid choice. Method has not been changed.\n");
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
            printf("Invalid choice. Method has not been changed.\n");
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
        printf("Maximum headers reached! (%d)\n", MAX_HEADERS);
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
        printf("Invalid choice. No header deleted.\n");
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
            printf("Invalid choice.\n");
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
                printf("Invalid choice.\n");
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
            printf("Body too long! Maximum length is %d characters.\n", MAX_BODY_LEN - 1);
            return;
        }

        if (strlen(temp_body) > 0) {
            strcat_s(temp_body, MAX_BODY_LEN, "\n");
        }
        line[strcspn(line, "\n")] = '\0';
        strcat_s(temp_body, MAX_BODY_LEN, line);
    }

    strcpy_s(request->body, MAX_BODY_LEN, temp_body);
    printf("\nBody set to:\n%s", request->body);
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

void send_request() { }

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
            printf("Invalid choice. Please try again.\n");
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
                send_request();
                break;
            case 7:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}