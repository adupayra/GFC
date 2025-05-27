#include "GeneralizedFeistelCipher.h"

GeneralizedFeistelCipher::GeneralizedFeistelCipher(uint64_t N)
{
    m_bound = static_cast<uint64_t>(ceil(sqrt((double)N + 1)));
    disInt = std::uniform_int_distribution<unsigned long long>(gen.min(), gen.max()); // Use Mersenne Twister for seeding
    m_rounds = 4;
    for (size_t i = 0; i < m_rounds; i++)
    {
        uint64_t seed[2] = { disInt(gen), disInt(gen) };
        m_aesInstances.push_back(new AES128SIMD(seed));
        hashKeys.push_back(disInt(gen));
    }

    // In GFC, the state is not what we would typically refer to a classical internal state. It is used as an index increment to keep track of values we've already enciphered.
    m_state = 0;
}

GeneralizedFeistelCipher::~GeneralizedFeistelCipher()
{
    for (AES128SIMD* aes : m_aesInstances)
    {
        free(aes);
    }
}

uint64_t GeneralizedFeistelCipher::GenerateRandom()
{
    uint64_t res;
    // We repeat because we might encipher outside of N depending on how big it is compared to its next power of 2
    // on average, we should miss once for each value (in the worst case where N is a power of 2)
    // Due to the m_bound pre computed value, we have even less than 2 misses on average
    do
    {
        res = fe();
        m_state++;
    } while (res > m_N);
    return res;
}

uint64_t GeneralizedFeistelCipher::SplitMix(uint64_t x, uint64_t key)
{
    uint64_t z = x + 0x9e3779b97f4a7c15;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
    z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
    z = z ^ (z >> 31);
    return z ^ key;
}

uint64_t GeneralizedFeistelCipher::fe()
{
    // Feistel Network
    uint64_t L, R, tmp;
    L = m_state % m_bound;
    R = m_state / m_bound;

    for (size_t i = 0; i < m_rounds; i++)
    {
#if AES
        tmp = (L + m_aesInstances[i]->Encode(R)) % m_bound;
#else
        tmp = (L + SplitMix(R, hashKeys[i])) % m_bound;
#endif
        L = R;
        R = tmp;
    }
    return m_bound * R + L;
}