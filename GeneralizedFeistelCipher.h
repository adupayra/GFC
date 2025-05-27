#pragma once

#include "AES128SIMD.h"
#include <vector>

// To use AES round function instead of SplitMix
#define AES 0

/**
 * Class encapsulating the Generalized Feistel Cipher algorithme, described in Ciphers with Arbitrary Finite Domains, by John Black and Phillip Rogaway
 * This algorithm is usually used for Format Preserving Encryption, here, we use it in order to take advantage of very strong random functions (SplitMix or AES in this implementation)
 * to encipher a sequence of bits while preserving the format of this sequence (i.e. 3 bits are encoded in 3 bits)
 * Effectively, this algorithm produces a pseudo random permutation of an integer range, with the upperbound being a power of 2.
 * In our context, we our range will be [0, 2^n] with 2^n being the closest power of 2 above N.
*/
class GeneralizedFeistelCipher
{
public:
    GeneralizedFeistelCipher(uint64_t N);

    ~GeneralizedFeistelCipher();

    uint64_t GenerateRandom();

private:

    /** Based on S. Vigna SplitMix64, added a key xor for seeding */
    /**
     * @brief Applys SplitMix operation on x and xor the result with key
    */
    uint64_t SplitMix(uint64_t x, uint64_t key);

    /**
     * @brief GFC inner function, this is the Feistel network
    */
    uint64_t fe();

    int m_rounds = 0;
    uint64_t m_bound;
    std::vector<uint64_t> hashKeys;
    std::vector<AES128SIMD*> m_aesInstances; // We create one instance per feistel round, each having its own keys
};