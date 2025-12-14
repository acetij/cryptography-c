/*AES Wrapper 
 * Johnny K. Aceti
 * 11/27/2025
 */

#include "aes.h"
#include <string.h>

void aes_256_encrypt(unsigned char *chipertext,
		const unsigned char *plaintext,
		size_t plaintext_len,
		const unsigned char *key){
	EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
	int len;

	//Initalize encryption
	EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, NULL);

	//Encrypt
	EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len);

	//Finalize
	int ciphertext_len = len;
	EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);
	ciphertext_len += len;

	EVP_CIPHER_CTX_free(ctx);
}

void aes_256_decrypt(unsigned char *plaintext,
		const unsigned char *ciphertext,
		size_t ciphertext_len,
		const unsigned char *key){
	EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
	int len;

	//Initalize decryption
	EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, NULL);

	//Decrypt
	EVP_decryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len);

	//Finalize
	int plaintext_len = len;
	EVP_DecryptFinal_ex(ctx, plaintext + len, &len);
	plaintext_len += len;

	EVP_CIPHER_CTX_free(ctx);
}

