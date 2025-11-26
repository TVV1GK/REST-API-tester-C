#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define false 0
#define true 1

#define MAX_METHOD_LEN 10
#define MAX_URL_LEN 512
#define MAX_HEADERS 15
#define MAX_HEADER_LEN 512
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
    printf("\nEnter request URL: ");
    char temp_url[MAX_URL_LEN];
    fgets(temp_url, MAX_URL_LEN, stdin);

    if (has_fgets_overflown(temp_url, MAX_URL_LEN, "URL")) {
        printf("URL has not been changed.\n");
        return;
    }

    temp_url[strcspn(temp_url, "\n")] = 0;
    strcpy_s(request->url, MAX_URL_LEN, temp_url);
    printf("URL set to: %s\n", request->url);
}

void manage_headers() { }

void change_body() { }

void view_request() { }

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
                manage_headers();
                break;
            case 4:
                change_body();
                break;
            case 5:
                view_request();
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