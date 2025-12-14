/*elgamal.c 
 *By: Johnny Aceti
 *11/21/25*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <gmp.h>

static mpz_t generator;
static mpz_t public_prime;

void init_elgamal_params(){
	mpz_init(generator);
	mpz_init(public_prime);

	mpz_set_ui(generator, 2);
	//mpz_set_ui(public_prime, 467);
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

void cleanup_elgamal_params(){
	mpz_clear(generator);
	mpz_clear(public_prime);
}

void elgamal_generate_private_key(mpz_t private_key, const mpz_t public_prime){
	gmp_randstate_t state;
	gmp_randinit_default(state);
	gmp_randseed_ui(state, time(NULL) + rand());

	mpz_urandomm(private_key, state, public_prime);
	
	gmp_randclear(state);
}


static void generate_ephemeral_key(mpz_t ephemeral_key, const mpz_t public_prime){
	gmp_randstate_t state;
	gmp_randinit_default(state);
	gmp_randseed_ui(state, time(NULL) + rand());

	mpz_urandomm(ephemeral_key, state, public_prime);


	gmp_randclear(state);
}


void elgamal_compute_public_key(mpz_t public_key,
		const mpz_t generator,
		const mpz_t private_key,
		const mpz_t public_prime){
	mpz_powm(public_key, generator, private_key, public_prime);
}

void elgamal_encrypt_message(mpz_t cipher_text_one, mpz_t cipher_text_two,
		const mpz_t message, const mpz_t public_key){

	//create the ephmeral key var
	mpz_t ephemeral_key;
	mpz_init(ephemeral_key);

	//gen random ek for this encryption
	generate_ephemeral_key(ephemeral_key, public_prime);
	
	//c1 = g^k (mod p)
	mpz_powm(cipher_text_one, generator, ephemeral_key, public_prime);

	//c2 = m * (public_key)^k (mod p)
	mpz_t temp;
	mpz_init(temp);
	mpz_powm(temp, public_key, ephemeral_key, public_prime);
	mpz_mul(cipher_text_two, message, temp);
	mpz_mod(cipher_text_two, cipher_text_two, public_prime);

	mpz_clear(temp);
	mpz_clear(ephemeral_key);
}


void elgamal_decrypt_message(mpz_t message, const mpz_t cipher_text_one,
		const mpz_t cipher_text_two, const mpz_t private_key){
	
	mpz_t temp, temp_inverse;
	mpz_init(temp);
	mpz_init(temp_inverse);

	//tmp = c_1^a (mod p)
	mpz_powm(temp, cipher_text_one, private_key, public_prime);

	//compute (c_1)^a)^(-1)
	mpz_invert(temp_inverse, temp, public_prime);
	mpz_mul(message, cipher_text_two, temp_inverse);
	mpz_mod(message, message, public_prime);

	mpz_clear(temp);
	mpz_clear(temp_inverse);
}

void elgamal_get_generator(mpz_t g){
	mpz_set(g, generator);
}

void elgamal_get_prime(mpz_t p){
	mpz_set(p, public_prime);
}




