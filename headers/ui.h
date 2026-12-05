typedef struct { 
    char service[64]; 
    char login[64]; 
    char password[64]; 
} Entry;
void print_table(const Entry *arr, int n);  // пароли как ***
int  find_by_service(const Entry *arr, int n, const char *name);