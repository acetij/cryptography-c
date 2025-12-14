/*elgamal_main.c*/

#include <stdio.h>
#include <gmp.h>
#include "elgamal.h"

int main(void){
	printf("### Elgamal Encryption Demo ###\n\n");

	//Initalize Elgamal params	
	init_elgamal_params();

	//Get params
	mpz_t public_generator, public_prime;
	mpz_init(public_generator);
	mpz_init(public_prime);
	elgamal_get_generator(public_generator);
	elgamal_get_prime(public_prime);


	printf("ElGamal parameters:\n");
	gmp_printf(" Public Generator g = %Zd\n", public_generator);
	gmp_printf(" Public Prime p = %Zd\n\n", public_prime);

	//Alice generates her keys
	mpz_t alice_private_key, alice_public_key;
	mpz_init(alice_private_key);
	mpz_init(alice_public_key);

	printf("Generating Alice's keypair...\n");
	elgamal_generate_private_key(alice_private_key, public_prime);
	elgamal_compute_public_key(alice_public_key, public_generator,
			alice_private_key, public_prime);

	printf("Alice's public key: ");
	gmp_printf("%Zd\n\n", alice_public_key);

	//Message to encrypt
	mpz_t message;
	mpz_init(message);
	mpz_set_ui(message, 123);//this is a test message
	
	printf("Original message: ");
	gmp_printf("%Zd\n\n", message);

	//Bob encrypts message for Alice
	mpz_t c1, c2;
	mpz_init(c1);
	mpz_init(c2);

	printf("Bob encrypts message for Alice...\n");
	elgamal_encrypt_message(c1, c2, message, alice_public_key);

	printf("Ciphertext:\n");
	gmp_printf(" c1 = %Zd\n", c1);
	gmp_printf(" c2 = %Zd\n\n", c2);

	//Alice decrypts 
	mpz_t decrypted; 
	mpz_init(decrypted);

	printf("Alice decrypts message...\n");
	elgamal_decrypt_message(decrypted, c1, c2, alice_private_key);

	printf("Decrypted message: ");
	gmp_printf("%Zd\n\n", decrypted);

	//verify if scucess
	if (mpz_cmp(message, decrypted) == 0){
		printf("SUCCESS: Decryption matches original message!\n");
	} else {
		printf("FAILURE: Decryption does NOT match original message!\n");
	}

	//Test with second message to show different ephemeral keys
	printf("\n--- Testing with second message ---\n");
	mpz_t message2, c1_2, c2_2, decrypted2;
	mpz_init_set_ui(message2, 456);
	mpz_init(c1_2);
	mpz_init(c2_2);
	mpz_init(decrypted2);

	printf("Original message2: ");
	gmp_printf("%Zd\n", message2);

	elgamal_encrypt_message(c1_2, c2_2, message2, alice_public_key);
	printf("Ciphertext 2:\n");
	gmp_printf(" c1 = %Zd (different from first encryption!)\n", c1_2);
	gmp_printf(" c2 = %Zd\n", c2_2);

	elgamal_decrypt_message(decrypted2, c1_2, c2_2, alice_private_key);
	printf("Decrypted message2: ");
	gmp_printf("%Zd\n", decrypted2);

	if(mpz_cmp(message2, decrypted2) == 0){
		printf("SUCCESS: second decryption also matches!\n");
	}

	//clean up
	mpz_clear(public_generator);
	mpz_clear(public_prime);
	mpz_clear(alice_private_key);
	mpz_clear(alice_public_key);
	mpz_clear(message);
	mpz_clear(c1);
	mpz_clear(c2);
	mpz_clear(decrypted);
	mpz_clear(message2);
	mpz_clear(c1_2);
	mpz_clear(c2_2);
	mpz_clear(decrypted2);

	cleanup_elgamal_params();


	return 0;
}


