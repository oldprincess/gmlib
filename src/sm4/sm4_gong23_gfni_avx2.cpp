#if defined(SUPPORT_SM4_GONG23_GFNI_AVX2)

#include "sm4_gong23_gfni_avx2.h"

#include <immintrin.h>

namespace sm4::internal::gong23_gfni_avx2::gfni {

static uint8_t Matrix_A1[64] = {
    0x0d,                                           // 0, 0, 0, 0, 1, 1, 0, 1
    0x9b,                                           // 1, 0, 0, 1, 1, 0, 1, 1
    0x72,                                           // 0, 1, 1, 1, 0, 0, 1, 0
    0x3a,                                           // 0, 0, 1, 1, 1, 0, 1, 0
    0x35,                                           // 0, 0, 1, 1, 0, 1, 0, 1
    0x0a,                                           // 0, 0, 0, 0, 1, 0, 1, 0
    0x17,                                           // 0, 0, 0, 1, 0, 1, 1, 1
    0x06,                                           // 0, 0, 0, 0, 0, 1, 1, 0
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
    0x0d, 0x9b, 0x72, 0x3a, 0x35, 0x0a, 0x17, 0x06, //
};

// A1^-1
static uint8_t Matrix_A1_inv[64] = {
    0x47,                                           // 0, 1, 0, 0, 0, 1, 1, 1
    0xac,                                           // 1, 0, 1, 0, 1, 1, 0, 0
    0x92,                                           // 1, 0, 0, 1, 0, 0, 1, 0
    0x86,                                           // 1, 0, 0, 0, 0, 1, 1, 0
    0x9c,                                           // 1, 0, 0, 1, 1, 1, 0, 0
    0x99,                                           // 1, 0, 0, 1, 1, 0, 0, 1
    0x98,                                           // 1, 0, 0, 1, 1, 0, 0, 0
    0x85,                                           // 1, 0, 0, 0, 0, 1, 0, 1
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
    0x47, 0xac, 0x92, 0x86, 0x9c, 0x99, 0x98, 0x85, //
};

#define Matrix_C1 0b00100011 // [0, 0, 1, 0, 0, 0, 1, 1]^T

static uint8_t Matrix_LA[64] = {
    0xbe,                                           // 1, 0, 1, 1, 1, 1, 1, 0
    0x19,                                           // 0, 0, 0, 1, 1, 0, 0, 1
    0x9b,                                           // 1, 0, 0, 1, 1, 0, 1, 1
    0xbc,                                           // 1, 0, 1, 1, 1, 1, 0, 0
    0x4f,                                           // 0, 1, 0, 0, 1, 1, 1, 1
    0x43,                                           // 0, 1, 0, 0, 0, 0, 1, 1
    0xd7,                                           // 1, 1, 0, 1, 0, 1, 1, 1
    0x52,                                           // 0, 1, 0, 1, 0, 0, 1, 0
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
    0xbe, 0x19, 0x9b, 0xbc, 0x4f, 0x43, 0xd7, 0x52, //
};

static uint8_t Matrix_LB[64] = {
    0x51,                                           // 0, 1, 0, 1, 0, 0, 0, 1
    0x91,                                           // 1, 0, 0, 1, 0, 0, 0, 1
    0x20,                                           // 0, 0, 1, 0, 0, 0, 0, 0
    0xf7,                                           // 1, 1, 1, 1, 0, 1, 1, 1
    0xef,                                           // 1, 1, 1, 0, 1, 1, 1, 1
    0x04,                                           // 0, 0, 0, 0, 0, 1, 0, 0
    0xe5,                                           // 1, 1, 1, 0, 0, 1, 0, 1
    0xe6,                                           // 1, 1, 1, 0, 0, 1, 1, 0
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
    0x51, 0x91, 0x20, 0xf7, 0xef, 0x04, 0xe5, 0xe6, //
};

// LD = LA + LB, never use
// static uint8_t Matrix_LD[64] = {
//     0xef,                                           // 1, 1, 1, 0, 1, 1, 1, 1
//     0x88,                                           // 1, 0, 0, 0, 1, 0, 0, 0
//     0xbb,                                           // 1, 0, 1, 1, 1, 0, 1, 1
//     0x4b,                                           // 0, 1, 0, 0, 1, 0, 1, 1
//     0xa0,                                           // 1, 0, 1, 0, 0, 0, 0, 0
//     0x47,                                           // 0, 1, 0, 0, 0, 1, 1, 1
//     0x32,                                           // 0, 0, 1, 1, 0, 0, 1, 0
//     0xb4,                                           // 1, 0, 1, 1, 0, 1, 0, 0
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
//     0xef, 0x88, 0xbb, 0x4b, 0xa0, 0x47, 0x32, 0xb4, //
// };

#define Matrix_L_C2 0b11000010 // [1, 1, 0, 0, 0, 0, 1, 0]^T

static uint8_t Shuffle_Endian[64] = {
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, //
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, //
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, //
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, //
};

static uint8_t Reshape_epi8[64] = {
    0, 4, 8,  12,                                          //
    1, 5, 9,  13,                                          //
    2, 6, 10, 14,                                          //
    3, 7, 11, 15,                                          //
    0, 4, 8,  12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, //
    0, 4, 8,  12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, //
    0, 4, 8,  12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, //
};

// static uint8_t Shuffle_ROTL24[64] = {
//     1,  2,  3,  0,                                            //
//     5,  6,  7,  4,                                            //
//     9,  10, 11, 8,                                            //
//     13, 14, 15, 12,                                           //
//     1,  2,  3,  0,  5, 6, 7, 4, 9, 10, 11, 8, 13, 14, 15, 12, //
//     1,  2,  3,  0,  5, 6, 7, 4, 9, 10, 11, 8, 13, 14, 15, 12, //
//     1,  2,  3,  0,  5, 6, 7, 4, 9, 10, 11, 8, 13, 14, 15, 12, //
// };

// static uint8_t Shuffle_ROTL16[64] = {
//     2,  3,  0,  1,                                            //
//     6,  7,  4,  5,                                            //
//     10, 11, 8,  9,                                            //
//     14, 15, 12, 13,                                           //
//     2,  3,  0,  1,  6, 7, 4, 5, 10, 11, 8, 9, 14, 15, 12, 13, //
//     2,  3,  0,  1,  6, 7, 4, 5, 10, 11, 8, 9, 14, 15, 12, 13, //
//     2,  3,  0,  1,  6, 7, 4, 5, 10, 11, 8, 9, 14, 15, 12, 13, //
// };

// static uint8_t Shuffle_ROTL8[64] = {
//     3,  0,  1,  2,                                            //
//     7,  4,  5,  6,                                            //
//     11, 8,  9,  10,                                           //
//     15, 12, 13, 14,                                           //
//     3,  0,  1,  2,  7, 4, 5, 6, 11, 8, 9, 10, 15, 12, 13, 14, //
//     3,  0,  1,  2,  7, 4, 5, 6, 11, 8, 9, 10, 15, 12, 13, 14, //
//     3,  0,  1,  2,  7, 4, 5, 6, 11, 8, 9, 10, 15, 12, 13, 14, //
// };

#define vector __m256i

#define VECTOR_LOAD(P)     _mm256_loadu_si256((const vector *)(P))
#define VECTOR_STORE(P, B) _mm256_storeu_si256((vector *)(P), B)

#define PACK_HI_EPI32 _mm256_unpackhi_epi32
#define PACK_LO_EPI32 _mm256_unpacklo_epi32
#define PACK_HI_EPI64 _mm256_unpackhi_epi64
#define PACK_LO_EPI64 _mm256_unpacklo_epi64

#define XOR_EPI32              _mm256_xor_si256
#define XOR3_EPI32(a, b, c)    XOR_EPI32(XOR_EPI32(a, b), c)
#define XOR4_EPI32(a, b, c, d) XOR3_EPI32(a, b, XOR_EPI32(c, d))

// #define XOR3_EPI32(a, b, c) XOR_EPI32(XOR_EPI32(a, b), c)

#define GF2_AFFINE_INV _mm256_gf2p8affineinv_epi64_epi8
#define GF2_AFFINE     _mm256_gf2p8affine_epi64_epi8

#define VECTOR_SET1_EPI8    _mm256_set1_epi8
#define VECTOR_SET1_EPI32   _mm256_set1_epi32
#define VECTOR_SHUFFLE_EPI8 _mm256_shuffle_epi8
#define ROTL_EPI32(x, n) \
    _mm256_or_si256(_mm256_slli_epi32(x, n), _mm256_srli_epi32(x, 32 - n))

// out = A1 * rk + C1
static inline void sm4_gfni_v2_trans_key(std::uint32_t       *out,
                                         const std::uint32_t *rk)
{
    vector A1 = VECTOR_LOAD(Matrix_A1);
    for (int i = 0; i < 32 * 4; i += sizeof(vector))
    {
        vector t = VECTOR_LOAD((const uint8_t *)rk + i);
        t        = GF2_AFFINE(t, A1, (Matrix_C1));
        VECTOR_STORE((uint8_t *)out + i, t);
    }
}

#define PACK_0_EPI32(x0, x1, x2, x3) \
    PACK_HI_EPI64(PACK_HI_EPI32(x3, x2), PACK_HI_EPI32(x1, x0))
#define PACK_1_EPI32(x0, x1, x2, x3) \
    PACK_LO_EPI64(PACK_HI_EPI32(x3, x2), PACK_HI_EPI32(x1, x0))
#define PACK_2_EPI32(x0, x1, x2, x3) \
    PACK_HI_EPI64(PACK_LO_EPI32(x3, x2), PACK_LO_EPI32(x1, x0))
#define PACK_3_EPI32(x0, x1, x2, x3) \
    PACK_LO_EPI64(PACK_LO_EPI32(x3, x2), PACK_LO_EPI32(x1, x0))

static void sm4_gong23_gfni_avx2_crypt(const std::uint32_t *rk,
                                std::uint8_t        *out,
                                const std::uint8_t  *in)
{
    // trans key: compare to sm4-round-func, this cost very small
    uint32_t trk[32];
    sm4_gfni_v2_trans_key(trk, rk);

    vector x[4];
    vector t[4]; // tmp
    vector t1, t2;
    // load and pack 32bit patch
    t1 = VECTOR_LOAD(Shuffle_Endian); // shuffle vindex

    // load vector
    t[0] = VECTOR_LOAD((const vector *)in + 0);
    t[1] = VECTOR_LOAD((const vector *)in + 1);
    t[2] = VECTOR_LOAD((const vector *)in + 2);
    t[3] = VECTOR_LOAD((const vector *)in + 3);
    // shuffle endian
    t[0] = VECTOR_SHUFFLE_EPI8(t[0], t1);
    t[1] = VECTOR_SHUFFLE_EPI8(t[1], t1);
    t[2] = VECTOR_SHUFFLE_EPI8(t[2], t1);
    t[3] = VECTOR_SHUFFLE_EPI8(t[3], t1);
    // pack 32bit data
    x[0] = PACK_0_EPI32(t[0], t[1], t[2], t[3]);
    x[1] = PACK_1_EPI32(t[0], t[1], t[2], t[3]);
    x[2] = PACK_2_EPI32(t[0], t[1], t[2], t[3]);
    x[3] = PACK_3_EPI32(t[0], t[1], t[2], t[3]);
    // init(A1 * x)
    t2   = VECTOR_LOAD(Matrix_A1);
    x[0] = GF2_AFFINE(x[0], t2, 0);
    x[1] = GF2_AFFINE(x[1], t2, 0);
    x[2] = GF2_AFFINE(x[2], t2, 0);
    x[3] = GF2_AFFINE(x[3], t2, 0);

    // 32 round
    t1 = VECTOR_LOAD(Matrix_LA);
    t2 = VECTOR_LOAD(Matrix_LB);

    for (int i = 0; i < 32; i += 4)
    {
        t[0] = VECTOR_SET1_EPI32(trk[i]);
        t[0] = XOR4_EPI32(x[1], x[2], x[3], t[0]);
        t[1] = GF2_AFFINE_INV(t[0], t1, Matrix_L_C2);
        t[2] = GF2_AFFINE_INV(t[0], t2, Matrix_L_C2);
        x[0] = XOR_EPI32(x[0], XOR4_EPI32(               //
                                   t[1],                 //
                                   ROTL_EPI32(t[2], 8),  //
                                   ROTL_EPI32(t[2], 16), //
                                   ROTL_EPI32(XOR_EPI32(t[1], t[2]), 24)));

        t[0] = VECTOR_SET1_EPI32(trk[i + 1]);
        t[0] = XOR4_EPI32(x[2], x[3], x[0], t[0]);
        t[1] = GF2_AFFINE_INV(t[0], t1, Matrix_L_C2);
        t[2] = GF2_AFFINE_INV(t[0], t2, Matrix_L_C2);
        x[1] = XOR_EPI32(x[1], XOR4_EPI32(               //
                                   t[1],                 //
                                   ROTL_EPI32(t[2], 8),  //
                                   ROTL_EPI32(t[2], 16), //
                                   ROTL_EPI32(XOR_EPI32(t[1], t[2]), 24)));

        t[0] = VECTOR_SET1_EPI32(trk[i + 2]);
        t[0] = XOR4_EPI32(x[3], x[0], x[1], t[0]);
        t[1] = GF2_AFFINE_INV(t[0], t1, Matrix_L_C2);
        t[2] = GF2_AFFINE_INV(t[0], t2, Matrix_L_C2);
        x[2] = XOR_EPI32(x[2], XOR4_EPI32(               //
                                   t[1],                 //
                                   ROTL_EPI32(t[2], 8),  //
                                   ROTL_EPI32(t[2], 16), //
                                   ROTL_EPI32(XOR_EPI32(t[1], t[2]), 24)));

        t[0] = VECTOR_SET1_EPI32(trk[i + 3]);
        t[0] = XOR4_EPI32(x[0], x[1], x[2], t[0]);
        t[1] = GF2_AFFINE_INV(t[0], t1, Matrix_L_C2);
        t[2] = GF2_AFFINE_INV(t[0], t2, Matrix_L_C2);
        x[3] = XOR_EPI32(x[3], XOR4_EPI32(               //
                                   t[1],                 //
                                   ROTL_EPI32(t[2], 8),  //
                                   ROTL_EPI32(t[2], 16), //
                                   ROTL_EPI32(XOR_EPI32(t[1], t[2]), 24)));
    }
    // unpack 8bit and invert(A1^-1 * x)
    t2   = VECTOR_LOAD(Matrix_A1_inv);
    x[0] = GF2_AFFINE(x[0], t2, 0);
    x[1] = GF2_AFFINE(x[1], t2, 0);
    x[2] = GF2_AFFINE(x[2], t2, 0);
    x[3] = GF2_AFFINE(x[3], t2, 0);

    // unpack 32bit patch and store
    t1   = VECTOR_LOAD(Shuffle_Endian); // shuffle vindex
    t[0] = PACK_0_EPI32(x[3], x[2], x[1], x[0]);
    t[1] = PACK_1_EPI32(x[3], x[2], x[1], x[0]);
    t[2] = PACK_2_EPI32(x[3], x[2], x[1], x[0]);
    t[3] = PACK_3_EPI32(x[3], x[2], x[1], x[0]);
    // shuffle endian
    t[0] = VECTOR_SHUFFLE_EPI8(t[0], t1);
    t[1] = VECTOR_SHUFFLE_EPI8(t[1], t1);
    t[2] = VECTOR_SHUFFLE_EPI8(t[2], t1);
    t[3] = VECTOR_SHUFFLE_EPI8(t[3], t1);
    // store data
    VECTOR_STORE((vector *)out + 0, t[0]);
    VECTOR_STORE((vector *)out + 1, t[1]);
    VECTOR_STORE((vector *)out + 2, t[2]);
    VECTOR_STORE((vector *)out + 3, t[3]);
}

static void sm4_gfni_v2_avx2_crypt(const std::uint32_t *trk,
                                   std::uint8_t        *out,
                                   const std::uint8_t  *in)
{
    // trans key: compare to sm4-round-func, this cost very small
    uint32_t rk[32];
    sm4_gfni_v2_trans_key(rk, trk);

    vector regs[32];
#define reg0  regs[0]
#define reg1  regs[1]
#define reg2  regs[2]
#define reg3  regs[3]
#define reg4  regs[4]
#define reg5  regs[5]
#define reg6  regs[6]
#define reg7  regs[7]
#define reg8  regs[8]
#define reg9  regs[9]
#define reg10 regs[10]
#define reg11 regs[11]
#define reg12 regs[12]
#define reg13 regs[13]
#define reg14 regs[14]
#define reg15 regs[15]
#define reg16 regs[16]
#define reg17 regs[17]
#define reg18 regs[18]
#define reg19 regs[19]
#define reg20 regs[20]
#define reg21 regs[21]
#define reg22 regs[22]
#define reg23 regs[23]
#define reg24 regs[24]
#define reg25 regs[25]
#define reg26 regs[26]
#define reg27 regs[27]
#define reg28 regs[28]
#define reg29 regs[29]
#define reg30 regs[30]
#define reg31 regs[31]

    // ==== load const data =====
    reg17 = VECTOR_LOAD(Reshape_epi8);  // shuffle
    reg18 = VECTOR_LOAD(Matrix_A1);     // A
    reg19 = VECTOR_LOAD(Matrix_A1_inv); // A^-1

    reg20 = VECTOR_LOAD(Matrix_LA);
    reg21 = VECTOR_LOAD(Matrix_LB);

#define reg_SHUFFLE_ENDIAN reg16 // never use
#define reg_RESHAPE_EPI8   reg17
#define reg_MATRIX_A1      reg18
#define reg_MATRIX_A1_INV  reg19
#define reg_MATRIX_LA      reg20
#define reg_MATRIX_LB      reg21

    {
        // ==== load input ==========
        reg0  = VECTOR_LOAD((const vector *)in);
        reg4  = VECTOR_LOAD((const vector *)in + 1);
        reg8  = VECTOR_LOAD((const vector *)in + 2);
        reg12 = VECTOR_LOAD((const vector *)in + 3);

        reg1  = VECTOR_LOAD((const vector *)in + 4);
        reg5  = VECTOR_LOAD((const vector *)in + 5);
        reg9  = VECTOR_LOAD((const vector *)in + 6);
        reg13 = VECTOR_LOAD((const vector *)in + 7);

        reg2  = VECTOR_LOAD((const vector *)in + 8);
        reg6  = VECTOR_LOAD((const vector *)in + 9);
        reg10 = VECTOR_LOAD((const vector *)in + 10);
        reg14 = VECTOR_LOAD((const vector *)in + 11);

        reg3  = VECTOR_LOAD((const vector *)in + 12);
        reg7  = VECTOR_LOAD((const vector *)in + 13);
        reg11 = VECTOR_LOAD((const vector *)in + 14);
        reg15 = VECTOR_LOAD((const vector *)in + 15);
        // // shuffle endian
        // reg0 = VECTOR_SHUFFLE_EPI8(reg0, reg_SHUFFLE_ENDIAN);
        // reg4 = VECTOR_SHUFFLE_EPI8(reg4, reg_SHUFFLE_ENDIAN);
        // reg8 = VECTOR_SHUFFLE_EPI8(reg8, reg_SHUFFLE_ENDIAN);
        // reg12 = VECTOR_SHUFFLE_EPI8(reg12, reg_SHUFFLE_ENDIAN);

        // reg1 = VECTOR_SHUFFLE_EPI8(reg1, reg_SHUFFLE_ENDIAN);
        // reg5 = VECTOR_SHUFFLE_EPI8(reg5, reg_SHUFFLE_ENDIAN);
        // reg9 = VECTOR_SHUFFLE_EPI8(reg9, reg_SHUFFLE_ENDIAN);
        // reg13 = VECTOR_SHUFFLE_EPI8(reg13, reg_SHUFFLE_ENDIAN);

        // reg2 = VECTOR_SHUFFLE_EPI8(reg2, reg_SHUFFLE_ENDIAN);
        // reg6 = VECTOR_SHUFFLE_EPI8(reg6, reg_SHUFFLE_ENDIAN);
        // reg10 = VECTOR_SHUFFLE_EPI8(reg10, reg_SHUFFLE_ENDIAN);
        // reg14 = VECTOR_SHUFFLE_EPI8(reg14, reg_SHUFFLE_ENDIAN);

        // reg3 = VECTOR_SHUFFLE_EPI8(reg3, reg_SHUFFLE_ENDIAN);
        // reg7 = VECTOR_SHUFFLE_EPI8(reg7, reg_SHUFFLE_ENDIAN);
        // reg11 = VECTOR_SHUFFLE_EPI8(reg11, reg_SHUFFLE_ENDIAN);
        // reg15 = VECTOR_SHUFFLE_EPI8(reg15, reg_SHUFFLE_ENDIAN);
        // pack 1
        reg22 = PACK_HI_EPI32(reg12, reg8);
        reg23 = PACK_HI_EPI32(reg4, reg0);
        reg24 = PACK_LO_EPI32(reg12, reg8);
        reg25 = PACK_LO_EPI32(reg4, reg0);

        reg0  = PACK_HI_EPI64(reg22, reg23);
        reg4  = PACK_LO_EPI64(reg22, reg23);
        reg8  = PACK_HI_EPI64(reg24, reg25);
        reg12 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg13, reg9);
        reg23 = PACK_HI_EPI32(reg5, reg1);
        reg24 = PACK_LO_EPI32(reg13, reg9);
        reg25 = PACK_LO_EPI32(reg5, reg1);

        reg1  = PACK_HI_EPI64(reg22, reg23);
        reg5  = PACK_LO_EPI64(reg22, reg23);
        reg9  = PACK_HI_EPI64(reg24, reg25);
        reg13 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg14, reg10);
        reg23 = PACK_HI_EPI32(reg6, reg2);
        reg24 = PACK_LO_EPI32(reg14, reg10);
        reg25 = PACK_LO_EPI32(reg6, reg2);

