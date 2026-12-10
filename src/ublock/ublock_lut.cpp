#include "ublock_lut.h"

#include "ublock_lut_tb.h"

namespace ublock::internal::lut {

#define MEM_LOAD32BE(src)                                       \
    (((std::uint32_t)(((const std::uint8_t*)(src))[0]) << 24) | \
     ((std::uint32_t)(((const std::uint8_t*)(src))[1]) << 16) | \
     ((std::uint32_t)(((const std::uint8_t*)(src))[2]) << 8) |  \
     ((std::uint32_t)(((const std::uint8_t*)(src))[3]) << 0))

#define MEM_STORE32BE(dst, a)                                       \
    (((std::uint8_t*)(dst))[0] = ((std::uint32_t)(a) >> 24) & 0xFF, \
     ((std::uint8_t*)(dst))[1] = ((std::uint32_t)(a) >> 16) & 0xFF, \
     ((std::uint8_t*)(dst))[2] = ((std::uint32_t)(a) >> 8) & 0xFF,  \
     ((std::uint8_t*)(dst))[3] = ((std::uint32_t)(a) >> 0) & 0xFF)

#define UBLOCK_INVERSE32(X)                                            \
    (((std::uint32_t)UBLOCK_INVERSE_SBOX8[((X) >> 24) & 0xFF] << 24) | \
     ((std::uint32_t)UBLOCK_INVERSE_SBOX8[((X) >> 16) & 0xFF] << 16) | \
     ((std::uint32_t)UBLOCK_INVERSE_SBOX8[((X) >> 8) & 0xFF] << 8) |   \
     ((std::uint32_t)UBLOCK_INVERSE_SBOX8[((X) >> 0) & 0xFF] << 0))

#define XOR128_EPI32(X, ROUND_KEY) \
    do                             \
    {                              \
        (X)[0] ^= (ROUND_KEY)[0];  \
        (X)[1] ^= (ROUND_KEY)[1];  \
        (X)[2] ^= (ROUND_KEY)[2];  \
        (X)[3] ^= (ROUND_KEY)[3];  \
    } while (0)

#define XOR256_EPI32(X, ROUND_KEY) \
    do                             \
    {                              \
        (X)[0] ^= (ROUND_KEY)[0];  \
        (X)[1] ^= (ROUND_KEY)[1];  \
        (X)[2] ^= (ROUND_KEY)[2];  \
        (X)[3] ^= (ROUND_KEY)[3];  \
        (X)[4] ^= (ROUND_KEY)[4];  \
        (X)[5] ^= (ROUND_KEY)[5];  \
        (X)[6] ^= (ROUND_KEY)[6];  \
        (X)[7] ^= (ROUND_KEY)[7];  \
    } while (0)

#define UBLOCK_INVERSE_ROUND128(X, TABLE)           \
    do                                              \
    {                                               \
        std::uint32_t t0 = (X)[0];                  \
        std::uint32_t t1 = (X)[1];                  \
        std::uint32_t t2 = (X)[2];                  \
        std::uint32_t t3 = (X)[3];                  \
        (X)[0]           = 0;                       \
        (X)[1]           = 0;                       \
        (X)[2]           = 0;                       \
        (X)[3]           = 0;                       \
        (X)[0] ^= (TABLE)[0][(t0 >> 24) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[0][(t0 >> 24) & 0xFF][1]; \
        (X)[0] ^= (TABLE)[1][(t0 >> 16) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[1][(t0 >> 16) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[2][(t0 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[2][(t0 >> 8) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[3][(t0 >> 0) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[3][(t0 >> 0) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[2][(t1 >> 24) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[2][(t1 >> 24) & 0xFF][1]; \
        (X)[0] ^= (TABLE)[3][(t1 >> 16) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[3][(t1 >> 16) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[1][(t1 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[1][(t1 >> 8) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[0][(t1 >> 0) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[0][(t1 >> 0) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[3][(t2 >> 24) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[2][(t2 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[1][(t2 >> 16) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[0][(t2 >> 16) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[0][(t2 >> 8) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[1][(t2 >> 8) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[2][(t2 >> 0) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[3][(t2 >> 0) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[0][(t3 >> 24) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[1][(t3 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[3][(t3 >> 16) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[2][(t3 >> 16) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[2][(t3 >> 8) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[3][(t3 >> 8) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[1][(t3 >> 0) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[0][(t3 >> 0) & 0xFF][0];  \
    } while (0)

#define UBLOCK_INVERSE_ROUND256(X, TABLE)           \
    do                                              \
    {                                               \
        std::uint32_t t0 = (X)[0];                  \
        std::uint32_t t1 = (X)[1];                  \
        std::uint32_t t2 = (X)[2];                  \
        std::uint32_t t3 = (X)[3];                  \
        std::uint32_t t4 = (X)[4];                  \
        std::uint32_t t5 = (X)[5];                  \
        std::uint32_t t6 = (X)[6];                  \
        std::uint32_t t7 = (X)[7];                  \
        (X)[0]           = 0;                       \
        (X)[1]           = 0;                       \
        (X)[2]           = 0;                       \
        (X)[3]           = 0;                       \
        (X)[4]           = 0;                       \
        (X)[5]           = 0;                       \
        (X)[6]           = 0;                       \
        (X)[7]           = 0;                       \
        (X)[0] ^= (TABLE)[3][(t0 >> 24) & 0xFF][0]; \
        (X)[4] ^= (TABLE)[3][(t0 >> 24) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[1][(t0 >> 16) & 0xFF][0]; \
        (X)[5] ^= (TABLE)[1][(t0 >> 16) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[2][(t0 >> 8) & 0xFF][0];  \
        (X)[6] ^= (TABLE)[2][(t0 >> 8) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[0][(t0 >> 0) & 0xFF][0];  \
        (X)[7] ^= (TABLE)[0][(t0 >> 0) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[1][(t1 >> 24) & 0xFF][0]; \
        (X)[4] ^= (TABLE)[1][(t1 >> 24) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[3][(t1 >> 16) & 0xFF][0]; \
        (X)[5] ^= (TABLE)[3][(t1 >> 16) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[0][(t1 >> 8) & 0xFF][0];  \
        (X)[6] ^= (TABLE)[0][(t1 >> 8) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[2][(t1 >> 0) & 0xFF][0];  \
        (X)[7] ^= (TABLE)[2][(t1 >> 0) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[0][(t2 >> 24) & 0xFF][0]; \
        (X)[4] ^= (TABLE)[0][(t2 >> 24) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[2][(t2 >> 16) & 0xFF][0]; \
        (X)[5] ^= (TABLE)[2][(t2 >> 16) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[1][(t2 >> 8) & 0xFF][0];  \
        (X)[7] ^= (TABLE)[1][(t2 >> 8) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[3][(t2 >> 0) & 0xFF][0];  \
        (X)[6] ^= (TABLE)[3][(t2 >> 0) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[3][(t3 >> 24) & 0xFF][0]; \
        (X)[7] ^= (TABLE)[3][(t3 >> 24) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[1][(t3 >> 16) & 0xFF][0]; \
        (X)[6] ^= (TABLE)[1][(t3 >> 16) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[0][(t3 >> 8) & 0xFF][0];  \
        (X)[5] ^= (TABLE)[0][(t3 >> 8) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[2][(t3 >> 0) & 0xFF][0];  \
        (X)[4] ^= (TABLE)[2][(t3 >> 0) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[3][(t4 >> 24) & 0xFF][1]; \
        (X)[5] ^= (TABLE)[2][(t4 >> 24) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[1][(t4 >> 16) & 0xFF][1]; \
        (X)[6] ^= (TABLE)[0][(t4 >> 16) & 0xFF][0]; \
        (X)[0] ^= (TABLE)[0][(t4 >> 8) & 0xFF][1];  \
        (X)[4] ^= (TABLE)[1][(t4 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[2][(t4 >> 0) & 0xFF][1];  \
        (X)[7] ^= (TABLE)[3][(t4 >> 0) & 0xFF][0];  \
        (X)[2] ^= (TABLE)[0][(t5 >> 24) & 0xFF][1]; \
        (X)[6] ^= (TABLE)[1][(t5 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[2][(t5 >> 16) & 0xFF][1]; \
        (X)[5] ^= (TABLE)[3][(t5 >> 16) & 0xFF][0]; \
        (X)[0] ^= (TABLE)[3][(t5 >> 8) & 0xFF][1];  \
        (X)[4] ^= (TABLE)[2][(t5 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[1][(t5 >> 0) & 0xFF][1];  \
        (X)[7] ^= (TABLE)[0][(t5 >> 0) & 0xFF][0];  \
        (X)[1] ^= (TABLE)[1][(t6 >> 24) & 0xFF][1]; \
        (X)[5] ^= (TABLE)[0][(t6 >> 24) & 0xFF][0]; \
        (X)[0] ^= (TABLE)[2][(t6 >> 16) & 0xFF][1]; \
        (X)[4] ^= (TABLE)[3][(t6 >> 16) & 0xFF][0]; \
        (X)[3] ^= (TABLE)[0][(t6 >> 8) & 0xFF][1];  \
        (X)[7] ^= (TABLE)[1][(t6 >> 8) & 0xFF][0];  \
        (X)[2] ^= (TABLE)[3][(t6 >> 0) & 0xFF][1];  \
        (X)[6] ^= (TABLE)[2][(t6 >> 0) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[3][(t7 >> 24) & 0xFF][1]; \
        (X)[7] ^= (TABLE)[2][(t7 >> 24) & 0xFF][0]; \
        (X)[0] ^= (TABLE)[1][(t7 >> 16) & 0xFF][1]; \
        (X)[4] ^= (TABLE)[0][(t7 >> 16) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[2][(t7 >> 8) & 0xFF][1];  \
        (X)[6] ^= (TABLE)[3][(t7 >> 8) & 0xFF][0];  \
        (X)[1] ^= (TABLE)[0][(t7 >> 0) & 0xFF][1];  \
        (X)[5] ^= (TABLE)[1][(t7 >> 0) & 0xFF][0];  \
    } while (0)

#define UBLOCK_ROUND128(X, TABLE)                   \
    do                                              \
    {                                               \
        std::uint32_t t0 = (X)[0];                  \
        std::uint32_t t1 = (X)[1];                  \
        std::uint32_t t2 = (X)[2];                  \
        std::uint32_t t3 = (X)[3];                  \
        (X)[0]           = 0;                       \
        (X)[1]           = 0;                       \
        (X)[2]           = 0;                       \
        (X)[3]           = 0;                       \
        (X)[0] ^= (TABLE)[0][(t0 >> 16) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[0][(t0 >> 16) & 0xFF][1]; \
        (X)[0] ^= (TABLE)[1][(t0 >> 0) & 0xFF][0];  \
        (X)[2] ^= (TABLE)[1][(t0 >> 0) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[2][(t1 >> 24) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[2][(t1 >> 24) & 0xFF][1]; \
        (X)[0] ^= (TABLE)[3][(t1 >> 8) & 0xFF][0];  \
        (X)[2] ^= (TABLE)[3][(t1 >> 8) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[0][(t2 >> 8) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[2][(t2 >> 8) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[1][(t3 >> 0) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[3][(t3 >> 0) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[2][(t3 >> 16) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[0][(t3 >> 16) & 0xFF][0]; \
        (X)[0] ^= (TABLE)[3][(t2 >> 24) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[1][(t2 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[0][(t0 >> 24) & 0xFF][0]; \
        (X)[3] ^= (TABLE)[0][(t0 >> 24) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[1][(t0 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[1][(t0 >> 8) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[2][(t1 >> 0) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[2][(t1 >> 0) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[3][(t1 >> 16) & 0xFF][0]; \
        (X)[3] ^= (TABLE)[3][(t1 >> 16) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[0][(t2 >> 16) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[2][(t2 >> 16) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[1][(t3 >> 8) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[3][(t3 >> 8) & 0xFF][0];  \
        (X)[1] ^= (TABLE)[2][(t3 >> 24) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[0][(t3 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[3][(t2 >> 0) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[1][(t2 >> 0) & 0xFF][0];  \
    } while (0)

#define UBLOCK_ROUND256(X, TABLE)                   \
    do                                              \
    {                                               \
        std::uint32_t t0 = (X)[0];                  \
        std::uint32_t t1 = (X)[1];                  \
        std::uint32_t t2 = (X)[2];                  \
        std::uint32_t t3 = (X)[3];                  \
        std::uint32_t t4 = (X)[4];                  \
        std::uint32_t t5 = (X)[5];                  \
        std::uint32_t t6 = (X)[6];                  \
        std::uint32_t t7 = (X)[7];                  \
        (X)[0]           = 0;                       \
        (X)[1]           = 0;                       \
        (X)[2]           = 0;                       \
        (X)[3]           = 0;                       \
        (X)[4]           = 0;                       \
        (X)[5]           = 0;                       \
        (X)[6]           = 0;                       \
        (X)[7]           = 0;                       \
        (X)[0] ^= (TABLE)[0][(t0 >> 8) & 0xFF][0];  \
        (X)[4] ^= (TABLE)[0][(t0 >> 8) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[1][(t1 >> 0) & 0xFF][0];  \
        (X)[4] ^= (TABLE)[1][(t1 >> 0) & 0xFF][1];  \
        (X)[0] ^= (TABLE)[2][(t2 >> 24) & 0xFF][0]; \
        (X)[4] ^= (TABLE)[2][(t2 >> 24) & 0xFF][1]; \
        (X)[0] ^= (TABLE)[3][(t3 >> 16) & 0xFF][0]; \
        (X)[4] ^= (TABLE)[3][(t3 >> 16) & 0xFF][1]; \
        (X)[0] ^= (TABLE)[0][(t5 >> 8) & 0xFF][1];  \
        (X)[4] ^= (TABLE)[2][(t5 >> 8) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[1][(t6 >> 0) & 0xFF][1];  \
        (X)[4] ^= (TABLE)[3][(t6 >> 0) & 0xFF][0];  \
        (X)[0] ^= (TABLE)[2][(t4 >> 16) & 0xFF][1]; \
        (X)[4] ^= (TABLE)[0][(t4 >> 16) & 0xFF][0]; \
        (X)[0] ^= (TABLE)[3][(t7 >> 24) & 0xFF][1]; \
        (X)[4] ^= (TABLE)[1][(t7 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[0][(t0 >> 0) & 0xFF][0];  \
        (X)[5] ^= (TABLE)[0][(t0 >> 0) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[1][(t1 >> 8) & 0xFF][0];  \
        (X)[5] ^= (TABLE)[1][(t1 >> 8) & 0xFF][1];  \
        (X)[1] ^= (TABLE)[2][(t2 >> 16) & 0xFF][0]; \
        (X)[5] ^= (TABLE)[2][(t2 >> 16) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[3][(t3 >> 24) & 0xFF][0]; \
        (X)[5] ^= (TABLE)[3][(t3 >> 24) & 0xFF][1]; \
        (X)[1] ^= (TABLE)[0][(t6 >> 16) & 0xFF][1]; \
        (X)[5] ^= (TABLE)[2][(t6 >> 16) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[1][(t5 >> 24) & 0xFF][1]; \
        (X)[5] ^= (TABLE)[3][(t5 >> 24) & 0xFF][0]; \
        (X)[1] ^= (TABLE)[2][(t4 >> 8) & 0xFF][1];  \
        (X)[5] ^= (TABLE)[0][(t4 >> 8) & 0xFF][0];  \
        (X)[1] ^= (TABLE)[3][(t7 >> 0) & 0xFF][1];  \
        (X)[5] ^= (TABLE)[1][(t7 >> 0) & 0xFF][0];  \
        (X)[2] ^= (TABLE)[0][(t0 >> 16) & 0xFF][0]; \
        (X)[6] ^= (TABLE)[0][(t0 >> 16) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[1][(t1 >> 24) & 0xFF][0]; \
        (X)[6] ^= (TABLE)[1][(t1 >> 24) & 0xFF][1]; \
        (X)[2] ^= (TABLE)[2][(t3 >> 0) & 0xFF][0];  \
        (X)[6] ^= (TABLE)[2][(t3 >> 0) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[3][(t2 >> 8) & 0xFF][0];  \
        (X)[6] ^= (TABLE)[3][(t2 >> 8) & 0xFF][1];  \
        (X)[2] ^= (TABLE)[0][(t5 >> 0) & 0xFF][1];  \
        (X)[6] ^= (TABLE)[2][(t5 >> 0) & 0xFF][0];  \
        (X)[2] ^= (TABLE)[1][(t4 >> 24) & 0xFF][1]; \
        (X)[6] ^= (TABLE)[3][(t4 >> 24) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[2][(t7 >> 16) & 0xFF][1]; \
        (X)[6] ^= (TABLE)[0][(t7 >> 16) & 0xFF][0]; \
        (X)[2] ^= (TABLE)[3][(t6 >> 8) & 0xFF][1];  \
        (X)[6] ^= (TABLE)[1][(t6 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[0][(t3 >> 8) & 0xFF][0];  \
        (X)[7] ^= (TABLE)[0][(t3 >> 8) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[1][(t2 >> 0) & 0xFF][0];  \
        (X)[7] ^= (TABLE)[1][(t2 >> 0) & 0xFF][1];  \
        (X)[3] ^= (TABLE)[2][(t1 >> 16) & 0xFF][0]; \
        (X)[7] ^= (TABLE)[2][(t1 >> 16) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[3][(t0 >> 24) & 0xFF][0]; \
        (X)[7] ^= (TABLE)[3][(t0 >> 24) & 0xFF][1]; \
        (X)[3] ^= (TABLE)[0][(t7 >> 8) & 0xFF][1];  \
        (X)[7] ^= (TABLE)[2][(t7 >> 8) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[1][(t4 >> 0) & 0xFF][1];  \
        (X)[7] ^= (TABLE)[3][(t4 >> 0) & 0xFF][0];  \
        (X)[3] ^= (TABLE)[2][(t6 >> 24) & 0xFF][1]; \
        (X)[7] ^= (TABLE)[0][(t6 >> 24) & 0xFF][0]; \
        (X)[3] ^= (TABLE)[3][(t5 >> 16) & 0xFF][1]; \
        (X)[7] ^= (TABLE)[1][(t5 >> 16) & 0xFF][0]; \
    } while (0)

static void _ublock128_encrypt_block(const std::uint32_t round_key[][4],
                                     std::uint8_t        out[16],
                                     const std::uint8_t  in[16],
                                     std::size_t         rounds) noexcept
{
    // Modules:
    //   P(X)       = PL128(X.left) || PR128(X.right)
    //   S(X)       = apply the S-box to each nibble
    //   M(X)       = linear mixing before PL128/PR128
    //   F(X)       = M(S(X)), evaluated with the 8 KiB UBLOCK_ENC_T
    //
    // Key preparation:
    //   round_key[i]      = P_inverse(RK[i]), i < rounds
    //   round_key[rounds] = RK[rounds]
    //
    // Encryption:
    //   X = P_inverse(LoadBE(in))
    //   for i = 0 .. rounds - 1:
    //       T = X XOR round_key[i]
    //       X = F(P(T))        // P: fixed byte selection; F: table XORs
    //   StoreBE(out, P(X) XOR round_key[rounds])

    std::uint32_t x[4];
    std::uint32_t t[4];
    x[0] = ((std::uint32_t)in[4] << 24) | ((std::uint32_t)in[0] << 16) |
           ((std::uint32_t)in[5] << 8) | ((std::uint32_t)in[1] << 0);
    x[1] = ((std::uint32_t)in[2] << 24) | ((std::uint32_t)in[7] << 16) |
           ((std::uint32_t)in[3] << 8) | ((std::uint32_t)in[6] << 0);
    x[2] = ((std::uint32_t)in[11] << 24) | ((std::uint32_t)in[12] << 16) |
           ((std::uint32_t)in[8] << 8) | ((std::uint32_t)in[15] << 0);
    x[3] = ((std::uint32_t)in[14] << 24) | ((std::uint32_t)in[10] << 16) |
           ((std::uint32_t)in[13] << 8) | ((std::uint32_t)in[9] << 0);
    for (std::size_t i = 0; i < rounds; ++i)
    {
        XOR128_EPI32(x, round_key[i]);
        UBLOCK_ROUND128(x, UBLOCK_ENC_T);
    }
    t[0] = (((x[0] >> 16) & 0xFF) << 24) | (((x[0] >> 0) & 0xFF) << 16) |
           (((x[1] >> 24) & 0xFF) << 8) | (((x[1] >> 8) & 0xFF) << 0);
    t[1] = (((x[0] >> 24) & 0xFF) << 24) | (((x[0] >> 8) & 0xFF) << 16) |
           (((x[1] >> 0) & 0xFF) << 8) | (((x[1] >> 16) & 0xFF) << 0);
    t[2] = (((x[2] >> 8) & 0xFF) << 24) | (((x[3] >> 0) & 0xFF) << 16) |
           (((x[3] >> 16) & 0xFF) << 8) | (((x[2] >> 24) & 0xFF) << 0);
    t[3] = (((x[2] >> 16) & 0xFF) << 24) | (((x[3] >> 8) & 0xFF) << 16) |
           (((x[3] >> 24) & 0xFF) << 8) | (((x[2] >> 0) & 0xFF) << 0);
    XOR128_EPI32(t, round_key[rounds]);
    MEM_STORE32BE(out + 0, t[0]);
    MEM_STORE32BE(out + 4, t[1]);
    MEM_STORE32BE(out + 8, t[2]);
    MEM_STORE32BE(out + 12, t[3]);
}

static void _ublock128_decrypt_block(const std::uint32_t round_key[][4],
                                     std::uint8_t        out[16],
                                     const std::uint8_t  in[16],
                                     std::size_t         rounds) noexcept
{
    // Modules:
    //   P(X)         = PL128(X.left) || PR128(X.right)
    //   M(X)         = linear mixing before PL128/PR128
    //   L(X)         = P(M(X))
    //   S_inverse(X) = apply the inverse S-box to each nibble
    //   L_inverse(X) = evaluated with UBLOCK_INV_LINEAR
    //   F(X)         = L_inverse(S_inverse(X)), evaluated with UBLOCK_DEC_T
    //
    // Key preparation:
    //   round_key[0] = RK[0]
    //   round_key[i] = L_inverse(RK[i]), 1 <= i <= rounds
    //
    // Decryption:
    //   X = L_inverse(LoadBE(in)) XOR round_key[rounds]
    //   for i = rounds - 1 .. 1:
    //       X = F(X) XOR round_key[i]
    //   StoreBE(out, S_inverse(X) XOR round_key[0])

    std::uint32_t x[4];
    x[0] = MEM_LOAD32BE(in + 0);
    x[1] = MEM_LOAD32BE(in + 4);
    x[2] = MEM_LOAD32BE(in + 8);
    x[3] = MEM_LOAD32BE(in + 12);
    UBLOCK_INVERSE_ROUND128(x, UBLOCK_INV_LINEAR);
    XOR128_EPI32(x, round_key[rounds]);
    for (std::size_t i = rounds - 1; i > 0; --i)
    {
        UBLOCK_INVERSE_ROUND128(x, UBLOCK_DEC_T);
        XOR128_EPI32(x, round_key[i]);
    }
    x[0] = UBLOCK_INVERSE32(x[0]);
    x[1] = UBLOCK_INVERSE32(x[1]);
    x[2] = UBLOCK_INVERSE32(x[2]);
    x[3] = UBLOCK_INVERSE32(x[3]);
    XOR128_EPI32(x, round_key[0]);
    MEM_STORE32BE(out + 0, x[0]);
    MEM_STORE32BE(out + 4, x[1]);
    MEM_STORE32BE(out + 8, x[2]);
    MEM_STORE32BE(out + 12, x[3]);
}

static void _ublock256_encrypt_block(const std::uint32_t round_key[][8],
                                     std::uint8_t        out[32],
                                     const std::uint8_t  in[32]) noexcept
{
    // Modules:
    //   P(X)       = PL256(X.left) || PR256(X.right)
    //   S(X)       = apply the S-box to each nibble
    //   M(X)       = linear mixing before PL256/PR256
    //   F(X)       = M(S(X)), evaluated with the 8 KiB UBLOCK_ENC_T
    //
    // Key preparation:
    //   round_key[i]  = P_inverse(RK[i]), i < 24
    //   round_key[24] = RK[24]
    //
    // Encryption:
    //   X = P_inverse(LoadBE(in))
    //   for i = 0 .. 23:
    //       T = X XOR round_key[i]
    //       X = F(P(T))        // P: fixed byte selection; F: table XORs
    //   StoreBE(out, P(X) XOR round_key[24])

    std::uint32_t x[8];
    std::uint32_t t[8];
    x[0] = ((std::uint32_t)in[15] << 24) | ((std::uint32_t)in[8] << 16) |
           ((std::uint32_t)in[0] << 8) | ((std::uint32_t)in[4] << 0);
    x[1] = ((std::uint32_t)in[9] << 24) | ((std::uint32_t)in[14] << 16) |
           ((std::uint32_t)in[5] << 8) | ((std::uint32_t)in[1] << 0);
    x[2] = ((std::uint32_t)in[2] << 24) | ((std::uint32_t)in[6] << 16) |
           ((std::uint32_t)in[11] << 8) | ((std::uint32_t)in[13] << 0);
    x[3] = ((std::uint32_t)in[7] << 24) | ((std::uint32_t)in[3] << 16) |
           ((std::uint32_t)in[12] << 8) | ((std::uint32_t)in[10] << 0);
    x[4] = ((std::uint32_t)in[25] << 24) | ((std::uint32_t)in[18] << 16) |
           ((std::uint32_t)in[22] << 8) | ((std::uint32_t)in[29] << 0);
    x[5] = ((std::uint32_t)in[21] << 24) | ((std::uint32_t)in[31] << 16) |
           ((std::uint32_t)in[16] << 8) | ((std::uint32_t)in[24] << 0);
    x[6] = ((std::uint32_t)in[30] << 24) | ((std::uint32_t)in[20] << 16) |
           ((std::uint32_t)in[27] << 8) | ((std::uint32_t)in[17] << 0);
    x[7] = ((std::uint32_t)in[19] << 24) | ((std::uint32_t)in[26] << 16) |
           ((std::uint32_t)in[28] << 8) | ((std::uint32_t)in[23] << 0);
    for (std::size_t i = 0; i < 24; ++i)
    {
        XOR256_EPI32(x, round_key[i]);
        UBLOCK_ROUND256(x, UBLOCK_ENC_T);
    }
    t[0] = (((x[0] >> 8) & 0xFF) << 24) | (((x[1] >> 0) & 0xFF) << 16) |
           (((x[2] >> 24) & 0xFF) << 8) | (((x[3] >> 16) & 0xFF) << 0);
    t[1] = (((x[0] >> 0) & 0xFF) << 24) | (((x[1] >> 8) & 0xFF) << 16) |
           (((x[2] >> 16) & 0xFF) << 8) | (((x[3] >> 24) & 0xFF) << 0);
    t[2] = (((x[0] >> 16) & 0xFF) << 24) | (((x[1] >> 24) & 0xFF) << 16) |
           (((x[3] >> 0) & 0xFF) << 8) | (((x[2] >> 8) & 0xFF) << 0);
    t[3] = (((x[3] >> 8) & 0xFF) << 24) | (((x[2] >> 0) & 0xFF) << 16) |
           (((x[1] >> 16) & 0xFF) << 8) | (((x[0] >> 24) & 0xFF) << 0);
    t[4] = (((x[5] >> 8) & 0xFF) << 24) | (((x[6] >> 0) & 0xFF) << 16) |
           (((x[4] >> 16) & 0xFF) << 8) | (((x[7] >> 24) & 0xFF) << 0);
    t[5] = (((x[6] >> 16) & 0xFF) << 24) | (((x[5] >> 24) & 0xFF) << 16) |
           (((x[4] >> 8) & 0xFF) << 8) | (((x[7] >> 0) & 0xFF) << 0);
    t[6] = (((x[5] >> 0) & 0xFF) << 24) | (((x[4] >> 24) & 0xFF) << 16) |
           (((x[7] >> 16) & 0xFF) << 8) | (((x[6] >> 8) & 0xFF) << 0);
    t[7] = (((x[7] >> 8) & 0xFF) << 24) | (((x[4] >> 0) & 0xFF) << 16) |
           (((x[6] >> 24) & 0xFF) << 8) | (((x[5] >> 16) & 0xFF) << 0);
    XOR256_EPI32(t, round_key[24]);
    MEM_STORE32BE(out + 0, t[0]);
    MEM_STORE32BE(out + 4, t[1]);
    MEM_STORE32BE(out + 8, t[2]);
    MEM_STORE32BE(out + 12, t[3]);
    MEM_STORE32BE(out + 16, t[4]);
    MEM_STORE32BE(out + 20, t[5]);
    MEM_STORE32BE(out + 24, t[6]);
    MEM_STORE32BE(out + 28, t[7]);
}

static void _ublock256_decrypt_block(const std::uint32_t round_key[][8],
                                     std::uint8_t        out[32],
                                     const std::uint8_t  in[32]) noexcept
{
    // Modules:
    //   P(X)         = PL256(X.left) || PR256(X.right)
    //   M(X)         = linear mixing before PL256/PR256
    //   L(X)         = P(M(X))
    //   S_inverse(X) = apply the inverse S-box to each nibble
    //   L_inverse(X) = evaluated with UBLOCK_INV_LINEAR
    //   F(X)         = L_inverse(S_inverse(X)), evaluated with UBLOCK_DEC_T
    //
    // Key preparation:
    //   round_key[0] = RK[0]
    //   round_key[i] = L_inverse(RK[i]), 1 <= i <= 24
    //
    // Decryption:
    //   X = L_inverse(LoadBE(in)) XOR round_key[24]
    //   for i = 23 .. 1:
    //       X = F(X) XOR round_key[i]
    //   StoreBE(out, S_inverse(X) XOR round_key[0])

    std::uint32_t x[8];
    x[0] = MEM_LOAD32BE(in + 0);
    x[1] = MEM_LOAD32BE(in + 4);
    x[2] = MEM_LOAD32BE(in + 8);
    x[3] = MEM_LOAD32BE(in + 12);
    x[4] = MEM_LOAD32BE(in + 16);
    x[5] = MEM_LOAD32BE(in + 20);
    x[6] = MEM_LOAD32BE(in + 24);
    x[7] = MEM_LOAD32BE(in + 28);
    UBLOCK_INVERSE_ROUND256(x, UBLOCK_INV_LINEAR);
    XOR256_EPI32(x, round_key[24]);
    for (std::size_t i = 24 - 1; i > 0; --i)
    {
        UBLOCK_INVERSE_ROUND256(x, UBLOCK_DEC_T);
        XOR256_EPI32(x, round_key[i]);
    }
    x[0] = UBLOCK_INVERSE32(x[0]);
    x[1] = UBLOCK_INVERSE32(x[1]);
    x[2] = UBLOCK_INVERSE32(x[2]);
    x[3] = UBLOCK_INVERSE32(x[3]);
    x[4] = UBLOCK_INVERSE32(x[4]);
    x[5] = UBLOCK_INVERSE32(x[5]);
    x[6] = UBLOCK_INVERSE32(x[6]);
    x[7] = UBLOCK_INVERSE32(x[7]);
    XOR256_EPI32(x, round_key[0]);
    MEM_STORE32BE(out + 0, x[0]);
    MEM_STORE32BE(out + 4, x[1]);
    MEM_STORE32BE(out + 8, x[2]);
    MEM_STORE32BE(out + 12, x[3]);
    MEM_STORE32BE(out + 16, x[4]);
    MEM_STORE32BE(out + 20, x[5]);
    MEM_STORE32BE(out + 24, x[6]);
    MEM_STORE32BE(out + 28, x[7]);
}

static void ublock128128_key_init(std::uint32_t       round_key[][4],
                                  const std::uint8_t* user_key) noexcept
{
    std::uint32_t K[4];
    K[0]            = MEM_LOAD32BE(user_key + 0);
    K[1]            = MEM_LOAD32BE(user_key + 4);
    K[2]            = MEM_LOAD32BE(user_key + 8);
    K[3]            = MEM_LOAD32BE(user_key + 12);
    round_key[0][0] = K[0];
    round_key[0][1] = K[1];
    round_key[0][2] = K[2];
    round_key[0][3] = K[3];
    for (std::size_t i = 1; i <= 16; ++i)
    {
        std::uint32_t t0 = K[0], t1 = K[1];
        std::uint32_t rc = UBLOCK_RC32[i - 1];
        std::uint32_t next0, next1;
        std::uint32_t b0 = (((t0 >> 4) & 0xF) << 4) | ((t0 >> 28) & 0xF);
        std::uint32_t b1 = (((t1 >> 28) & 0xF) << 4) | ((t1 >> 8) & 0xF);
        std::uint32_t b2 = (((t0 >> 24) & 0xF) << 4) | ((t1 >> 0) & 0xF);
        std::uint32_t b3 = (((t0 >> 8) & 0xF) << 4) | ((t1 >> 20) & 0xF);
        std::uint32_t b4 = (((t0 >> 12) & 0xF) << 4) | ((t1 >> 24) & 0xF);
        std::uint32_t b5 = (((t1 >> 12) & 0xF) << 4) | ((t0 >> 20) & 0xF);
        std::uint32_t b6 = (((t1 >> 16) & 0xF) << 4) | ((t0 >> 16) & 0xF);
        std::uint32_t b7 = (((t0 >> 0) & 0xF) << 4) | ((t1 >> 4) & 0xF);
        next0 = K[2] ^
                (((std::uint32_t)UBLOCK_SK8[b0 ^ ((rc >> 24) & 0xFF)] << 24) |
                 ((std::uint32_t)UBLOCK_SK8[b1 ^ ((rc >> 16) & 0xFF)] << 16) |
                 ((std::uint32_t)UBLOCK_SK8[b2 ^ ((rc >> 8) & 0xFF)] << 8) |
                 ((std::uint32_t)UBLOCK_SK8[b3 ^ ((rc >> 0) & 0xFF)] << 0));
        next1 = K[3] ^ (((std::uint32_t)UBLOCK_TK8[b4] << 24) |
                        ((std::uint32_t)UBLOCK_TK8[b5] << 16) |
                        ((std::uint32_t)UBLOCK_TK8[b6] << 8) |
                        ((std::uint32_t)UBLOCK_TK8[b7] << 0));
        K[0]  = next0;
        K[1]  = next1;
        K[2]  = ((std::uint32_t)b4 << 24) | ((std::uint32_t)b5 << 16) |
                ((std::uint32_t)b6 << 8) | ((std::uint32_t)b7 << 0);
        K[3]  = ((std::uint32_t)b0 << 24) | ((std::uint32_t)b1 << 16) |
                ((std::uint32_t)b2 << 8) | ((std::uint32_t)b3 << 0);
        round_key[i][0] = K[0];
        round_key[i][1] = K[1];
        round_key[i][2] = K[2];
        round_key[i][3] = K[3];
    }
}

static void ublock128256_key_init(std::uint32_t       round_key[][4],
                                  const std::uint8_t* user_key) noexcept
{
    std::uint32_t K[8];
    K[0]            = MEM_LOAD32BE(user_key + 0);
    K[1]            = MEM_LOAD32BE(user_key + 4);
    K[2]            = MEM_LOAD32BE(user_key + 8);
    K[3]            = MEM_LOAD32BE(user_key + 12);
    K[4]            = MEM_LOAD32BE(user_key + 16);
    K[5]            = MEM_LOAD32BE(user_key + 20);
    K[6]            = MEM_LOAD32BE(user_key + 24);
    K[7]            = MEM_LOAD32BE(user_key + 28);
    round_key[0][0] = K[0];
    round_key[0][1] = K[1];
    round_key[0][2] = K[2];
    round_key[0][3] = K[3];
    for (std::size_t i = 1; i <= 24; ++i)
    {
        std::uint32_t rc0 = UBLOCK_RC64[i - 1][0];
        std::uint32_t rc1 = UBLOCK_RC64[i - 1][1];
        std::uint32_t next0, next1, next2, next3;
        std::uint32_t b0 = (((K[1] >> 20) & 0xF) << 4) | ((K[0] >> 8) & 0xF);
        std::uint32_t b1 = (((K[1] >> 0) & 0xF) << 4) | ((K[0] >> 28) & 0xF);
        std::uint32_t b2 = (((K[0] >> 20) & 0xF) << 4) | ((K[0] >> 0) & 0xF);
        std::uint32_t b3 = (((K[1] >> 28) & 0xF) << 4) | ((K[1] >> 8) & 0xF);
        std::uint32_t b4 = (((K[1] >> 4) & 0xF) << 4) | ((K[0] >> 4) & 0xF);
        std::uint32_t b5 = (((K[0] >> 12) & 0xF) << 4) | ((K[1] >> 12) & 0xF);
        std::uint32_t b6 = (((K[0] >> 24) & 0xF) << 4) | ((K[0] >> 16) & 0xF);
        std::uint32_t b7 = (((K[1] >> 16) & 0xF) << 4) | ((K[1] >> 24) & 0xF);
        std::uint32_t c0 = (K[3] >> 24) & 0xFF;
        std::uint32_t c1 = (K[3] >> 16) & 0xFF;
        std::uint32_t c2 = (K[3] >> 8) & 0xFF;
        std::uint32_t c3 = (K[3] >> 0) & 0xFF;
        std::uint32_t c4 = (K[2] >> 24) & 0xFF;
        std::uint32_t c5 = (K[2] >> 16) & 0xFF;
        std::uint32_t c6 = (K[2] >> 8) & 0xFF;
        std::uint32_t c7 = (K[2] >> 0) & 0xFF;
        next0 = K[4] ^
                (((std::uint32_t)UBLOCK_SK8[b0 ^ ((rc0 >> 24) & 0xFF)] << 24) |
                 ((std::uint32_t)UBLOCK_SK8[b1 ^ ((rc0 >> 16) & 0xFF)] << 16) |
                 ((std::uint32_t)UBLOCK_SK8[b2 ^ ((rc0 >> 8) & 0xFF)] << 8) |
                 ((std::uint32_t)UBLOCK_SK8[b3 ^ ((rc0 >> 0) & 0xFF)] << 0));
        next1 = K[5] ^
                (((std::uint32_t)UBLOCK_SK8[b4 ^ ((rc1 >> 24) & 0xFF)] << 24) |
                 ((std::uint32_t)UBLOCK_SK8[b5 ^ ((rc1 >> 16) & 0xFF)] << 16) |
                 ((std::uint32_t)UBLOCK_SK8[b6 ^ ((rc1 >> 8) & 0xFF)] << 8) |
                 ((std::uint32_t)UBLOCK_SK8[b7 ^ ((rc1 >> 0) & 0xFF)] << 0));
        next2 = K[6] ^ (((std::uint32_t)UBLOCK_TK8[c0] << 24) |
                        ((std::uint32_t)UBLOCK_TK8[c1] << 16) |
                        ((std::uint32_t)UBLOCK_TK8[c2] << 8) |
                        ((std::uint32_t)UBLOCK_TK8[c3] << 0));
        next3 = K[7] ^ (((std::uint32_t)UBLOCK_TK8[c4] << 24) |
                        ((std::uint32_t)UBLOCK_TK8[c5] << 16) |
                        ((std::uint32_t)UBLOCK_TK8[c6] << 8) |
                        ((std::uint32_t)UBLOCK_TK8[c7] << 0));
        K[0]  = next0;
        K[1]  = next1;
        K[2]  = next2;
        K[3]  = next3;
        K[4]  = (c0 << 24) | (c1 << 16) | (c2 << 8) | (c3 << 0);
        K[5]  = (c4 << 24) | (c5 << 16) | (c6 << 8) | (c7 << 0);
        K[6]  = (b0 << 24) | (b1 << 16) | (b2 << 8) | (b3 << 0);
        K[7]  = (b4 << 24) | (b5 << 16) | (b6 << 8) | (b7 << 0);
        round_key[i][0] = K[0];
        round_key[i][1] = K[1];
        round_key[i][2] = K[2];
        round_key[i][3] = K[3];
    }
}

static void ublock256256_key_init(std::uint32_t       round_key[][8],
                                  const std::uint8_t* user_key) noexcept
{
    std::uint32_t K[8];
    K[0]            = MEM_LOAD32BE(user_key + 0);
    K[1]            = MEM_LOAD32BE(user_key + 4);
    K[2]            = MEM_LOAD32BE(user_key + 8);
    K[3]            = MEM_LOAD32BE(user_key + 12);
    K[4]            = MEM_LOAD32BE(user_key + 16);
    K[5]            = MEM_LOAD32BE(user_key + 20);
    K[6]            = MEM_LOAD32BE(user_key + 24);
    K[7]            = MEM_LOAD32BE(user_key + 28);
    round_key[0][0] = K[0];
    round_key[0][1] = K[1];
    round_key[0][2] = K[2];
    round_key[0][3] = K[3];
    round_key[0][4] = K[4];
    round_key[0][5] = K[5];
    round_key[0][6] = K[6];
    round_key[0][7] = K[7];
    for (std::size_t i = 1; i <= 24; ++i)
    {
        std::uint32_t rc0 = UBLOCK_RC64[i - 1][0];
        std::uint32_t rc1 = UBLOCK_RC64[i - 1][1];
        std::uint32_t next0, next1, next2, next3;
        std::uint32_t b0 = (((K[1] >> 20) & 0xF) << 4) | ((K[0] >> 8) & 0xF);
        std::uint32_t b1 = (((K[1] >> 0) & 0xF) << 4) | ((K[0] >> 28) & 0xF);
        std::uint32_t b2 = (((K[0] >> 20) & 0xF) << 4) | ((K[0] >> 0) & 0xF);
        std::uint32_t b3 = (((K[1] >> 28) & 0xF) << 4) | ((K[1] >> 8) & 0xF);
        std::uint32_t b4 = (((K[0] >> 24) & 0xF) << 4) | ((K[1] >> 4) & 0xF);
        std::uint32_t b5 = (((K[0] >> 12) & 0xF) << 4) | ((K[1] >> 12) & 0xF);
        std::uint32_t b6 = (((K[1] >> 24) & 0xF) << 4) | ((K[1] >> 16) & 0xF);
        std::uint32_t b7 = (((K[0] >> 16) & 0xF) << 4) | ((K[0] >> 4) & 0xF);
        std::uint32_t c0 = (K[3] >> 24) & 0xFF;
        std::uint32_t c1 = (K[3] >> 16) & 0xFF;
        std::uint32_t c2 = (K[3] >> 8) & 0xFF;
        std::uint32_t c3 = (K[3] >> 0) & 0xFF;
        std::uint32_t c4 = (K[2] >> 24) & 0xFF;
        std::uint32_t c5 = (K[2] >> 16) & 0xFF;
        std::uint32_t c6 = (K[2] >> 8) & 0xFF;
        std::uint32_t c7 = (K[2] >> 0) & 0xFF;
        next0 = K[4] ^
                (((std::uint32_t)UBLOCK_SK8[b0 ^ ((rc0 >> 24) & 0xFF)] << 24) |
                 ((std::uint32_t)UBLOCK_SK8[b1 ^ ((rc0 >> 16) & 0xFF)] << 16) |
                 ((std::uint32_t)UBLOCK_SK8[b2 ^ ((rc0 >> 8) & 0xFF)] << 8) |
                 ((std::uint32_t)UBLOCK_SK8[b3 ^ ((rc0 >> 0) & 0xFF)] << 0));
        next1 = K[5] ^
                (((std::uint32_t)UBLOCK_SK8[b4 ^ ((rc1 >> 24) & 0xFF)] << 24) |
                 ((std::uint32_t)UBLOCK_SK8[b5 ^ ((rc1 >> 16) & 0xFF)] << 16) |
                 ((std::uint32_t)UBLOCK_SK8[b6 ^ ((rc1 >> 8) & 0xFF)] << 8) |
                 ((std::uint32_t)UBLOCK_SK8[b7 ^ ((rc1 >> 0) & 0xFF)] << 0));
        next2 = K[6] ^ (((std::uint32_t)UBLOCK_TK8[c0] << 24) |
                        ((std::uint32_t)UBLOCK_TK8[c1] << 16) |
                        ((std::uint32_t)UBLOCK_TK8[c2] << 8) |
                        ((std::uint32_t)UBLOCK_TK8[c3] << 0));
        next3 = K[7] ^ (((std::uint32_t)UBLOCK_TK8[c4] << 24) |
                        ((std::uint32_t)UBLOCK_TK8[c5] << 16) |
                        ((std::uint32_t)UBLOCK_TK8[c6] << 8) |
                        ((std::uint32_t)UBLOCK_TK8[c7] << 0));
        K[0]  = next0;
        K[1]  = next1;
        K[2]  = next2;
        K[3]  = next3;
        K[4]  = (c0 << 24) | (c1 << 16) | (c2 << 8) | (c3 << 0);
        K[5]  = (c4 << 24) | (c5 << 16) | (c6 << 8) | (c7 << 0);
        K[6]  = (b0 << 24) | (b1 << 16) | (b2 << 8) | (b3 << 0);
        K[7]  = (b4 << 24) | (b5 << 16) | (b6 << 8) | (b7 << 0);
        round_key[i][0] = K[0];
        round_key[i][1] = K[1];
        round_key[i][2] = K[2];
        round_key[i][3] = K[3];
        round_key[i][4] = K[4];
        round_key[i][5] = K[5];
        round_key[i][6] = K[6];
        round_key[i][7] = K[7];
    }
}

void ublock128128_enc_key_init(UBlock128128RoundKey* round_key,
                               const std::uint8_t    user_key[16]) noexcept
{
    ublock128128_key_init(round_key->round_key, user_key);
    for (std::size_t i = 0; i < 16; ++i)
    {
        std::uint32_t k0 = round_key->round_key[i][0];
        std::uint32_t k1 = round_key->round_key[i][1];
        std::uint32_t k2 = round_key->round_key[i][2];
        std::uint32_t k3 = round_key->round_key[i][3];
        round_key->round_key[i][0] =
            (((k1 >> 24) & 0xFF) << 24) | (((k0 >> 24) & 0xFF) << 16) |
            (((k1 >> 16) & 0xFF) << 8) | (((k0 >> 16) & 0xFF) << 0);
        round_key->round_key[i][1] =
            (((k0 >> 8) & 0xFF) << 24) | (((k1 >> 0) & 0xFF) << 16) |
            (((k0 >> 0) & 0xFF) << 8) | (((k1 >> 8) & 0xFF) << 0);
        round_key->round_key[i][2] =
            (((k2 >> 0) & 0xFF) << 24) | (((k3 >> 24) & 0xFF) << 16) |
            (((k2 >> 24) & 0xFF) << 8) | (((k3 >> 0) & 0xFF) << 0);
        round_key->round_key[i][3] =
            (((k3 >> 8) & 0xFF) << 24) | (((k2 >> 8) & 0xFF) << 16) |
            (((k3 >> 16) & 0xFF) << 8) | (((k2 >> 16) & 0xFF) << 0);
    }
}

void ublock128128_enc_block(const UBlock128128RoundKey* round_key,
                            std::uint8_t                out[16],
                            const std::uint8_t          in[16]) noexcept
{
    _ublock128_encrypt_block(round_key->round_key, out, in, 16);
}

void ublock128128_enc_blocks(const UBlock128128RoundKey* round_key,
                             std::uint8_t*               out,
                             const std::uint8_t*         in,
                             std::size_t                 block_num) noexcept
{
    while (block_num != 0)
    {
        _ublock128_encrypt_block(round_key->round_key, out, in, 16);
        out += 16, in += 16, --block_num;
    }
}

void ublock128128_dec_key_init(UBlock128128RoundKey* round_key,
                               const std::uint8_t    user_key[16]) noexcept
{
    ublock128128_key_init(round_key->round_key, user_key);
    for (std::size_t i = 1; i <= 16; ++i)
    {
        UBLOCK_INVERSE_ROUND128(round_key->round_key[i], UBLOCK_INV_LINEAR);
    }
}

void ublock128128_dec_block(const UBlock128128RoundKey* round_key,
                            std::uint8_t                out[16],
                            const std::uint8_t          in[16]) noexcept
{
    _ublock128_decrypt_block(round_key->round_key, out, in, 16);
}

void ublock128128_dec_blocks(const UBlock128128RoundKey* round_key,
                             std::uint8_t*               out,
                             const std::uint8_t*         in,
                             std::size_t                 block_num) noexcept
{
    while (block_num != 0)
    {
        _ublock128_decrypt_block(round_key->round_key, out, in, 16);
        out += 16, in += 16, --block_num;
    }
}

void ublock128256_enc_key_init(UBlock128256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept
{
    ublock128256_key_init(round_key->round_key, user_key);
    for (std::size_t i = 0; i < 24; ++i)
    {
        std::uint32_t k0 = round_key->round_key[i][0];
        std::uint32_t k1 = round_key->round_key[i][1];
        std::uint32_t k2 = round_key->round_key[i][2];
        std::uint32_t k3 = round_key->round_key[i][3];
        round_key->round_key[i][0] =
            (((k1 >> 24) & 0xFF) << 24) | (((k0 >> 24) & 0xFF) << 16) |
            (((k1 >> 16) & 0xFF) << 8) | (((k0 >> 16) & 0xFF) << 0);
        round_key->round_key[i][1] =
            (((k0 >> 8) & 0xFF) << 24) | (((k1 >> 0) & 0xFF) << 16) |
            (((k0 >> 0) & 0xFF) << 8) | (((k1 >> 8) & 0xFF) << 0);
        round_key->round_key[i][2] =
            (((k2 >> 0) & 0xFF) << 24) | (((k3 >> 24) & 0xFF) << 16) |
            (((k2 >> 24) & 0xFF) << 8) | (((k3 >> 0) & 0xFF) << 0);
        round_key->round_key[i][3] =
            (((k3 >> 8) & 0xFF) << 24) | (((k2 >> 8) & 0xFF) << 16) |
            (((k3 >> 16) & 0xFF) << 8) | (((k2 >> 16) & 0xFF) << 0);
    }
}

void ublock128256_enc_block(const UBlock128256RoundKey* round_key,
                            std::uint8_t                out[16],
                            const std::uint8_t          in[16]) noexcept
{
    _ublock128_encrypt_block(round_key->round_key, out, in, 24);
}

void ublock128256_enc_blocks(const UBlock128256RoundKey* round_key,
                             std::uint8_t*               out,
                             const std::uint8_t*         in,
                             std::size_t                 block_num) noexcept
{
    while (block_num != 0)
    {
        _ublock128_encrypt_block(round_key->round_key, out, in, 24);
        out += 16, in += 16, --block_num;
    }
}

void ublock128256_dec_key_init(UBlock128256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept
{
    ublock128256_key_init(round_key->round_key, user_key);
    for (std::size_t i = 1; i <= 24; ++i)
    {
        UBLOCK_INVERSE_ROUND128(round_key->round_key[i], UBLOCK_INV_LINEAR);
    }
}

void ublock128256_dec_block(const UBlock128256RoundKey* round_key,
                            std::uint8_t                out[16],
                            const std::uint8_t          in[16]) noexcept
{
    _ublock128_decrypt_block(round_key->round_key, out, in, 24);
}

void ublock128256_dec_blocks(const UBlock128256RoundKey* round_key,
                             std::uint8_t*               out,
                             const std::uint8_t*         in,
                             std::size_t                 block_num) noexcept
{
    while (block_num != 0)
    {
        _ublock128_decrypt_block(round_key->round_key, out, in, 24);
        out += 16, in += 16, --block_num;
    }
}

void ublock256256_enc_key_init(UBlock256256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept
{
    ublock256256_key_init(round_key->round_key, user_key);
    for (std::size_t i = 0; i < 24; ++i)
    {
        std::uint32_t k0 = round_key->round_key[i][0];
        std::uint32_t k1 = round_key->round_key[i][1];
        std::uint32_t k2 = round_key->round_key[i][2];
        std::uint32_t k3 = round_key->round_key[i][3];
        std::uint32_t k4 = round_key->round_key[i][4];
        std::uint32_t k5 = round_key->round_key[i][5];
        std::uint32_t k6 = round_key->round_key[i][6];
        std::uint32_t k7 = round_key->round_key[i][7];
        round_key->round_key[i][0] =
            (((k3 >> 0) & 0xFF) << 24) | (((k2 >> 24) & 0xFF) << 16) |
            (((k0 >> 24) & 0xFF) << 8) | (((k1 >> 24) & 0xFF) << 0);
        round_key->round_key[i][1] =
            (((k2 >> 16) & 0xFF) << 24) | (((k3 >> 8) & 0xFF) << 16) |
            (((k1 >> 16) & 0xFF) << 8) | (((k0 >> 16) & 0xFF) << 0);
        round_key->round_key[i][2] =
            (((k0 >> 8) & 0xFF) << 24) | (((k1 >> 8) & 0xFF) << 16) |
            (((k2 >> 0) & 0xFF) << 8) | (((k3 >> 16) & 0xFF) << 0);
        round_key->round_key[i][3] =
            (((k1 >> 0) & 0xFF) << 24) | (((k0 >> 0) & 0xFF) << 16) |
            (((k3 >> 24) & 0xFF) << 8) | (((k2 >> 8) & 0xFF) << 0);
        round_key->round_key[i][4] =
            (((k6 >> 16) & 0xFF) << 24) | (((k4 >> 8) & 0xFF) << 16) |
            (((k5 >> 8) & 0xFF) << 8) | (((k7 >> 16) & 0xFF) << 0);
        round_key->round_key[i][5] =
            (((k5 >> 16) & 0xFF) << 24) | (((k7 >> 0) & 0xFF) << 16) |
            (((k4 >> 24) & 0xFF) << 8) | (((k6 >> 24) & 0xFF) << 0);
        round_key->round_key[i][6] =
            (((k7 >> 8) & 0xFF) << 24) | (((k5 >> 24) & 0xFF) << 16) |
            (((k6 >> 0) & 0xFF) << 8) | (((k4 >> 16) & 0xFF) << 0);
        round_key->round_key[i][7] =
            (((k4 >> 0) & 0xFF) << 24) | (((k6 >> 8) & 0xFF) << 16) |
            (((k7 >> 24) & 0xFF) << 8) | (((k5 >> 0) & 0xFF) << 0);
    }
}

void ublock256256_enc_block(const UBlock256256RoundKey* round_key,
                            std::uint8_t                out[32],
                            const std::uint8_t          in[32]) noexcept
{
    _ublock256_encrypt_block(round_key->round_key, out, in);
}

void ublock256256_enc_blocks(const UBlock256256RoundKey* round_key,
                             std::uint8_t*               out,
                             const std::uint8_t*         in,
                             std::size_t                 block_num) noexcept
{
    while (block_num != 0)
    {
        _ublock256_encrypt_block(round_key->round_key, out, in);
        out += 32, in += 32, --block_num;
    }
}

void ublock256256_dec_key_init(UBlock256256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept
{
    ublock256256_key_init(round_key->round_key, user_key);
    for (std::size_t i = 1; i <= 24; ++i)
    {
        UBLOCK_INVERSE_ROUND256(round_key->round_key[i], UBLOCK_INV_LINEAR);
    }
}

void ublock256256_dec_block(const UBlock256256RoundKey* round_key,
                            std::uint8_t                out[32],
                            const std::uint8_t          in[32]) noexcept
{
    _ublock256_decrypt_block(round_key->round_key, out, in);
}

void ublock256256_dec_blocks(const UBlock256256RoundKey* round_key,
                             std::uint8_t*               out,
                             const std::uint8_t*         in,
                             std::size_t                 block_num) noexcept
{
    while (block_num != 0)
    {
        _ublock256_decrypt_block(round_key->round_key, out, in);
        out += 32, in += 32, --block_num;
    }
}

#undef MEM_LOAD32BE
#undef MEM_STORE32BE
#undef UBLOCK_INVERSE32
#undef XOR128_EPI32
#undef XOR256_EPI32
#undef UBLOCK_ROUND128
#undef UBLOCK_ROUND256
#undef UBLOCK_INVERSE_ROUND128
#undef UBLOCK_INVERSE_ROUND256

} // namespace ublock::internal::lut
