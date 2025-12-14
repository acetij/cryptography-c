/*Diffie-Hellman 
 * Johnny K. Aceti
 * 10/18/2025**/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <gmp.h>
#include <openssl/sha.h>

//global params
static mpz_t generator;
static mpz_t public_prime;


//Function definitions
void init_dh_params(){
	mpz_init(generator);
	mpz_init(public_prime);

	//Standard generator
	mpz_set_ui(generator, 2);

	//RFC 3526 Group 14 - 2048-bit public prime
	mpz_set_str(public_prime,
		"FFFFFFFFFFFFFFFFC90FDAA22168C234C4C6628B80DC1CD1"
		"29024E088A67CC74020BBEA63B139B22514A08798E3404DD"
		"EF9519B3CD3A431B302B0A6DF25F14374FE1356D6D51C245"
		"E485B576625E7EC6F44C42E9A637ED6B0BFF5CB6F406B7ED"
		"EE386BFB5A899FA5AE9F24117C4B1FE649286651ECE45B3D"
		"C2007CB8A163BF0598DA48361C55D39A69163FA8FD24CF5F"
		"83655D23DCA3AD961C62F356208552BB9ED529077096966D"
		"670C354E4ABC9804F1746C08CA18217C32905E462E36CE3B"
		"E39E772C180E86039B2783A2EC07A28FB5C55DF06F4C52C9"
		"DE2BCBF6955817183995497CEA956AE515D2261898FA0510"
		"15728E5A8AACAA68FFFFFFFFFFFFFFFF",16);
	
}

void cleanup_dh_params(){
	mpz_clear(generator);
	mpz_clear(public_prime);
}

void generate_private_key(mpz_t private_key, const mpz_t public_prime){
	gmp_randstate_t state;
	gmp_randinit_default(state);
	gmp_randseed_ui(state, time(NULL) + rand());
	mpz_urandomm(private_key, state, public_prime);
	gmp_randclear(state);
}


void dh_compute_public_key(mpz_t public_key,
		const mpz_t generator,
		const mpz_t private_key,
		const mpz_t public_prime){
	mpz_powm(public_key, generator, private_key, public_prime);
}

void dh_compute_shared_secret(mpz_t shared_secret,
		const mpz_t other_public_key,
		const mpz_t other_private_key,
		const mpz_t public_prime){
	mpz_powm(shared_secret, other_public_key, other_private_key, public_prime);

}


void derive_key_from_dh(unsigned char aes_key[32], const mpz_t shared_secret){
	size_t byte_count;

	unsigned char *secret_bytes = mpz_export(NULL, &byte_count, 1, 1,
			0, 0 , shared_secret);

	SHA256(secret_bytes, byte_count, aes_key);

	free(secret_bytes);
}


//Accessor functions for params
void dh_get_generator(mpz_t g){
	mpz_set(g, generator);
}

void dh_get_prime(mpz_t p){
	mpz_set(p, public_prime);

}