        reg2  = PACK_HI_EPI64(reg22, reg23);
        reg6  = PACK_LO_EPI64(reg22, reg23);
        reg10 = PACK_HI_EPI64(reg24, reg25);
        reg14 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg15, reg11);
        reg23 = PACK_HI_EPI32(reg7, reg3);
        reg24 = PACK_LO_EPI32(reg15, reg11);
        reg25 = PACK_LO_EPI32(reg7, reg3);

        reg3  = PACK_HI_EPI64(reg22, reg23);
        reg7  = PACK_LO_EPI64(reg22, reg23);
        reg11 = PACK_HI_EPI64(reg24, reg25);
        reg15 = PACK_LO_EPI64(reg24, reg25);
        // ==========================================================

        // RESHAPE
        reg0  = VECTOR_SHUFFLE_EPI8(reg0, reg_RESHAPE_EPI8);
        reg1  = VECTOR_SHUFFLE_EPI8(reg1, reg_RESHAPE_EPI8);
        reg2  = VECTOR_SHUFFLE_EPI8(reg2, reg_RESHAPE_EPI8);
        reg3  = VECTOR_SHUFFLE_EPI8(reg3, reg_RESHAPE_EPI8);
        reg4  = VECTOR_SHUFFLE_EPI8(reg4, reg_RESHAPE_EPI8);
        reg5  = VECTOR_SHUFFLE_EPI8(reg5, reg_RESHAPE_EPI8);
        reg6  = VECTOR_SHUFFLE_EPI8(reg6, reg_RESHAPE_EPI8);
        reg7  = VECTOR_SHUFFLE_EPI8(reg7, reg_RESHAPE_EPI8);
        reg8  = VECTOR_SHUFFLE_EPI8(reg8, reg_RESHAPE_EPI8);
        reg9  = VECTOR_SHUFFLE_EPI8(reg9, reg_RESHAPE_EPI8);
        reg10 = VECTOR_SHUFFLE_EPI8(reg10, reg_RESHAPE_EPI8);
        reg11 = VECTOR_SHUFFLE_EPI8(reg11, reg_RESHAPE_EPI8);
        reg12 = VECTOR_SHUFFLE_EPI8(reg12, reg_RESHAPE_EPI8);
        reg13 = VECTOR_SHUFFLE_EPI8(reg13, reg_RESHAPE_EPI8);
        reg14 = VECTOR_SHUFFLE_EPI8(reg14, reg_RESHAPE_EPI8);
        reg15 = VECTOR_SHUFFLE_EPI8(reg15, reg_RESHAPE_EPI8);
        // PACK
        reg22 = PACK_HI_EPI32(reg3, reg2);
        reg23 = PACK_HI_EPI32(reg1, reg0);
        reg24 = PACK_LO_EPI32(reg3, reg2);
        reg25 = PACK_LO_EPI32(reg1, reg0);

        reg0 = PACK_HI_EPI64(reg22, reg23);
        reg1 = PACK_LO_EPI64(reg22, reg23);
        reg2 = PACK_HI_EPI64(reg24, reg25);
        reg3 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg7, reg6);
        reg23 = PACK_HI_EPI32(reg5, reg4);
        reg24 = PACK_LO_EPI32(reg7, reg6);
        reg25 = PACK_LO_EPI32(reg5, reg4);

        reg4 = PACK_HI_EPI64(reg22, reg23);
        reg5 = PACK_LO_EPI64(reg22, reg23);
        reg6 = PACK_HI_EPI64(reg24, reg25);
        reg7 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg11, reg10);
        reg23 = PACK_HI_EPI32(reg9, reg8);
        reg24 = PACK_LO_EPI32(reg11, reg10);
        reg25 = PACK_LO_EPI32(reg9, reg8);

        reg8  = PACK_HI_EPI64(reg22, reg23);
        reg9  = PACK_LO_EPI64(reg22, reg23);
        reg10 = PACK_HI_EPI64(reg24, reg25);
        reg11 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg15, reg14);
        reg23 = PACK_HI_EPI32(reg13, reg12);
        reg24 = PACK_LO_EPI32(reg15, reg14);
        reg25 = PACK_LO_EPI32(reg13, reg12);

        reg12 = PACK_HI_EPI64(reg22, reg23);
        reg13 = PACK_LO_EPI64(reg22, reg23);
        reg14 = PACK_HI_EPI64(reg24, reg25);
        reg15 = PACK_LO_EPI64(reg24, reg25);

        // AFFINE
        reg0  = GF2_AFFINE(reg0, reg_MATRIX_A1, 0);
        reg1  = GF2_AFFINE(reg1, reg_MATRIX_A1, 0);
        reg2  = GF2_AFFINE(reg2, reg_MATRIX_A1, 0);
        reg3  = GF2_AFFINE(reg3, reg_MATRIX_A1, 0);
        reg4  = GF2_AFFINE(reg4, reg_MATRIX_A1, 0);
        reg5  = GF2_AFFINE(reg5, reg_MATRIX_A1, 0);
        reg6  = GF2_AFFINE(reg6, reg_MATRIX_A1, 0);
        reg7  = GF2_AFFINE(reg7, reg_MATRIX_A1, 0);
        reg8  = GF2_AFFINE(reg8, reg_MATRIX_A1, 0);
        reg9  = GF2_AFFINE(reg9, reg_MATRIX_A1, 0);
        reg10 = GF2_AFFINE(reg10, reg_MATRIX_A1, 0);
        reg11 = GF2_AFFINE(reg11, reg_MATRIX_A1, 0);
        reg12 = GF2_AFFINE(reg12, reg_MATRIX_A1, 0);
        reg13 = GF2_AFFINE(reg13, reg_MATRIX_A1, 0);
        reg14 = GF2_AFFINE(reg14, reg_MATRIX_A1, 0);
        reg15 = GF2_AFFINE(reg15, reg_MATRIX_A1, 0);
    }
