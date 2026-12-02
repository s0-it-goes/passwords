void caesar_encrypt(char *s, int shift);
void caesar_decrypt(char *s, int shift);
void xor_crypt(char *s, const char *key);   // шифрует и расшифровывает одинаково
int  derive_shift(const char *master);      // сдвиг из мастер-пароля