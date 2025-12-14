/*RSA (toy GMP/OpenSSL)
 * Johnny K. Aceti 
 * 11/27/2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <gmp.h>

static mpz_t first_secret_prime;
static mpz_t second_secret_prime;
static mpz_t public_modulus;
static mpz_t public_exponent;
static mpz_t private_exponent;

void rsa_init_params(){
	mpz_init(first_secret_prime);
	mpz_init(second_secret_prime);
	mpz_init(public_modulus);
	mpz_init(public_exponent);
	mpz_init(private_exponent);

	//user larger primes for demo (still toy vals)
	mpz_set_ui(first_secret_prime, 61);
	mpz_set_ui(second_secret_prime, 53);
	mpz_set_ui(public_exponent, 17);
}

void rsa_cleanup_params(){
	mpz_clear(first_secret_prime);
	mpz_clear(second_secret_prime);
	mpz_clear(public_modulus);
	mpz_clear(public_exponent);
	mpz_clear(private_exponent);
}

void rsa_generate_keypair(){
	//compute n = p*q
	mpz_mul(public_modulus, first_secret_prime, second_secret_prime);

	//compute Euler_phi(n) = (p-1)(q-1)
	mpz_t euler_phi, p_minus_1, q_minus_1;
	mpz_init(euler_phi);
	mpz_init(p_minus_1);
	mpz_init(q_minus_1);

	mpz_sub_ui(p_minus_1, first_secret_prime, 1);
	mpz_sub_ui(q_minus_1, second_secret_prime, 1);
	mpz_mul(euler_phi, p_minus_1, q_minus_1);

	//compute d = e^(-1) (mod euler_phi(n))
	mpz_invert(private_exponent, public_exponent, euler_phi);

	mpz_clear(euler_phi);
	mpz_clear(p_minus_1);
	mpz_clear(q_minus_1);
}

void rsa_encrypt(mpz_t ciphertext, const mpz_t message){
	mpz_powm(ciphertext, message, public_exponent, public_modulus);
}

void rsa_decrypt(mpz_t plaintext, const mpz_t ciphertext){
	mpz_powm(plaintext, ciphertext, private_exponent, public_modulus);
}

//helpers

void rsa_get_modulus(mpz_t n){
	mpz_set(n, public_modulus);
}

void rsa_get_public_exponent(mpz_t e){
	mpz_set(e, public_exponent);
}