// bytes endian shape
#undef reg0
#undef reg1
#undef reg2
#undef reg3
#undef reg4
#undef reg5
#undef reg6
#undef reg7
#undef reg8
#undef reg9
#undef reg10
#undef reg11
#undef reg12
#undef reg13
#undef reg14
#undef reg15
#define reg0  regs[15]
#define reg1  regs[14]
#define reg2  regs[13]
#define reg3  regs[12]
#define reg4  regs[11]
#define reg5  regs[10]
#define reg6  regs[9]
#define reg7  regs[8]
#define reg8  regs[7]
#define reg9  regs[6]
#define reg10 regs[5]
#define reg11 regs[4]
#define reg12 regs[3]
#define reg13 regs[2]
#define reg14 regs[1]
#define reg15 regs[0]

    // ==============
    for (int i = 0; i < 32; i += 4)
    {
        // =========== 0 ===========
        // load roundkey
        reg22 = VECTOR_SET1_EPI8((rk[i] >> 24) & 0xff);
        reg23 = VECTOR_SET1_EPI8((rk[i] >> 16) & 0xff);
        reg24 = VECTOR_SET1_EPI8((rk[i] >> 8) & 0xff);
        reg25 = VECTOR_SET1_EPI8((rk[i] >> 0) & 0xff);
        // xor
        reg26 = XOR_EPI32(reg22, reg4);
        reg27 = XOR_EPI32(reg23, reg5);
        reg28 = XOR_EPI32(reg24, reg6);
        reg29 = XOR_EPI32(reg25, reg7);

        reg22 = XOR3_EPI32(reg26, reg8, reg12);  // t0
        reg23 = XOR3_EPI32(reg27, reg9, reg13);  // t1
        reg24 = XOR3_EPI32(reg28, reg10, reg14); // t2
        reg25 = XOR3_EPI32(reg29, reg11, reg15); // t3
                                                 // S + L

        regs[26] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LA, Matrix_L_C2); // 00
        regs[27] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LB, Matrix_L_C2); // 11
        regs[28] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LB, Matrix_L_C2); // 12
        regs[29] = GF2_AFFINE_INV(regs[25], reg_MATRIX_LA, Matrix_L_C2); // 03
        regs[30] = GF2_AFFINE_INV(regs[25], reg_MATRIX_LB, Matrix_L_C2); // 13

        regs[25] = XOR3_EPI32(reg0, regs[26], regs[27]);
        regs[31] = XOR3_EPI32(regs[28], regs[29], regs[30]);
        reg0     = XOR_EPI32(regs[25], regs[31]);

        regs[31] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LA, Matrix_L_C2); // 01
        regs[25] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LB, Matrix_L_C2); // 10

        regs[22] = XOR3_EPI32(reg1, regs[31], regs[28]);
        regs[23] = XOR3_EPI32(regs[25], regs[30], regs[26]);
        reg1     = XOR_EPI32(regs[22], regs[23]);

        regs[26] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LA, Matrix_L_C2); // 02

        regs[22] = XOR3_EPI32(reg2, regs[26], regs[30]);
        regs[23] = XOR3_EPI32(regs[25], regs[31], regs[27]);
        reg2     = XOR_EPI32(regs[22], regs[23]);

        regs[24] = XOR3_EPI32(reg3, regs[29], regs[25]);
        regs[22] = XOR3_EPI32(regs[27], regs[26], regs[28]);
        reg3     = XOR_EPI32(regs[24], regs[22]);

        // reg26 = GF2_AFFINE_INV(reg22, reg_MATRIX_LA, Matrix_L_C2);  // 00
        // reg27 = GF2_AFFINE_INV(reg22, reg_MATRIX_LB, Matrix_L_C2);  // 10

        // reg28 = GF2_AFFINE_INV(reg23, reg_MATRIX_LA, Matrix_L_C2);  // 01
        // reg29 = GF2_AFFINE_INV(reg23, reg_MATRIX_LB, Matrix_L_C2);  // 11

        // reg30 = GF2_AFFINE_INV(reg24, reg_MATRIX_LA, Matrix_L_C2);  // 02
        // reg31 = GF2_AFFINE_INV(reg24, reg_MATRIX_LB, Matrix_L_C2);  // 12

        // reg22 = GF2_AFFINE_INV(reg25, reg_MATRIX_LA, Matrix_L_C2);  // 03
        // reg23 = GF2_AFFINE_INV(reg25, reg_MATRIX_LB, Matrix_L_C2);  // 13

        // reg24 = XOR3_EPI32(reg0, reg26, reg29);   // 00 11
        // reg25 = XOR3_EPI32(reg31, reg22, reg23);  // 12 03 13
        // reg0 = XOR_EPI32(reg24, reg25);

        // reg24 = XOR3_EPI32(reg1, reg28, reg31);   // 01 12
        // reg25 = XOR3_EPI32(reg23, reg26, reg27);  // 13 00 10
        // reg1 = XOR_EPI32(reg24, reg25);

        // reg24 = XOR3_EPI32(reg2, reg30, reg23);   // 02 13
        // reg25 = XOR3_EPI32(reg27, reg28, reg29);  // 10 01 11
        // reg2 = XOR_EPI32(reg24, reg25);

        // reg24 = XOR3_EPI32(reg3, reg22, reg27);   // 03 10
        // reg25 = XOR3_EPI32(reg29, reg30, reg31);  // 11 02 12
        // reg3 = XOR_EPI32(reg24, reg25);
        // =========== 1 ===========
        // load roundkey
        reg22 = VECTOR_SET1_EPI8((rk[i + 1] >> 24) & 0xff);
        reg23 = VECTOR_SET1_EPI8((rk[i + 1] >> 16) & 0xff);
        reg24 = VECTOR_SET1_EPI8((rk[i + 1] >> 8) & 0xff);
        reg25 = VECTOR_SET1_EPI8((rk[i + 1] >> 0) & 0xff);
        // xor
        reg26 = XOR_EPI32(reg22, reg8);
        reg27 = XOR_EPI32(reg23, reg9);
        reg28 = XOR_EPI32(reg24, reg10);
        reg29 = XOR_EPI32(reg25, reg11);

        reg22 = XOR3_EPI32(reg26, reg12, reg0); // t0
        reg23 = XOR3_EPI32(reg27, reg13, reg1); // t1
        reg24 = XOR3_EPI32(reg28, reg14, reg2); // t2
        reg25 = XOR3_EPI32(reg29, reg15, reg3); // t3
        // S + L

        regs[26] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LA, Matrix_L_C2); // 00
        regs[27] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LB, Matrix_L_C2); // 11
        regs[28] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LB, Matrix_L_C2); // 12
        regs[29] = GF2_AFFINE_INV(regs[25], reg_MATRIX_LA, Matrix_L_C2); // 03
        regs[30] = GF2_AFFINE_INV(regs[25], reg_MATRIX_LB, Matrix_L_C2); // 13

        regs[25] = XOR3_EPI32(reg4, regs[26], regs[27]);
        regs[31] = XOR3_EPI32(regs[28], regs[29], regs[30]);
        reg4     = XOR_EPI32(regs[25], regs[31]);

        regs[31] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LA, Matrix_L_C2); // 01
        regs[25] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LB, Matrix_L_C2); // 10

        regs[22] = XOR3_EPI32(reg5, regs[31], regs[28]);
        regs[23] = XOR3_EPI32(regs[25], regs[30], regs[26]);
        reg5     = XOR_EPI32(regs[22], regs[23]);

        regs[26] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LA, Matrix_L_C2); // 02

        regs[22] = XOR3_EPI32(reg6, regs[26], regs[30]);
        regs[23] = XOR3_EPI32(regs[25], regs[31], regs[27]);
        reg6     = XOR_EPI32(regs[22], regs[23]);

        regs[24] = XOR3_EPI32(reg7, regs[29], regs[25]);
        regs[22] = XOR3_EPI32(regs[27], regs[26], regs[28]);
        reg7     = XOR_EPI32(regs[24], regs[22]);

        // =========== 2 ===========
        // load roundkey
        reg22 = VECTOR_SET1_EPI8((rk[i + 2] >> 24) & 0xff);
        reg23 = VECTOR_SET1_EPI8((rk[i + 2] >> 16) & 0xff);
        reg24 = VECTOR_SET1_EPI8((rk[i + 2] >> 8) & 0xff);
        reg25 = VECTOR_SET1_EPI8((rk[i + 2] >> 0) & 0xff);
        // xor
        reg26 = XOR_EPI32(reg22, reg12);
        reg27 = XOR_EPI32(reg23, reg13);
        reg28 = XOR_EPI32(reg24, reg14);
        reg29 = XOR_EPI32(reg25, reg15);

        reg22 = XOR3_EPI32(reg26, reg0, reg4); // t0
        reg23 = XOR3_EPI32(reg27, reg1, reg5); // t1
        reg24 = XOR3_EPI32(reg28, reg2, reg6); // t2
        reg25 = XOR3_EPI32(reg29, reg3, reg7); // t3

        // S + L
        reg26 = GF2_AFFINE_INV(reg22, reg_MATRIX_LA, Matrix_L_C2); // 00
        reg27 = GF2_AFFINE_INV(reg22, reg_MATRIX_LB, Matrix_L_C2); // 10

        reg28 = GF2_AFFINE_INV(reg23, reg_MATRIX_LA, Matrix_L_C2); // 01
        reg29 = GF2_AFFINE_INV(reg23, reg_MATRIX_LB, Matrix_L_C2); // 11

        reg30 = GF2_AFFINE_INV(reg24, reg_MATRIX_LA, Matrix_L_C2); // 02
        reg31 = GF2_AFFINE_INV(reg24, reg_MATRIX_LB, Matrix_L_C2); // 12

        reg22 = GF2_AFFINE_INV(reg25, reg_MATRIX_LA, Matrix_L_C2); // 03
        reg23 = GF2_AFFINE_INV(reg25, reg_MATRIX_LB, Matrix_L_C2); // 13

        reg24 = XOR3_EPI32(reg8, reg26, reg29);  // 00 11
        reg25 = XOR3_EPI32(reg31, reg22, reg23); // 12 03 13
        reg8  = XOR_EPI32(reg24, reg25);

        reg24 = XOR3_EPI32(reg9, reg28, reg31);  // 01 12
        reg25 = XOR3_EPI32(reg23, reg26, reg27); // 13 00 10
        reg9  = XOR_EPI32(reg24, reg25);

        reg24 = XOR3_EPI32(reg10, reg30, reg23); // 02 13
        reg25 = XOR3_EPI32(reg27, reg28, reg29); // 10 01 11
        reg10 = XOR_EPI32(reg24, reg25);

        reg24 = XOR3_EPI32(reg11, reg22, reg27); // 03 10
        reg25 = XOR3_EPI32(reg29, reg30, reg31); // 11 02 12
        reg11 = XOR_EPI32(reg24, reg25);
        // regs[26] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LA, Matrix_L_C2);  //
        // 00 regs[27] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LB, Matrix_L_C2);
        // // 11 regs[28] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LB,
        // Matrix_L_C2);  // 12 regs[29] = GF2_AFFINE_INV(regs[25],
        // reg_MATRIX_LA, Matrix_L_C2);  // 03 regs[30] =
        // GF2_AFFINE_INV(regs[25], reg_MATRIX_LB, Matrix_L_C2);  // 13

        // regs[25] = XOR3_EPI32(reg8, regs[26], regs[27]);
        // regs[31] = XOR3_EPI32(regs[28], regs[29], regs[30]);
        // reg8 = XOR_EPI32(regs[25], regs[31]);

        // regs[31] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LA, Matrix_L_C2);  //
        // 01 regs[25] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LB, Matrix_L_C2);
        // // 10

        // regs[22] = XOR3_EPI32(reg9, regs[31], regs[28]);
        // regs[23] = XOR3_EPI32(regs[25], regs[30], regs[26]);
        // reg9 = XOR_EPI32(regs[22], regs[23]);

        // regs[26] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LA, Matrix_L_C2);  //
        // 02

        // regs[22] = XOR3_EPI32(reg10, regs[26], regs[30]);
        // regs[23] = XOR3_EPI32(regs[25], regs[31], regs[27]);
        // reg10 = XOR_EPI32(regs[22], regs[23]);

        // regs[24] = XOR3_EPI32(reg11, regs[29], regs[25]);
        // regs[22] = XOR3_EPI32(regs[27], regs[26], regs[28]);
        // reg11 = XOR_EPI32(regs[24], regs[22]);
        // =========== 3 ===========
        // load roundkey
        reg22 = VECTOR_SET1_EPI8((rk[i + 3] >> 24) & 0xff);
        reg23 = VECTOR_SET1_EPI8((rk[i + 3] >> 16) & 0xff);
        reg24 = VECTOR_SET1_EPI8((rk[i + 3] >> 8) & 0xff);
        reg25 = VECTOR_SET1_EPI8((rk[i + 3] >> 0) & 0xff);
        // xor
        reg26 = XOR_EPI32(reg22, reg0);
        reg27 = XOR_EPI32(reg23, reg1);
        reg28 = XOR_EPI32(reg24, reg2);
        reg29 = XOR_EPI32(reg25, reg3);

        reg22 = XOR3_EPI32(reg26, reg4, reg8);  // t0
        reg23 = XOR3_EPI32(reg27, reg5, reg9);  // t1
        reg24 = XOR3_EPI32(reg28, reg6, reg10); // t2
        reg25 = XOR3_EPI32(reg29, reg7, reg11); // t3

        // S + L
        reg26 = GF2_AFFINE_INV(reg22, reg_MATRIX_LA, Matrix_L_C2); // 00
        reg27 = GF2_AFFINE_INV(reg22, reg_MATRIX_LB, Matrix_L_C2); // 10

        reg28 = GF2_AFFINE_INV(reg23, reg_MATRIX_LA, Matrix_L_C2); // 01
        reg29 = GF2_AFFINE_INV(reg23, reg_MATRIX_LB, Matrix_L_C2); // 11

        reg30 = GF2_AFFINE_INV(reg24, reg_MATRIX_LA, Matrix_L_C2); // 02
        reg31 = GF2_AFFINE_INV(reg24, reg_MATRIX_LB, Matrix_L_C2); // 12

        reg22 = GF2_AFFINE_INV(reg25, reg_MATRIX_LA, Matrix_L_C2); // 03
        reg23 = GF2_AFFINE_INV(reg25, reg_MATRIX_LB, Matrix_L_C2); // 13

        reg24 = XOR3_EPI32(reg12, reg26, reg29); // 00 11
        reg25 = XOR3_EPI32(reg31, reg22, reg23); // 12 03 13
        reg12 = XOR_EPI32(reg24, reg25);

        reg24 = XOR3_EPI32(reg13, reg28, reg31); // 01 12
        reg25 = XOR3_EPI32(reg23, reg26, reg27); // 13 00 10
        reg13 = XOR_EPI32(reg24, reg25);

        reg24 = XOR3_EPI32(reg14, reg30, reg23); // 02 13
        reg25 = XOR3_EPI32(reg27, reg28, reg29); // 10 01 11
        reg14 = XOR_EPI32(reg24, reg25);

        reg24 = XOR3_EPI32(reg15, reg22, reg27); // 03 10
        reg25 = XOR3_EPI32(reg29, reg30, reg31); // 11 02 12
        reg15 = XOR_EPI32(reg24, reg25);

        // regs[26] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LA, Matrix_L_C2);  //
        // 00 regs[27] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LB, Matrix_L_C2);
        // // 11 regs[28] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LB,
        // Matrix_L_C2);  // 12 regs[29] = GF2_AFFINE_INV(regs[25],
        // reg_MATRIX_LA, Matrix_L_C2);  // 03 regs[30] =
        // GF2_AFFINE_INV(regs[25], reg_MATRIX_LB, Matrix_L_C2);  // 13

        // regs[25] = XOR3_EPI32(reg12, regs[26], regs[27]);
        // regs[31] = XOR3_EPI32(regs[28], regs[29], regs[30]);
        // reg12 = XOR_EPI32(regs[25], regs[31]);

        // regs[31] = GF2_AFFINE_INV(regs[23], reg_MATRIX_LA, Matrix_L_C2);  //
        // 01 regs[25] = GF2_AFFINE_INV(regs[22], reg_MATRIX_LB, Matrix_L_C2);
        // // 10

        // regs[22] = XOR3_EPI32(reg13, regs[31], regs[28]);
        // regs[23] = XOR3_EPI32(regs[25], regs[30], regs[26]);
        // reg13 = XOR_EPI32(regs[22], regs[23]);

        // regs[26] = GF2_AFFINE_INV(regs[24], reg_MATRIX_LA, Matrix_L_C2);  //
        // 02

        // regs[22] = XOR3_EPI32(reg14, regs[26], regs[30]);
        // regs[23] = XOR3_EPI32(regs[25], regs[31], regs[27]);
        // reg14 = XOR_EPI32(regs[22], regs[23]);

        // regs[24] = XOR3_EPI32(reg15, regs[29], regs[25]);
        // regs[22] = XOR3_EPI32(regs[27], regs[26], regs[28]);
        // reg15 = XOR_EPI32(regs[24], regs[22]);
    }
