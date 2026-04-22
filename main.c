#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>

#define MAX_PRIMES 50000000

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef struct Primes_s {
    u32 primes[MAX_PRIMES];
    size_t size;
} primes_t;

primes_t all_primes;

bool isOdd(u32 num);

bool isSquare(u32 num);

void initPrimes(primes_t *primes);

void initPrimeStruct(void);

void addPrime(u32 num, primes_t *primes);

bool testPrime(const u32 num, primes_t const *primes);

void printPrimes(primes_t const *primes, size_t num);

void genPrimes(const size_t ceiling);

int
main(int argument_count, char** argument_vector) {
    genPrimes(MAX_PRIMES);
    return 0;
}

void
genPrimes(const size_t ceiling) {
    //primes_t primes;
    for(u32 i = 0; i < MAX_PRIMES; ++i) {
        all_primes.primes[i] = 0;
    }
    initPrimes(&all_primes);
    u32 test_num = 5;
    while(ceiling > all_primes.size) {
        if(true == testPrime(test_num, &all_primes)) {
            addPrime(test_num, &all_primes);
        }
        test_num += 2;
    }

    printPrimes(&all_primes, 50);
    
    (void) printf("Biggest prime generated: ");
    u32 size_of_prime = printf("%" PRIu32"", all_primes.primes[all_primes.size - 1]);
    (void) printf("\n\t%ld primes generated.  Largest prime has %" PRIu32 " digits.\n", all_primes.size, size_of_prime);
}


inline bool 
isOdd(const u32 num) {
    return (num & 1);
}

inline bool 
isSquare(const u32 num) {
    const u32 floor_sqrt = (u64) sqrt((double) num);
    return (floor_sqrt * floor_sqrt == num);
}


inline void
initPrimes(primes_t *primes) {
    primes->size = 2;
    primes->primes[0] = 2;
    primes->primes[1] = 3;
}

inline void 
addPrime(u32 num, primes_t *primes) {
    primes->primes[primes->size] = num;
    ++primes->size;
}


bool
testPrime(const u32 num, primes_t const *primes) {
    /* if(isSquare(num)) {
        return false;
    } */
    const u32 ceiling = (u32) sqrt((double) num);
    size_t index = 1;
    while(ceiling >= primes->primes[index] && primes->size >= index) {
        if(0 == num % primes->primes[index]) {
            return false;
        }
        ++index;
    }
    return true;
}

void printPrimes(primes_t const *primes, size_t num) {
    for(size_t i = 0; i < num; ++i) {
        (void) printf("%" PRIu32 "\t", primes->primes[i]);
    }
    (void) printf("\n");
}