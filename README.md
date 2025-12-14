# Cryptography Library in C

Implementation of classic cryptographic algorithms using GMP and OpenSSL.
**⚠️ Educational Project Notice**

This is a educational implementation of cryptographic algorithms for learning purposes. **This library is NOT intended for production use.** It has not been audited for security vulnerabilities and uses simplified parameters for demonstration.

For production cryptography, use established libraries like OpenSSL, libsodium, or similar audited implementations.


## Features

- **Diffie-Hellman Key Exchange** - Secure key agreement protocol using RFC 3526 Group 14 (2048-bit prime)
- **RSA Encryption** - Public-key encryption and decryption
- **ElGamal Encryption** - Probabilistic public-key encryption scheme
- **Key Derivation** - SHA-256 based key derivation for symmetric encryption

## Building

### Prerequisites
- GCC compiler
- GMP (GNU Multiple Precision Arithmetic Library)
- OpenSSL

### Compilation
```bash
make all
```

## Running Demos
```bash
./dh_demo       # Diffie-Hellman key exchange
./rsa_demo      # RSA encrypt/decrypt
./elgamal_demo  # ElGamal encrypt/decrypt
```

## Implementation Details

### Diffie-Hellman
- Uses RFC 3526 Group 14 standard prime (2048-bit)
- Generator g = 2
- Random private key generation using GMP secure PRNG
- SHA-256 key derivation for AES-256 keys

### RSA
- Modular exponentiation for encryption/decryption
- Private exponent computed using modular inverse

### ElGamal
- Probabilistic encryption with random ephemeral keys
- Each encryption uses fresh randomness for security
- Based on discrete logarithm problem

## Mathematical Background

**Diffie-Hellman:** Based on the difficulty of the discrete logarithm problem. Given g^x mod p, computing x is computationally infeasible for large primes.

**RSA:** Security relies on the hardness of integer factorization. Given n = pq, finding prime factors p and q is computationally difficult for large n.

**ElGamal:** Based on the Decisional Diffie-Hellman assumption. Uses ephemeral keys to provide probabilistic encryption.

## Project Structure
```
.
├── README.md
├── Makefile
├── dh.h / dh.c           # Diffie-Hellman implementation
├── rsa.h / rsa.c         # RSA implementation  
├── elgamal.h / elgamal.c # ElGamal implementation
├── dh_main.c             # DH demo
├── rsa_main.c            # RSA demo
└── elgamal_main.c        # ElGamal demo
```

## Verification

All demos include verification that decryption correctly recovers the original message:
- DH: Verifies both parties derive identical shared secrets
- RSA: Verifies decrypt(encrypt(m)) = m
- ElGamal: Demonstrates multiple encryptions with different ephemeral keys

## Author

Johnny K. Aceti

## License


MIT License
