#include <stdio.h>

struct APIRequest {
    char* method;
    char* url;
    char** headers;
    int header_count;
    int header_capacity;
    char* body;
};

/**
 * Save the API request configuration to a binary file.
 * The filename is automatically generated with timestamp.
 * 
 * @param request Pointer to the APIRequest structure to save
 * @return 1 on success, 0 on failure
 */
int save_request_to_file(struct APIRequest* request);

/**
 * Load an API request configuration from a binary file.
 * 
 * @param request Pointer to the APIRequest structure to populate
 * @return 1 on success, 0 on failure
 */
int load_request_from_file(struct APIRequest* request);
