// Menu display functions
void display_main_menu(void);
void display_method_menu(void);
void display_header_menu(void);

// Error message functions
void printf_e_malloc_failed(void);
void printf_e_invalid_choice(void);
void printf_e_read_failed(void);

// String utility
char* string_duplicate(const char* str);

// Request management
void init_request(struct APIRequest* request);
void free_request(struct APIRequest* request);

// Input handling
int read_next_char(char* ch);
void clear_input_buffer(void);
char* read_line_dynamic(void);

// Request modification functions
void change_method(struct APIRequest* request);
void change_url(struct APIRequest* request);
void change_body(struct APIRequest* request);

// Header management
void add_header(struct APIRequest* request);
void display_headers(struct APIRequest* request);
void delete_header(struct APIRequest* request);
void delete_all_headers(struct APIRequest* request);
void manage_headers(struct APIRequest* request);

// Display
void display_request(struct APIRequest* request);

// Sending request
void send_request(struct APIRequest* request);

// File operations
void save_request(struct APIRequest* request);
void load_request(struct APIRequest* request);
