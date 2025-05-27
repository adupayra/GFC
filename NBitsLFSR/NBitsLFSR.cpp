#include "NBitsLFSR.h"

NBitsLFSR::NBitsLFSR(uint64_t N)
{
    m_nbBits = 0;
    uint64_t temp = 1;

    // Find power of 2 above N
    while (temp < N)
    {
        temp *= 2;
        m_nbBits++;
    }
    tapsArray = &taps[m_nbBits - 2];

    // Initializing first state on which linear transformations will occur. Should be chosen from more robus algorithm
    disInt = std::uniform_int_distribution<uint64_t>(1, static_cast<uint64_t>(1) << static_cast<uint64_t>(m_nbBits));

    // In LFSR, the state will be changed after each call to Next(), unlike in GFC.
    m_state = disInt(gen);

}

uint64_t NBitsLFSR::GenerateRandom()
{
    Next();

    // In case next state is above our sample range
    while (m_state > m_N)
    {
        Next();
    }
    return m_state;
}

void NBitsLFSR::Next()
{
    uint64_t temp = m_state;
    for (uint8_t tap : *tapsArray)
    {
        temp ^= m_state >> (m_nbBits - tap);
    }
    temp &= 1;
    m_state = (m_state >> 1) | (temp << (m_nbBits - 1));
}