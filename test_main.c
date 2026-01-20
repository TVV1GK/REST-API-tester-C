#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "file_io.h"
#include "main.h"

#define INITIAL_HEADER_CAPACITY 4

int tests_passed = 0;
int tests_failed = 0;

#define TEST_START(name) printf("\nRunning test: %s\n", name)
#define TEST_PASS(name) { printf("PASSED: %s\n", name); tests_passed++; }
#define TEST_FAIL(name, reason) { printf("FAILED: %s - %s\n", name, reason); tests_failed++; }
#define ASSERT_TRUE(condition, message) if (!(condition)) { TEST_FAIL(__func__, message); return; }
#define ASSERT_FALSE(condition, message) if (condition) { TEST_FAIL(__func__, message); return; }
#define ASSERT_EQUAL(a, b, message) if ((a) != (b)) { TEST_FAIL(__func__, message); return; }
#define ASSERT_STR_EQUAL(a, b, message) if (strcmp(a, b) != 0) { TEST_FAIL(__func__, message); return; }
#define ASSERT_NOT_NULL(ptr, message) if ((ptr) == NULL) { TEST_FAIL(__func__, message); return; }
#define ASSERT_NULL(ptr, message) if ((ptr) != NULL) { TEST_FAIL(__func__, message); return; }

void test_string_duplicate_normal() {
    TEST_START("string_duplicate with normal string");
    
    const char* original = "Hello, World!";
    char* duplicate = string_duplicate(original);
    
    ASSERT_NOT_NULL(duplicate, "Duplicate should not be NULL");
    ASSERT_STR_EQUAL(duplicate, original, "Duplicate should match original");
    ASSERT_TRUE(duplicate != original, "Duplicate should be a different memory address");
    
    duplicate[0] = 'h';
    ASSERT_TRUE(original[0] == 'H', "Original should be unchanged");
    
    free(duplicate);
    TEST_PASS(__func__);
}

void test_string_duplicate_empty() {
    TEST_START("string_duplicate with empty string");
    
    const char* original = "";
    char* duplicate = string_duplicate(original);
    
    ASSERT_NOT_NULL(duplicate, "Duplicate should not be NULL for empty string");
    ASSERT_EQUAL(strlen(duplicate), 0, "Duplicate should have length 0");
    ASSERT_STR_EQUAL(duplicate, "", "Duplicate should be empty string");
    
    free(duplicate);
    TEST_PASS(__func__);
}

void test_string_duplicate_null() {
    TEST_START("string_duplicate with NULL");
    
    char* duplicate = string_duplicate(NULL);
    
    ASSERT_NULL(duplicate, "Duplicate should be NULL when input is NULL");
    
    TEST_PASS(__func__);
}

void test_init_request() {
    TEST_START("init_request initialization");
    
    struct APIRequest request;
    init_request(&request);
    
    ASSERT_NOT_NULL(request.method, "Method should not be NULL");
    ASSERT_STR_EQUAL(request.method, "GET", "Default method should be GET");
    
    ASSERT_NOT_NULL(request.url, "URL should not be NULL");
    ASSERT_STR_EQUAL(request.url, "", "Default URL should be empty");
    
    ASSERT_NOT_NULL(request.headers, "Headers array should not be NULL");
    ASSERT_EQUAL(request.header_count, 0, "Header count should be 0");
    ASSERT_EQUAL(request.header_capacity, INITIAL_HEADER_CAPACITY, "Header capacity should be INITIAL_HEADER_CAPACITY");
    
    ASSERT_NOT_NULL(request.body, "Body should not be NULL");
    ASSERT_STR_EQUAL(request.body, "", "Default body should be empty");
    
    free_request(&request);
    TEST_PASS(__func__);
}

int main() {
    printf("=== Unit Tests for REST API Tester ===\n");
    
    test_string_duplicate_normal();
    test_string_duplicate_empty();
    test_string_duplicate_null();
    test_init_request();
    
    printf("\n=================================\n");
    printf("Test Summary\n\n");
    printf("Tests Passed: %d\n", tests_passed);
    printf("Tests Failed: %d\n", tests_failed);
    printf("Total Tests:  %d\n", tests_passed + tests_failed);
    
    if (tests_failed == 0) {
        printf("\nAll tests passed!\n");
    } else {
        printf("\nSome tests failed.\n");
    }

    return 0;
}
