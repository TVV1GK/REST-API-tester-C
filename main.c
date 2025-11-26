#include <stdio.h>

#define false 0
#define true 1

void display_menu() {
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

int main() {
    printf("Welcome to REST API Tester\n");

    int choice;
    while (true) {
        display_menu();
        scanf("%d", &choice);
        getchar();
    }
    return 0;
}