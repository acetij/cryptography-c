
#ifndef RSA_H
#define RSA_H

#include <gmp.h>

void rsa_init_params();
void rsa_cleanup_params();

void rsa_generate_keypair();

void rsa_encrypt(mpz_t ciphertext, const mpz_t message);
void rsa_decrypt(mpz_t plaintext, const mpz_t ciphertext);

void rsa_get_modulus(mpz_t n);
void rsa_get_public_exponent(mpz_t e);

#endif
