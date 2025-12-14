/*rsa_main.c
 * By: Johnny K. Aceti
 * 11/27/2025
 */

#include <stdio.h>
#include <gmp.h>
#include "rsa.h"

int main(){
	printf("### RSA Encryption Demo ###\n\n");

	rsa_init_params();

	//gen keypair
	printf("Generating RSA keypair...\n");
	rsa_generate_keypair();

	//Get and display public key
	mpz_t public_modulus, public_exponent;
	mpz_init(public_modulus);
	mpz_init(public_exponent);
	rsa_get_modulus(public_modulus);
	rsa_get_public_exponent(public_exponent);

	printf("Public key (n, e):\n");
	gmp_printf(" n = %Zd\n", public_modulus);
	gmp_printf(" e = %Zd\n\n", public_exponent);

	//Messgae to encrypt
	mpz_t message;
	mpz_init(message);
	mpz_set_ui(message, 42); //test message
	
	printf("Original message: ");
	gmp_printf("%Zd\n\n", message);

	//Encrypt
	mpz_t ciphertext;
	mpz_init(ciphertext);
	rsa_encrypt(ciphertext, message);

	printf("Encrypted ciphertext: ");
	gmp_printf("%Zd\n\n", ciphertext);

	//Decrypt
	mpz_t decrypted;
	mpz_init(decrypted);
	rsa_decrypt(decrypted, ciphertext);

	printf("Decrypted message: ");
	gmp_printf("%Zd\n\n", decrypted);

	//Verify
	if(mpz_cmp(message, decrypted) == 0){
		printf("SUCCESS: Decryption matches original message!\n");
	} else {
		printf("FAILURE: Decryption does not match original!\n");
	}

	//cleanup
	mpz_clear(message);
	mpz_clear(ciphertext);
	mpz_clear(decrypted);
	mpz_clear(public_modulus);
	mpz_clear(public_exponent);

	rsa_cleanup_params();

	return 0;
}

