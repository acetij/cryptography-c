/*dh.h*/

#ifndef DH_H
#define DH_H

#include <gmp.h>

//Initalize dh params (we call this once at start).
void init_dh_params();

//Clean up (call at end)
void cleanup_dh_params();

//Generate random private key
void generate_private_key(mpz_t private_key,
		const mpz_t public_prime);

//Compute pubic key from private key
void dh_compute_public_key(mpz_t public_key,
		const mpz_t generator,
		const mpz_t private_key,
		const mpz_t public_prime);

//Compute shared secret
void dh_compute_shared_secret(mpz_t shared_secret,
			      const mpz_t other_public_key,
			      const mpz_t other_private_key,
			      const mpz_t public_prime);


//Derive AES key from shared secret
void derive_key_from_dh(unsigned char aes_key[32],
		const mpz_t shared_secret);

void dh_get_generator(mpz_t g);
void dh_get_prime(mpz_t p);

#endif