#undef reg0
#undef reg1
#undef reg2
#undef reg3
#undef reg4
#undef reg5
#undef reg6
#undef reg7
#undef reg8
#undef reg9
#undef reg10
#undef reg11
#undef reg12
#undef reg13
#undef reg14
#undef reg15
#define reg0  regs[0]
#define reg1  regs[1]
#define reg2  regs[2]
#define reg3  regs[3]
#define reg4  regs[4]
#define reg5  regs[5]
#define reg6  regs[6]
#define reg7  regs[7]
#define reg8  regs[8]
#define reg9  regs[9]
#define reg10 regs[10]
#define reg11 regs[11]
#define reg12 regs[12]
#define reg13 regs[13]
#define reg14 regs[14]
#define reg15 regs[15]
    {
        // ==============
        reg0  = GF2_AFFINE(reg0, reg_MATRIX_A1_INV, 0);
        reg1  = GF2_AFFINE(reg1, reg_MATRIX_A1_INV, 0);
        reg2  = GF2_AFFINE(reg2, reg_MATRIX_A1_INV, 0);
        reg3  = GF2_AFFINE(reg3, reg_MATRIX_A1_INV, 0);
        reg4  = GF2_AFFINE(reg4, reg_MATRIX_A1_INV, 0);
        reg5  = GF2_AFFINE(reg5, reg_MATRIX_A1_INV, 0);
        reg6  = GF2_AFFINE(reg6, reg_MATRIX_A1_INV, 0);
        reg7  = GF2_AFFINE(reg7, reg_MATRIX_A1_INV, 0);
        reg8  = GF2_AFFINE(reg8, reg_MATRIX_A1_INV, 0);
        reg9  = GF2_AFFINE(reg9, reg_MATRIX_A1_INV, 0);
        reg10 = GF2_AFFINE(reg10, reg_MATRIX_A1_INV, 0);
        reg11 = GF2_AFFINE(reg11, reg_MATRIX_A1_INV, 0);
        reg12 = GF2_AFFINE(reg12, reg_MATRIX_A1_INV, 0);
        reg13 = GF2_AFFINE(reg13, reg_MATRIX_A1_INV, 0);
        reg14 = GF2_AFFINE(reg14, reg_MATRIX_A1_INV, 0);
        reg15 = GF2_AFFINE(reg15, reg_MATRIX_A1_INV, 0);
        // pack
        reg22 = PACK_HI_EPI32(reg3, reg2);
        reg23 = PACK_HI_EPI32(reg1, reg0);
        reg24 = PACK_LO_EPI32(reg3, reg2);
        reg25 = PACK_LO_EPI32(reg1, reg0);

        reg0 = PACK_HI_EPI64(reg22, reg23);
        reg1 = PACK_LO_EPI64(reg22, reg23);
        reg2 = PACK_HI_EPI64(reg24, reg25);
        reg3 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg7, reg6);
        reg23 = PACK_HI_EPI32(reg5, reg4);
        reg24 = PACK_LO_EPI32(reg7, reg6);
        reg25 = PACK_LO_EPI32(reg5, reg4);

        reg4 = PACK_HI_EPI64(reg22, reg23);
        reg5 = PACK_LO_EPI64(reg22, reg23);
        reg6 = PACK_HI_EPI64(reg24, reg25);
        reg7 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg11, reg10);
        reg23 = PACK_HI_EPI32(reg9, reg8);
        reg24 = PACK_LO_EPI32(reg11, reg10);
        reg25 = PACK_LO_EPI32(reg9, reg8);

        reg8  = PACK_HI_EPI64(reg22, reg23);
        reg9  = PACK_LO_EPI64(reg22, reg23);
        reg10 = PACK_HI_EPI64(reg24, reg25);
        reg11 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg15, reg14);
        reg23 = PACK_HI_EPI32(reg13, reg12);
        reg24 = PACK_LO_EPI32(reg15, reg14);
        reg25 = PACK_LO_EPI32(reg13, reg12);

        reg12 = PACK_HI_EPI64(reg22, reg23);
        reg13 = PACK_LO_EPI64(reg22, reg23);
        reg14 = PACK_HI_EPI64(reg24, reg25);
        reg15 = PACK_LO_EPI64(reg24, reg25);
        // reshape
        reg0  = VECTOR_SHUFFLE_EPI8(reg0, reg_RESHAPE_EPI8);
        reg1  = VECTOR_SHUFFLE_EPI8(reg1, reg_RESHAPE_EPI8);
        reg2  = VECTOR_SHUFFLE_EPI8(reg2, reg_RESHAPE_EPI8);
        reg3  = VECTOR_SHUFFLE_EPI8(reg3, reg_RESHAPE_EPI8);
        reg4  = VECTOR_SHUFFLE_EPI8(reg4, reg_RESHAPE_EPI8);
        reg5  = VECTOR_SHUFFLE_EPI8(reg5, reg_RESHAPE_EPI8);
        reg6  = VECTOR_SHUFFLE_EPI8(reg6, reg_RESHAPE_EPI8);
        reg7  = VECTOR_SHUFFLE_EPI8(reg7, reg_RESHAPE_EPI8);
        reg8  = VECTOR_SHUFFLE_EPI8(reg8, reg_RESHAPE_EPI8);
        reg9  = VECTOR_SHUFFLE_EPI8(reg9, reg_RESHAPE_EPI8);
        reg10 = VECTOR_SHUFFLE_EPI8(reg10, reg_RESHAPE_EPI8);
        reg11 = VECTOR_SHUFFLE_EPI8(reg11, reg_RESHAPE_EPI8);
        reg12 = VECTOR_SHUFFLE_EPI8(reg12, reg_RESHAPE_EPI8);
        reg13 = VECTOR_SHUFFLE_EPI8(reg13, reg_RESHAPE_EPI8);
        reg14 = VECTOR_SHUFFLE_EPI8(reg14, reg_RESHAPE_EPI8);
        reg15 = VECTOR_SHUFFLE_EPI8(reg15, reg_RESHAPE_EPI8);
        // pack AND shuf

        reg22 = PACK_HI_EPI32(reg0, reg4);
        reg23 = PACK_HI_EPI32(reg8, reg12);
        reg24 = PACK_LO_EPI32(reg0, reg4);
        reg25 = PACK_LO_EPI32(reg8, reg12);

        reg0  = PACK_HI_EPI64(reg22, reg23);
        reg4  = PACK_LO_EPI64(reg22, reg23);
        reg8  = PACK_HI_EPI64(reg24, reg25);
        reg12 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg1, reg5);
        reg23 = PACK_HI_EPI32(reg9, reg13);
        reg24 = PACK_LO_EPI32(reg1, reg5);
        reg25 = PACK_LO_EPI32(reg9, reg13);

        reg1  = PACK_HI_EPI64(reg22, reg23);
        reg5  = PACK_LO_EPI64(reg22, reg23);
        reg9  = PACK_HI_EPI64(reg24, reg25);
        reg13 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg2, reg6);
        reg23 = PACK_HI_EPI32(reg10, reg14);
        reg24 = PACK_LO_EPI32(reg2, reg6);
        reg25 = PACK_LO_EPI32(reg10, reg14);

        reg2  = PACK_HI_EPI64(reg22, reg23);
        reg6  = PACK_LO_EPI64(reg22, reg23);
        reg10 = PACK_HI_EPI64(reg24, reg25);
        reg14 = PACK_LO_EPI64(reg24, reg25);

        reg22 = PACK_HI_EPI32(reg3, reg7);
        reg23 = PACK_HI_EPI32(reg11, reg15);
        reg24 = PACK_LO_EPI32(reg3, reg7);
        reg25 = PACK_LO_EPI32(reg11, reg15);

        reg3  = PACK_HI_EPI64(reg22, reg23);
        reg7  = PACK_LO_EPI64(reg22, reg23);
        reg11 = PACK_HI_EPI64(reg24, reg25);
        reg15 = PACK_LO_EPI64(reg24, reg25);

        // // shuffle endian
        // reg0 = VECTOR_SHUFFLE_EPI8(reg0, reg_SHUFFLE_ENDIAN);
        // reg4 = VECTOR_SHUFFLE_EPI8(reg4, reg_SHUFFLE_ENDIAN);
        // reg8 = VECTOR_SHUFFLE_EPI8(reg8, reg_SHUFFLE_ENDIAN);
        // reg12 = VECTOR_SHUFFLE_EPI8(reg12, reg_SHUFFLE_ENDIAN);

        // reg1 = VECTOR_SHUFFLE_EPI8(reg1, reg_SHUFFLE_ENDIAN);
        // reg5 = VECTOR_SHUFFLE_EPI8(reg5, reg_SHUFFLE_ENDIAN);
        // reg9 = VECTOR_SHUFFLE_EPI8(reg9, reg_SHUFFLE_ENDIAN);
        // reg13 = VECTOR_SHUFFLE_EPI8(reg13, reg_SHUFFLE_ENDIAN);

        // reg2 = VECTOR_SHUFFLE_EPI8(reg2, reg_SHUFFLE_ENDIAN);
        // reg6 = VECTOR_SHUFFLE_EPI8(reg6, reg_SHUFFLE_ENDIAN);
        // reg10 = VECTOR_SHUFFLE_EPI8(reg10, reg_SHUFFLE_ENDIAN);
        // reg14 = VECTOR_SHUFFLE_EPI8(reg14, reg_SHUFFLE_ENDIAN);

        // reg3 = VECTOR_SHUFFLE_EPI8(reg3, reg_SHUFFLE_ENDIAN);
        // reg7 = VECTOR_SHUFFLE_EPI8(reg7, reg_SHUFFLE_ENDIAN);
        // reg11 = VECTOR_SHUFFLE_EPI8(reg11, reg_SHUFFLE_ENDIAN);
        // reg15 = VECTOR_SHUFFLE_EPI8(reg15, reg_SHUFFLE_ENDIAN);
        // out
        VECTOR_STORE((vector *)out, reg0);
        VECTOR_STORE((vector *)out + 1, reg4);
        VECTOR_STORE((vector *)out + 2, reg8);
        VECTOR_STORE((vector *)out + 3, reg12);

        VECTOR_STORE((vector *)out + 4, reg1);
        VECTOR_STORE((vector *)out + 5, reg5);
        VECTOR_STORE((vector *)out + 6, reg9);
        VECTOR_STORE((vector *)out + 7, reg13);

        VECTOR_STORE((vector *)out + 8, reg2);
        VECTOR_STORE((vector *)out + 9, reg6);
        VECTOR_STORE((vector *)out + 10, reg10);
        VECTOR_STORE((vector *)out + 11, reg14);

        VECTOR_STORE((vector *)out + 12, reg3);
        VECTOR_STORE((vector *)out + 13, reg7);
        VECTOR_STORE((vector *)out + 14, reg11);
        VECTOR_STORE((vector *)out + 15, reg15);
    }
}

} // namespace sm4::internal::gong23_gfni_avx2::gfni

