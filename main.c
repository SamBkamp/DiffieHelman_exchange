#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <math.h>

#define RANDOM_PRIME 6961ul
#define RANDOM_GENERATOR 1771823ul

typedef struct {
  uint64_t private;
  uint64_t key;
  uint64_t n;
  uint64_t g;
}key_struct;

uint64_t modpow(uint64_t base, uint64_t exp, uint64_t mod);

int main(int argc, char* argv[]){
  uint64_t random_buffer = 0; //functions as the "network connection"

  key_struct alice = {0};
  alice.n = RANDOM_PRIME;
  alice.g = RANDOM_GENERATOR;

  key_struct bob = {0};
  bob.n = RANDOM_PRIME;
  bob.g = RANDOM_GENERATOR;

  //generating random privates
  int urandom_fd = open("/dev/urandom", O_RDONLY);
  if(urandom_fd < 0){
    perror("Can't open dev urandom");
  }

  if(read(urandom_fd, &alice.private, sizeof(alice.private)) < 0
     || read(urandom_fd, &bob.private, sizeof(bob.private)) < 0)
    perror("can't get random numbers");

  //generates g^a mod n
  alice.key = modpow(alice.g, alice.private, alice.n) % alice.n;
  random_buffer = alice.key;
  printf("alice g^a mod n: %p\n", random_buffer);


  //bob sends back g^b mod n
  bob.key = random_buffer;
  random_buffer = modpow(bob.g, bob.private, bob.n) % bob.n;
  printf("bob g^b mod n: %p\n", random_buffer);

  //rebuild private keys
  bob.key = modpow(bob.key, bob.private, bob.n) % bob.n;
  alice.key = modpow(random_buffer, alice.private, alice.n) % alice.n;

  printf("-----------handshake done---------\n");
  printf("alice key: %p\n", alice.key);
  printf("bob key: %p\n", bob.key);

}

uint64_t modpow(uint64_t base, uint64_t exp, uint64_t mod) {
  if (mod == 1) return 0;
  uint64_t result = 1;
  base %= mod; //prevent overflow
  while (exp > 0) {
    if (exp & 1) //if even
      result = (result * base) % mod;
    base = (base * base) % mod;
    exp >>= 1;
  }
  return result;
}
