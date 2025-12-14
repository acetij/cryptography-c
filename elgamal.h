/*elgamal.h*/

#ifndef ELGAMAL_H
#define ELGAMAL_H

#include <gmp.h>

//Initalize elgamal params
void init_elgamal_params();

//Clean up params (called at the end)
void cleanup_elgamal_params();

void elgamal_generate_private_key(mpz_t private_key,
		const mpz_t public_prime);

void elgamal_compute_public_key(mpz_t public_key,
		const mpz_t generator,
		const mpz_t private_key,
		const mpz_t public_prime);

void elgamal_encrypt_message(mpz_t cipher_text_one, mpz_t cipher_text_two,
		const mpz_t message, const mpz_t public_key);

void elgamal_decrypt_message(mpz_t message, const mpz_t cipher_text_one,
		const mpz_t cipher_text_two, const mpz_t private_key);

void elgamal_get_generator(mpz_t g);
void elgamal_get_prime(mpz_t p);
#endif

