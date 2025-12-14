CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LIBS = -lgmp -lssl -lcrypto

# Executables
DH_DEMO = dh_demo
RSA_DEMO = rsa_demo
ELGAMAL_DEMO = elgamal_demo

# Object files
DH_OBJ = dh.o dh_main.o
RSA_OBJ = rsa.o rsa_main.o
ELGAMAL_OBJ = elgamal.o elgamal_main.o

#Build all demos
all: $(DH_DEMO) $(RSA_DEMO) $(ELGAMAL_DEMO)

# DH demo
$(DH_DEMO): $(DH_OBJ)
	$(CC) -o $@ $^ $(LIBS)

# RSA demo
$(RSA_DEMO): $(RSA_OBJ)
	$(CC) -o $@ $^ $(LIBS)

# Elgamal demo
$(ELGAMAL_DEMO): $(ELGAMAL_OBJ)
	$(CC) -o $@ $^ $(LIBS)

# Object file rules
dh.o: dh.c dh.h
	$(CC) $(CFLAGS) -c dh.c

dh_main.o: dh_main.c dh.h
	$(CC) $(CFLAGS) -c dh_main.c

rsa.o: rsa.c rsa.h
	$(CC) $(CFLAGS) -c rsa.c

rsa_main.o: rsa_main.c rsa.h
	$(CC) $(CFLAGS) -c rsa_main.c

elgamal.o: elgamal.c elgamal.h
	$(CC) $(CFLAGS) -c elgamal.c

elgamal_main.o: elgamal_main.c elgamal.h
	$(CC) $(CFLAGS) -c elgamal_main.c

# Clean build files
clean:
	rm -f *.o $(DH_DEMO) $(RSA_DEMO) $(ELGAMAL_DEMO)
# Phony targets
.PHONY: all clean
