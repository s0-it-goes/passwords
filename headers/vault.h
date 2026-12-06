typedef struct 
{ 
    char service[64]; 
    char login[64]; 
    char password[64]; 
} Entry;

int  vault_load(const char *master, Entry *arr, int max);

int  vault_save(const char *master, const Entry *arr, int n);