
#ifndef AES_H
#define AES_H

#include <openssl/evp.h>

void aes_256_encrypt(unsigned char *ciphertext,
		const unsigned char *plaintext,
		size_t plaintext_len,
		const unsigned char *key);

void aes_256_decrypt(unsigned char *plaintext,
		const unsigned char *ciphertext,
		size_t ciphertext_len,
		const unsigned char *key);

#endif
