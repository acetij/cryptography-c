/*main.c*/

#include <stdio.h>
#include <gmp.h>
#include "dh.h"

int main(){
	printf("=== Diffie-Hellman Demo ===\n\n");

	init_dh_params();

	//Get DH parameters
	mpz_t generator, public_prime;
	mpz_init(generator);
	mpz_init(public_prime);
	dh_get_generator(generator);
	dh_get_prime(public_prime);


	//Alice's keys
	mpz_t alice_private, alice_public;
	mpz_init(alice_private);
	mpz_init(alice_public);
	generate_private_key(alice_private, public_prime);
	dh_compute_public_key(alice_public, generator, alice_private, public_prime);
	printf("Alice's public key: ");
	gmp_printf("%Zd\n", alice_public);

	//Bob's keys
	mpz_t bob_private, bob_public;
	mpz_init(bob_private);
	mpz_init(bob_public);
	generate_private_key(bob_private, public_prime);
	dh_compute_public_key(bob_public, generator, bob_private, public_prime);
	printf("Bob's public key: ");
	gmp_printf("%Zd\n", bob_public);

	//Compute shared secrets
	mpz_t alice_shared, bob_shared;
	mpz_init(alice_shared);
	mpz_init(bob_shared);
	dh_compute_shared_secret(alice_shared, bob_public, alice_private, public_prime);
	dh_compute_shared_secret(bob_shared, alice_public, bob_private, public_prime);

	//Verify match?
	if(mpz_cmp(alice_shared, bob_shared) == 0){
		printf("Success! Shared secrets match.\n");
	}

	//Derive AES Keys
	unsigned char alice_key[32], bob_key[32];
	derive_key_from_dh(alice_key, alice_shared);
	derive_key_from_dh(bob_key, bob_shared);

	printf("Alice's AES key: ");
	for(size_t i = 0; i < 32; i++) printf("%02x", alice_key[i]);
	printf("\n");

	printf("Bob's AES key: ");
	for(size_t i = 0; i < 32; i++) printf("%02x", bob_key[i]);
	printf("\n");

	//cleanup
	mpz_clear(alice_private);
	mpz_clear(alice_public);
	mpz_clear(bob_private);
	mpz_clear(bob_public);
	mpz_clear(alice_shared);
	mpz_clear(bob_shared);
	mpz_clear(generator);
	mpz_clear(public_prime);

	cleanup_dh_params();
	return 0;
}