namespace sm4::internal::gong23_gfni_avx2 {

static inline std::uint32_t MEM_LOAD32BE(const void *src)
{
    return ((std::uint32_t)(((const std::uint8_t *)src)[0]) << 24) |
           ((std::uint32_t)(((const std::uint8_t *)src)[1]) << 16) |
           ((std::uint32_t)(((const std::uint8_t *)src)[2]) << 8) |
           ((std::uint32_t)(((const std::uint8_t *)src)[3]) << 0);
}

static inline void MEM_STORE32BE(void *dst, std::uint32_t a)
{
    ((std::uint8_t *)dst)[0] = ((std::uint32_t)a >> 24) & 0xFF;
    ((std::uint8_t *)dst)[1] = ((std::uint32_t)a >> 16) & 0xFF;
    ((std::uint8_t *)dst)[2] = ((std::uint32_t)a >> 8) & 0xFF;
    ((std::uint8_t *)dst)[3] = ((std::uint32_t)a >> 0) & 0xFF;
}

static inline std::uint32_t rotl(std::uint32_t n, int s)
{
    return (n << s) | (n >> (32 - s));
}

static const std::uint8_t SM4_SBOX[256] = {
    0xD6, 0x90, 0xE9, 0xFE, 0xCC, 0xE1, 0x3D, 0xB7, 0x16, 0xB6, 0x14, 0xC2,
    0x28, 0xFB, 0x2C, 0x05, 0x2B, 0x67, 0x9A, 0x76, 0x2A, 0xBE, 0x04, 0xC3,
    0xAA, 0x44, 0x13, 0x26, 0x49, 0x86, 0x06, 0x99, 0x9C, 0x42, 0x50, 0xF4,
    0x91, 0xEF, 0x98, 0x7A, 0x33, 0x54, 0x0B, 0x43, 0xED, 0xCF, 0xAC, 0x62,
    0xE4, 0xB3, 0x1C, 0xA9, 0xC9, 0x08, 0xE8, 0x95, 0x80, 0xDF, 0x94, 0xFA,
    0x75, 0x8F, 0x3F, 0xA6, 0x47, 0x07, 0xA7, 0xFC, 0xF3, 0x73, 0x17, 0xBA,
    0x83, 0x59, 0x3C, 0x19, 0xE6, 0x85, 0x4F, 0xA8, 0x68, 0x6B, 0x81, 0xB2,
    0x71, 0x64, 0xDA, 0x8B, 0xF8, 0xEB, 0x0F, 0x4B, 0x70, 0x56, 0x9D, 0x35,
    0x1E, 0x24, 0x0E, 0x5E, 0x63, 0x58, 0xD1, 0xA2, 0x25, 0x22, 0x7C, 0x3B,
    0x01, 0x21, 0x78, 0x87, 0xD4, 0x00, 0x46, 0x57, 0x9F, 0xD3, 0x27, 0x52,
    0x4C, 0x36, 0x02, 0xE7, 0xA0, 0xC4, 0xC8, 0x9E, 0xEA, 0xBF, 0x8A, 0xD2,
    0x40, 0xC7, 0x38, 0xB5, 0xA3, 0xF7, 0xF2, 0xCE, 0xF9, 0x61, 0x15, 0xA1,
    0xE0, 0xAE, 0x5D, 0xA4, 0x9B, 0x34, 0x1A, 0x55, 0xAD, 0x93, 0x32, 0x30,
    0xF5, 0x8C, 0xB1, 0xE3, 0x1D, 0xF6, 0xE2, 0x2E, 0x82, 0x66, 0xCA, 0x60,
    0xC0, 0x29, 0x23, 0xAB, 0x0D, 0x53, 0x4E, 0x6F, 0xD5, 0xDB, 0x37, 0x45,
    0xDE, 0xFD, 0x8E, 0x2F, 0x03, 0xFF, 0x6A, 0x72, 0x6D, 0x6C, 0x5B, 0x51,
    0x8D, 0x1B, 0xAF, 0x92, 0xBB, 0xDD, 0xBC, 0x7F, 0x11, 0xD9, 0x5C, 0x41,
    0x1F, 0x10, 0x5A, 0xD8, 0x0A, 0xC1, 0x31, 0x88, 0xA5, 0xCD, 0x7B, 0xBD,
    0x2D, 0x74, 0xD0, 0x12, 0xB8, 0xE5, 0xB4, 0xB0, 0x89, 0x69, 0x97, 0x4A,
    0x0C, 0x96, 0x77, 0x7E, 0x65, 0xB9, 0xF1, 0x09, 0xC5, 0x6E, 0xC6, 0x84,
    0x18, 0xF0, 0x7D, 0xEC, 0x3A, 0xDC, 0x4D, 0x20, 0x79, 0xEE, 0x5F, 0x3E,
    0xD7, 0xCB, 0x39, 0x48,
};

static const std::uint32_t FK[4] = {
    0xa3b1bac6,
    0x56aa3350,
    0x677d9197,
    0xb27022dc,
};

static const std::uint32_t CK[32] = {
    0x00070e15, 0x1c232a31, 0x383f464d, 0x545b6269, 0x70777e85, 0x8c939aa1,
    0xa8afb6bd, 0xc4cbd2d9, 0xe0e7eef5, 0xfc030a11, 0x181f262d, 0x343b4249,
    0x50575e65, 0x6c737a81, 0x888f969d, 0xa4abb2b9, 0xc0c7ced5, 0xdce3eaf1,
    0xf8ff060d, 0x141b2229, 0x30373e45, 0x4c535a61, 0x686f767d, 0x848b9299,
    0xa0a7aeb5, 0xbcc3cad1, 0xd8dfe6ed, 0xf4fb0209, 0x10171e25, 0x2c333a41,
    0x484f565d, 0x646b7279,
};

/**
 * @brief                      SM4 key schedule
 * @param[out] round_key       32-dword round key
 * @param[in] user_key         16-byte secret key
 * @param[in] enc              encryption(1) / decrytion(0)
 */
static void sm4_key_init(std::uint32_t      round_key[32],
                         const std::uint8_t user_key[16],
                         int                enc) noexcept
{
    std::uint32_t k[4], tmp;
    // load key as big endian
    k[0] = MEM_LOAD32BE(user_key + 0) ^ FK[0];
    k[1] = MEM_LOAD32BE(user_key + 4) ^ FK[1];
    k[2] = MEM_LOAD32BE(user_key + 8) ^ FK[2];
    k[3] = MEM_LOAD32BE(user_key + 12) ^ FK[3];
    // 32 round
    int pos = (enc) ? 0 : 31, step = (enc) ? 1 : -1;
    for (int i = 0; i < 32; i++)
    {
        // Xor
        tmp = k[1] ^ k[2] ^ k[3] ^ CK[i];
        // SBox
        tmp = (SM4_SBOX[(tmp >> 24) & 0xFF] << 24) |
              (SM4_SBOX[(tmp >> 16) & 0xFF] << 16) |
              (SM4_SBOX[(tmp >> 8) & 0xFF] << 8) |
              (SM4_SBOX[(tmp >> 0) & 0xFF] << 0);
        // L
        round_key[pos] = k[0] ^ tmp ^ rotl(tmp, 13) ^ rotl(tmp, 23);

        k[0] = k[1];
        k[1] = k[2];
        k[2] = k[3];
        k[3] = round_key[pos];

        pos += step;
    }
}

/**
 * @brief                      SM4 round function, X0=X0^T(X1^X2^X3^RK)
 * @param[in,out] X0           dword data
 * @param[in] X1               dword data
 * @param[in] X2               dword data
 * @param[in] X3               dword data
 * @param[in] RK               dword encryption/decryption round key
 */
#define SM4_ROUND(X0, X1, X2, X3, RK)                                   \
    do                                                                  \
    {                                                                   \
        std::uint32_t tmp;                                              \
        tmp = X1 ^ X2 ^ X3 ^ RK;                                        \
        tmp = (SM4_SBOX[(tmp >> 24) & 0xFF] << 24) |                    \
              (SM4_SBOX[(tmp >> 16) & 0xFF] << 16) |                    \
              (SM4_SBOX[(tmp >> 8) & 0xFF] << 8) |                      \
              (SM4_SBOX[(tmp >> 0) & 0xFF] << 0);                       \
        X0  = X0 ^ tmp ^ rotl(tmp, 2) ^ rotl(tmp, 10) ^ rotl(tmp, 18) ^ \
              rotl(tmp, 24);                                            \
    } while (0)

/**
 * @brief                      SM4 block encryption/decryption
 * @param[in] round_key        32-dword encryption/decryption round key
 * @param[out] out             16-byte output block
 * @param[in] in               16-byte input block
 */
static void sm4_compute_block(const std::uint32_t round_key[32],
                              std::uint8_t        out[16],
                              const std::uint8_t  in[16]) noexcept
{
    std::uint32_t x[4];
    // load input as big endian
    x[0] = MEM_LOAD32BE(in + 0);
    x[1] = MEM_LOAD32BE(in + 4);
    x[2] = MEM_LOAD32BE(in + 8);
    x[3] = MEM_LOAD32BE(in + 12);
    // 32 round
    for (int i = 0; i < 32; i += 4)
    {
        SM4_ROUND(x[0], x[1], x[2], x[3], round_key[i]);
        SM4_ROUND(x[1], x[2], x[3], x[0], round_key[i + 1]);
        SM4_ROUND(x[2], x[3], x[0], x[1], round_key[i + 2]);
        SM4_ROUND(x[3], x[0], x[1], x[2], round_key[i + 3]);
    }
    // reverse, and store output as big endian
    MEM_STORE32BE(out, x[3]);
    MEM_STORE32BE(out + 4, x[2]);
    MEM_STORE32BE(out + 8, x[1]);
    MEM_STORE32BE(out + 12, x[0]);
}

void sm4_enc_key_init(SM4Context *ctx, const std::uint8_t user_key[16]) noexcept
{
    sm4_key_init(ctx->round_key, user_key, 1);
}

void sm4_dec_key_init(SM4Context *ctx, const std::uint8_t user_key[16]) noexcept
{
    sm4_key_init(ctx->round_key, user_key, 0);
}

void sm4_enc_block(const SM4Context  *ctx,
                   std::uint8_t       ciphertext[16],
                   const std::uint8_t plaintext[16]) noexcept
{
    sm4_enc_blocks(ctx, ciphertext, plaintext, 1);
}

void sm4_dec_block(const SM4Context  *ctx,
                   std::uint8_t       plaintext[16],
                   const std::uint8_t ciphertext[16]) noexcept
{
    sm4_dec_blocks(ctx, plaintext, ciphertext, 1);
}

void sm4_enc_blocks(const SM4Context   *ctx,
                    std::uint8_t       *ciphertext,
                    const std::uint8_t *plaintext,
                    std::size_t         block_num) noexcept
{
    while (block_num >= 32)
    {
        gfni::sm4_gfni_v2_avx2_crypt(ctx->round_key, ciphertext, plaintext);
        ciphertext += 32 * 16, plaintext += 32 * 16, block_num -= 32;
    }
    while (block_num >= 8)
    {
        gfni::sm4_gong23_gfni_avx2_crypt(ctx->round_key, ciphertext, plaintext);
        ciphertext += 8 * 16, plaintext += 8 * 16, block_num -= 8;
    }
    while (block_num)
    {
        sm4_compute_block(ctx->round_key, ciphertext, plaintext);
        ciphertext += 16, plaintext += 16, block_num -= 1;
    }
}

void sm4_dec_blocks(const SM4Context   *ctx,
                    std::uint8_t       *plaintext,
                    const std::uint8_t *ciphertext,
                    std::size_t         block_num) noexcept
{
    while (block_num >= 32)
    {
        gfni::sm4_gfni_v2_avx2_crypt(ctx->round_key, plaintext, ciphertext);
        ciphertext += 32 * 16, plaintext += 32 * 16, block_num -= 32;
    }
    while (block_num >= 8)
    {
        gfni::sm4_gong23_gfni_avx2_crypt(ctx->round_key, plaintext, ciphertext);
        ciphertext += 8 * 16, plaintext += 8 * 16, block_num -= 8;
    }
    while (block_num)
    {
        sm4_compute_block(ctx->round_key, plaintext, ciphertext);
        ciphertext += 16, plaintext += 16, block_num -= 1;
    }
}

} // namespace sm4::internal::gong23_gfni_avx2

#endif
