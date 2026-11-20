#include <stdint.h>
#include <immintrin.h>

//Suma de enteros de 128 bits

unsigned char add128(const uint64_t a[2], const uint64_t b[2], uint64_t r[2]) {
    unsigned long long lo, hi;
    unsigned char c = _addcarry_u64(0, a[0], b[0], &lo);
    c = _addcarry_u64(c, a[1], b[1], &hi);
    r[0] = lo;
    r[1] = hi;
    return c;
}

// Resta de enteros de 128 bits
unsigned char sub128(const uint64_t a[2], const uint64_t b[2], uint64_t r[2]){
    unsigned long long lo, hi;
    unsigned char bw = _subborrow_u64(0, a[0], b[0], &lo);
    bw = _subborrow_u64(bw, a[1], b[1], &hi);
    r[0] = lo;
    r[1] = hi;
    return bw;
}

// Multiplicación de enteros de 128 bits
void mul128(const uint64_t a[2], const uint64_t b[2], uint64_t r[4]){
    unsigned long long h1, h2, h3, h4;
    unsigned long long l1 = _mulx_u64(a[0], b[0], &h1);
    unsigned long long l2 = _mulx_u64(a[0], b[1], &h2);
    unsigned long long l3 = _mulx_u64(a[1], b[0], &h3);
    unsigned long long l4 = _mulx_u64(a[1], b[1], &h4);

    unsigned long long col;
    unsigned char k1, k2, k3;

    r[0]= l1;

    k1 = _addcarry_u64(0, l2, l3, &col);
    k2 = _addcarry_u64(0, col, h1, &col);
    r[1] = col;
    unsigned long long carry1 = (unsigned long long)k1+k2;

    k1 = _addcarry_u64(0, h2, h3, &col);
    k2 = _addcarry_u64(0, col, l4, &col);
    k3 = _addcarry_u64(0, col, carry1, &col);
    r[2] = col;
    unsigned long long carry2 = (unsigned long long)k1+k2+k3;

    r[3] = h4 + carry2;
}
