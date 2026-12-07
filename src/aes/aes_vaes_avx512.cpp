#if defined(SUPPORT_AES_VAES_AVX512)

#include "aes_vaes_avx512.h"

#include <immintrin.h>

namespace aes::internal::vaes_avx512 {

#define _mm_shuffle_epi64(a, b, imm8) \
    _mm_castpd_si128(                 \
        _mm_shuffle_pd(_mm_castsi128_pd(a), _mm_castsi128_pd(b), imm8))

/**
 * Starting from here, until the next similar comment declaration.
 * the code is
 * "derived from Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp"
 */

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static inline __m128i AES_128_ASSIST(__m128i temp1, __m128i temp2) noexcept
{
    __m128i temp3;
    temp2 = _mm_shuffle_epi32(temp2, 0xff);
    temp3 = _mm_slli_si128(temp1, 0x4);
    temp1 = _mm_xor_si128(temp1, temp3);
    temp3 = _mm_slli_si128(temp3, 0x4);
    temp1 = _mm_xor_si128(temp1, temp3);
    temp3 = _mm_slli_si128(temp3, 0x4);
    temp1 = _mm_xor_si128(temp1, temp3);
    temp1 = _mm_xor_si128(temp1, temp2);
    return temp1;
}

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static void AES_128_Key_Expansion(const unsigned char* userkey,
                                  unsigned char*       key) noexcept
{
    __m128i  temp1, temp2;
    __m128i* Key_Schedule = (__m128i*)key;

    temp1            = _mm_loadu_si128((const __m128i*)userkey);
    Key_Schedule[0]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x1);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[1]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x2);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[2]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x4);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[3]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x8);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[4]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x10);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[5]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x20);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[6]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x40);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[7]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x80);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[8]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x1b);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[9]  = temp1;
    temp2            = _mm_aeskeygenassist_si128(temp1, 0x36);
    temp1            = AES_128_ASSIST(temp1, temp2);
    Key_Schedule[10] = temp1;
}

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static inline void KEY_192_ASSIST(__m128i* temp1,
                                  __m128i* temp2,
                                  __m128i* temp3) noexcept
{
    __m128i temp4;
    *temp2 = _mm_shuffle_epi32(*temp2, 0x55);
    temp4  = _mm_slli_si128(*temp1, 0x4);
    *temp1 = _mm_xor_si128(*temp1, temp4);
    temp4  = _mm_slli_si128(temp4, 0x4);
    *temp1 = _mm_xor_si128(*temp1, temp4);
    temp4  = _mm_slli_si128(temp4, 0x4);
    *temp1 = _mm_xor_si128(*temp1, temp4);
    *temp1 = _mm_xor_si128(*temp1, *temp2);
    *temp2 = _mm_shuffle_epi32(*temp1, 0xff);
    temp4  = _mm_slli_si128(*temp3, 0x4);
    *temp3 = _mm_xor_si128(*temp3, temp4);
    *temp3 = _mm_xor_si128(*temp3, *temp2);
}

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static void AES_192_Key_Expansion(const unsigned char* userkey,
                                  unsigned char*       key) noexcept
{
    __m128i  temp1, temp2, temp3;
    __m128i* Key_Schedule = (__m128i*)key;
    temp1                 = _mm_loadu_si128((const __m128i*)userkey);
    temp3                 = _mm_loadu_si128((const __m128i*)(userkey + 16));
    Key_Schedule[0]       = temp1;
    Key_Schedule[1]       = temp3;
    temp2                 = _mm_aeskeygenassist_si128(temp3, 0x1);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[1] = _mm_shuffle_epi64(Key_Schedule[1], temp1, 0);
    Key_Schedule[2] = _mm_shuffle_epi64(temp1, temp3, 1);
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x2);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[3] = temp1;
    Key_Schedule[4] = temp3;
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x4);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[4] = _mm_shuffle_epi64(Key_Schedule[4], temp1, 0);
    Key_Schedule[5] = _mm_shuffle_epi64(temp1, temp3, 1);
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x8);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[6] = temp1;
    Key_Schedule[7] = temp3;
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x10);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[7] = _mm_shuffle_epi64(Key_Schedule[7], temp1, 0);
    Key_Schedule[8] = _mm_shuffle_epi64(temp1, temp3, 1);
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x20);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[9]  = temp1;
    Key_Schedule[10] = temp3;
    temp2            = _mm_aeskeygenassist_si128(temp3, 0x40);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[10] = _mm_shuffle_epi64(Key_Schedule[10], temp1, 0);
    Key_Schedule[11] = _mm_shuffle_epi64(temp1, temp3, 1);
    temp2            = _mm_aeskeygenassist_si128(temp3, 0x80);
    KEY_192_ASSIST(&temp1, &temp2, &temp3);
    Key_Schedule[12] = temp1;
}

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static inline void KEY_256_ASSIST_1(__m128i* temp1, __m128i* temp2) noexcept
{
    __m128i temp4;
    *temp2 = _mm_shuffle_epi32(*temp2, 0xff);
    temp4  = _mm_slli_si128(*temp1, 0x4);
    *temp1 = _mm_xor_si128(*temp1, temp4);
    temp4  = _mm_slli_si128(temp4, 0x4);
    *temp1 = _mm_xor_si128(*temp1, temp4);
    temp4  = _mm_slli_si128(temp4, 0x4);
    *temp1 = _mm_xor_si128(*temp1, temp4);
    *temp1 = _mm_xor_si128(*temp1, *temp2);
}

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static inline void KEY_256_ASSIST_2(__m128i* temp1, __m128i* temp3) noexcept
{
    __m128i temp2, temp4;
    temp4  = _mm_aeskeygenassist_si128(*temp1, 0x0);
    temp2  = _mm_shuffle_epi32(temp4, 0xaa);
    temp4  = _mm_slli_si128(*temp3, 0x4);
    *temp3 = _mm_xor_si128(*temp3, temp4);
    temp4  = _mm_slli_si128(temp4, 0x4);
    *temp3 = _mm_xor_si128(*temp3, temp4);
    temp4  = _mm_slli_si128(temp4, 0x4);
    *temp3 = _mm_xor_si128(*temp3, temp4);
    *temp3 = _mm_xor_si128(*temp3, temp2);
}

/**
 * MIT License. Copyright (c) 2023 Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp
 */
static void AES_256_Key_Expansion(const unsigned char* userkey,
                                  unsigned char*       key) noexcept
{
    __m128i  temp1, temp2, temp3;
    __m128i* Key_Schedule = (__m128i*)key;
    temp1                 = _mm_loadu_si128((const __m128i*)userkey);
    temp3                 = _mm_loadu_si128((const __m128i*)(userkey + 16));
    Key_Schedule[0]       = temp1;
    Key_Schedule[1]       = temp3;
    temp2                 = _mm_aeskeygenassist_si128(temp3, 0x01);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[2] = temp1;
    KEY_256_ASSIST_2(&temp1, &temp3);
    Key_Schedule[3] = temp3;
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x02);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[4] = temp1;
    KEY_256_ASSIST_2(&temp1, &temp3);
    Key_Schedule[5] = temp3;
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x04);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[6] = temp1;
    KEY_256_ASSIST_2(&temp1, &temp3);
    Key_Schedule[7] = temp3;
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x08);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[8] = temp1;
    KEY_256_ASSIST_2(&temp1, &temp3);
    Key_Schedule[9] = temp3;
    temp2           = _mm_aeskeygenassist_si128(temp3, 0x10);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[10] = temp1;
    KEY_256_ASSIST_2(&temp1, &temp3);
    Key_Schedule[11] = temp3;
    temp2            = _mm_aeskeygenassist_si128(temp3, 0x20);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[12] = temp1;
    KEY_256_ASSIST_2(&temp1, &temp3);
    Key_Schedule[13] = temp3;
    temp2            = _mm_aeskeygenassist_si128(temp3, 0x40);
    KEY_256_ASSIST_1(&temp1, &temp2);
    Key_Schedule[14] = temp1;
}

/**
 * Ending here, to the previous similar comment declaration.
 * the code is
 * "derived from Jubal Mordecai Velasco,
 * https://github.com/mrdcvlsc/AES/blob/main/AES.hpp"
 */

void aes128_enc_key_init(std::uint8_t       round_key[11 * 16],
                         const std::uint8_t user_key[16]) noexcept
{
    __m128i rk[11];
    AES_128_Key_Expansion(user_key, (unsigned char*)rk);
    _mm_storeu_si128((__m128i*)(round_key + 0 * 16), rk[0]);
    _mm_storeu_si128((__m128i*)(round_key + 1 * 16), rk[1]);
    _mm_storeu_si128((__m128i*)(round_key + 2 * 16), rk[2]);
    _mm_storeu_si128((__m128i*)(round_key + 3 * 16), rk[3]);
    _mm_storeu_si128((__m128i*)(round_key + 4 * 16), rk[4]);
    _mm_storeu_si128((__m128i*)(round_key + 5 * 16), rk[5]);
    _mm_storeu_si128((__m128i*)(round_key + 6 * 16), rk[6]);
    _mm_storeu_si128((__m128i*)(round_key + 7 * 16), rk[7]);
    _mm_storeu_si128((__m128i*)(round_key + 8 * 16), rk[8]);
    _mm_storeu_si128((__m128i*)(round_key + 9 * 16), rk[9]);
    _mm_storeu_si128((__m128i*)(round_key + 10 * 16), rk[10]);
}

void aes128_dec_key_init(std::uint8_t       round_key[11 * 16],
                         const std::uint8_t user_key[16]) noexcept
{
    __m128i rk[11];
    AES_128_Key_Expansion(user_key, (unsigned char*)rk);
    _mm_storeu_si128((__m128i*)(round_key + 0 * 16), rk[10]);
    _mm_storeu_si128((__m128i*)(round_key + 1 * 16), _mm_aesimc_si128(rk[9]));
    _mm_storeu_si128((__m128i*)(round_key + 2 * 16), _mm_aesimc_si128(rk[8]));
    _mm_storeu_si128((__m128i*)(round_key + 3 * 16), _mm_aesimc_si128(rk[7]));
    _mm_storeu_si128((__m128i*)(round_key + 4 * 16), _mm_aesimc_si128(rk[6]));
    _mm_storeu_si128((__m128i*)(round_key + 5 * 16), _mm_aesimc_si128(rk[5]));
    _mm_storeu_si128((__m128i*)(round_key + 6 * 16), _mm_aesimc_si128(rk[4]));
    _mm_storeu_si128((__m128i*)(round_key + 7 * 16), _mm_aesimc_si128(rk[3]));
    _mm_storeu_si128((__m128i*)(round_key + 8 * 16), _mm_aesimc_si128(rk[2]));
    _mm_storeu_si128((__m128i*)(round_key + 9 * 16), _mm_aesimc_si128(rk[1]));
    _mm_storeu_si128((__m128i*)(round_key + 10 * 16), rk[0]);
}

void aes192_enc_key_init(std::uint8_t       round_key[13 * 16],
                         const std::uint8_t user_key[24]) noexcept
{
    __m128i rk[13];
    AES_192_Key_Expansion(user_key, (unsigned char*)rk);
    _mm_storeu_si128((__m128i*)(round_key + 0 * 16), rk[0]);
    _mm_storeu_si128((__m128i*)(round_key + 1 * 16), rk[1]);
    _mm_storeu_si128((__m128i*)(round_key + 2 * 16), rk[2]);
    _mm_storeu_si128((__m128i*)(round_key + 3 * 16), rk[3]);
    _mm_storeu_si128((__m128i*)(round_key + 4 * 16), rk[4]);
    _mm_storeu_si128((__m128i*)(round_key + 5 * 16), rk[5]);
    _mm_storeu_si128((__m128i*)(round_key + 6 * 16), rk[6]);
    _mm_storeu_si128((__m128i*)(round_key + 7 * 16), rk[7]);
    _mm_storeu_si128((__m128i*)(round_key + 8 * 16), rk[8]);
    _mm_storeu_si128((__m128i*)(round_key + 9 * 16), rk[9]);
    _mm_storeu_si128((__m128i*)(round_key + 10 * 16), rk[10]);
    _mm_storeu_si128((__m128i*)(round_key + 11 * 16), rk[11]);
    _mm_storeu_si128((__m128i*)(round_key + 12 * 16), rk[12]);
}

void aes192_dec_key_init(std::uint8_t       round_key[13 * 16],
                         const std::uint8_t user_key[24]) noexcept
{
    __m128i rk[13];
    AES_192_Key_Expansion(user_key, (unsigned char*)rk);
    _mm_storeu_si128((__m128i*)(round_key + 0 * 16), rk[12]);
    _mm_storeu_si128((__m128i*)(round_key + 1 * 16), _mm_aesimc_si128(rk[11]));
    _mm_storeu_si128((__m128i*)(round_key + 2 * 16), _mm_aesimc_si128(rk[10]));
    _mm_storeu_si128((__m128i*)(round_key + 3 * 16), _mm_aesimc_si128(rk[9]));
    _mm_storeu_si128((__m128i*)(round_key + 4 * 16), _mm_aesimc_si128(rk[8]));
    _mm_storeu_si128((__m128i*)(round_key + 5 * 16), _mm_aesimc_si128(rk[7]));
    _mm_storeu_si128((__m128i*)(round_key + 6 * 16), _mm_aesimc_si128(rk[6]));
    _mm_storeu_si128((__m128i*)(round_key + 7 * 16), _mm_aesimc_si128(rk[5]));
    _mm_storeu_si128((__m128i*)(round_key + 8 * 16), _mm_aesimc_si128(rk[4]));
    _mm_storeu_si128((__m128i*)(round_key + 9 * 16), _mm_aesimc_si128(rk[3]));
    _mm_storeu_si128((__m128i*)(round_key + 10 * 16), _mm_aesimc_si128(rk[2]));
    _mm_storeu_si128((__m128i*)(round_key + 11 * 16), _mm_aesimc_si128(rk[1]));
    _mm_storeu_si128((__m128i*)(round_key + 12 * 16), rk[0]);
}

void aes256_enc_key_init(std::uint8_t       round_key[15 * 16],
                         const std::uint8_t user_key[32]) noexcept
{
    __m128i rk[15];
    AES_256_Key_Expansion(user_key, (unsigned char*)rk);
    _mm_storeu_si128((__m128i*)(round_key + 0 * 16), rk[0]);
    _mm_storeu_si128((__m128i*)(round_key + 1 * 16), rk[1]);
    _mm_storeu_si128((__m128i*)(round_key + 2 * 16), rk[2]);
    _mm_storeu_si128((__m128i*)(round_key + 3 * 16), rk[3]);
    _mm_storeu_si128((__m128i*)(round_key + 4 * 16), rk[4]);
    _mm_storeu_si128((__m128i*)(round_key + 5 * 16), rk[5]);
    _mm_storeu_si128((__m128i*)(round_key + 6 * 16), rk[6]);
    _mm_storeu_si128((__m128i*)(round_key + 7 * 16), rk[7]);
    _mm_storeu_si128((__m128i*)(round_key + 8 * 16), rk[8]);
    _mm_storeu_si128((__m128i*)(round_key + 9 * 16), rk[9]);
    _mm_storeu_si128((__m128i*)(round_key + 10 * 16), rk[10]);
    _mm_storeu_si128((__m128i*)(round_key + 11 * 16), rk[11]);
    _mm_storeu_si128((__m128i*)(round_key + 12 * 16), rk[12]);
    _mm_storeu_si128((__m128i*)(round_key + 13 * 16), rk[13]);
    _mm_storeu_si128((__m128i*)(round_key + 14 * 16), rk[14]);
}

void aes256_dec_key_init(std::uint8_t       round_key[15 * 16],
                         const std::uint8_t user_key[32]) noexcept
{
    __m128i rk[15];
    AES_256_Key_Expansion(user_key, (unsigned char*)rk);
    _mm_storeu_si128((__m128i*)(round_key + 0 * 16), rk[14]);
    _mm_storeu_si128((__m128i*)(round_key + 1 * 16), _mm_aesimc_si128(rk[13]));
    _mm_storeu_si128((__m128i*)(round_key + 2 * 16), _mm_aesimc_si128(rk[12]));
    _mm_storeu_si128((__m128i*)(round_key + 3 * 16), _mm_aesimc_si128(rk[11]));
    _mm_storeu_si128((__m128i*)(round_key + 4 * 16), _mm_aesimc_si128(rk[10]));
    _mm_storeu_si128((__m128i*)(round_key + 5 * 16), _mm_aesimc_si128(rk[9]));
    _mm_storeu_si128((__m128i*)(round_key + 6 * 16), _mm_aesimc_si128(rk[8]));
    _mm_storeu_si128((__m128i*)(round_key + 7 * 16), _mm_aesimc_si128(rk[7]));
    _mm_storeu_si128((__m128i*)(round_key + 8 * 16), _mm_aesimc_si128(rk[6]));
    _mm_storeu_si128((__m128i*)(round_key + 9 * 16), _mm_aesimc_si128(rk[5]));
    _mm_storeu_si128((__m128i*)(round_key + 10 * 16), _mm_aesimc_si128(rk[4]));
    _mm_storeu_si128((__m128i*)(round_key + 11 * 16), _mm_aesimc_si128(rk[3]));
    _mm_storeu_si128((__m128i*)(round_key + 12 * 16), _mm_aesimc_si128(rk[2]));
    _mm_storeu_si128((__m128i*)(round_key + 13 * 16), _mm_aesimc_si128(rk[1]));
    _mm_storeu_si128((__m128i*)(round_key + 14 * 16), rk[0]);
}

void aes128_enc_blocks(const std::uint8_t  round_key[11 * 16],
                       std::uint8_t*       ciphertext,
                       const std::uint8_t* plaintext,
                       std::size_t         block_num) noexcept
{
    __m512i rki[11];
    rki[0] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 0 * 16)));
    rki[1] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 1 * 16)));
    rki[2] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 2 * 16)));
    rki[3] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 3 * 16)));
    rki[4] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 4 * 16)));
    rki[5] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 5 * 16)));
    rki[6] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 6 * 16)));
    rki[7] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 7 * 16)));
    rki[8] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 8 * 16)));
    rki[9] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 9 * 16)));
    rki[10] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 10 * 16)));

    while (block_num >= 64)
    {
        __m512i state[16];
        state[0]  = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1]  = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2]  = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3]  = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[4]  = _mm512_loadu_si512((const void*)(plaintext + 4 * 64));
        state[5]  = _mm512_loadu_si512((const void*)(plaintext + 5 * 64));
        state[6]  = _mm512_loadu_si512((const void*)(plaintext + 6 * 64));
        state[7]  = _mm512_loadu_si512((const void*)(plaintext + 7 * 64));
        state[8]  = _mm512_loadu_si512((const void*)(plaintext + 8 * 64));
        state[9]  = _mm512_loadu_si512((const void*)(plaintext + 9 * 64));
        state[10] = _mm512_loadu_si512((const void*)(plaintext + 10 * 64));
        state[11] = _mm512_loadu_si512((const void*)(plaintext + 11 * 64));
        state[12] = _mm512_loadu_si512((const void*)(plaintext + 12 * 64));
        state[13] = _mm512_loadu_si512((const void*)(plaintext + 13 * 64));
        state[14] = _mm512_loadu_si512((const void*)(plaintext + 14 * 64));
        state[15] = _mm512_loadu_si512((const void*)(plaintext + 15 * 64));
        state[0]  = _mm512_xor_si512(state[0], rki[0]);
        state[1]  = _mm512_xor_si512(state[1], rki[0]);
        state[2]  = _mm512_xor_si512(state[2], rki[0]);
        state[3]  = _mm512_xor_si512(state[3], rki[0]);
        state[4]  = _mm512_xor_si512(state[4], rki[0]);
        state[5]  = _mm512_xor_si512(state[5], rki[0]);
        state[6]  = _mm512_xor_si512(state[6], rki[0]);
        state[7]  = _mm512_xor_si512(state[7], rki[0]);
        state[8]  = _mm512_xor_si512(state[8], rki[0]);
        state[9]  = _mm512_xor_si512(state[9], rki[0]);
        state[10] = _mm512_xor_si512(state[10], rki[0]);
        state[11] = _mm512_xor_si512(state[11], rki[0]);
        state[12] = _mm512_xor_si512(state[12], rki[0]);
        state[13] = _mm512_xor_si512(state[13], rki[0]);
        state[14] = _mm512_xor_si512(state[14], rki[0]);
        state[15] = _mm512_xor_si512(state[15], rki[0]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[1]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[1]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[1]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[1]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[1]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[1]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[1]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[1]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[1]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[1]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[1]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[1]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[1]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[2]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[2]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[2]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[2]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[2]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[2]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[2]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[2]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[2]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[2]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[2]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[2]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[2]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[3]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[3]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[3]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[3]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[3]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[3]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[3]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[3]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[3]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[3]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[3]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[3]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[3]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[4]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[4]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[4]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[4]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[4]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[4]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[4]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[4]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[4]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[4]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[4]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[4]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[4]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[5]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[5]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[5]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[5]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[5]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[5]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[5]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[5]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[5]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[5]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[5]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[5]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[5]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[6]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[6]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[6]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[6]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[6]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[6]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[6]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[6]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[6]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[6]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[6]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[6]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[6]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[7]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[7]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[7]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[7]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[7]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[7]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[7]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[7]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[7]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[7]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[7]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[7]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[7]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[8]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[8]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[8]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[8]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[8]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[8]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[8]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[8]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[8]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[8]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[8]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[8]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[8]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[9]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[9]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[9]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[9]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[9]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[9]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[9]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[9]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[9]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[9]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[9]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[9]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[9]);

        state[0]  = _mm512_aesenclast_epi128(state[0], rki[10]);
        state[1]  = _mm512_aesenclast_epi128(state[1], rki[10]);
        state[2]  = _mm512_aesenclast_epi128(state[2], rki[10]);
        state[3]  = _mm512_aesenclast_epi128(state[3], rki[10]);
        state[4]  = _mm512_aesenclast_epi128(state[4], rki[10]);
        state[5]  = _mm512_aesenclast_epi128(state[5], rki[10]);
        state[6]  = _mm512_aesenclast_epi128(state[6], rki[10]);
        state[7]  = _mm512_aesenclast_epi128(state[7], rki[10]);
        state[8]  = _mm512_aesenclast_epi128(state[8], rki[10]);
        state[9]  = _mm512_aesenclast_epi128(state[9], rki[10]);
        state[10] = _mm512_aesenclast_epi128(state[10], rki[10]);
        state[11] = _mm512_aesenclast_epi128(state[11], rki[10]);
        state[12] = _mm512_aesenclast_epi128(state[12], rki[10]);
        state[13] = _mm512_aesenclast_epi128(state[13], rki[10]);
        state[14] = _mm512_aesenclast_epi128(state[14], rki[10]);
        state[15] = _mm512_aesenclast_epi128(state[15], rki[10]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(ciphertext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(ciphertext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(ciphertext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(ciphertext + 7 * 64), state[7]);
        _mm512_storeu_si512((void*)(ciphertext + 8 * 64), state[8]);
        _mm512_storeu_si512((void*)(ciphertext + 9 * 64), state[9]);
        _mm512_storeu_si512((void*)(ciphertext + 10 * 64), state[10]);
        _mm512_storeu_si512((void*)(ciphertext + 11 * 64), state[11]);
        _mm512_storeu_si512((void*)(ciphertext + 12 * 64), state[12]);
        _mm512_storeu_si512((void*)(ciphertext + 13 * 64), state[13]);
        _mm512_storeu_si512((void*)(ciphertext + 14 * 64), state[14]);
        _mm512_storeu_si512((void*)(ciphertext + 15 * 64), state[15]);

        ciphertext += 64 * 16, plaintext += 64 * 16, block_num -= 64;
    }

    while (block_num >= 32)
    {
        __m512i state[8];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[4] = _mm512_loadu_si512((const void*)(plaintext + 4 * 64));
        state[5] = _mm512_loadu_si512((const void*)(plaintext + 5 * 64));
        state[6] = _mm512_loadu_si512((const void*)(plaintext + 6 * 64));
        state[7] = _mm512_loadu_si512((const void*)(plaintext + 7 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);
        state[4] = _mm512_xor_si512(state[4], rki[0]);
        state[5] = _mm512_xor_si512(state[5], rki[0]);
        state[6] = _mm512_xor_si512(state[6], rki[0]);
        state[7] = _mm512_xor_si512(state[7], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[1]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[1]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[1]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[1]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[2]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[2]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[2]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[2]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[3]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[3]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[3]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[3]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[4]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[4]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[4]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[4]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[5]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[5]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[5]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[5]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[6]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[6]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[6]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[6]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[7]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[7]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[7]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[7]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[8]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[8]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[8]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[8]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[9]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[9]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[9]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[9]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[9]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[10]);
        state[2] = _mm512_aesenclast_epi128(state[2], rki[10]);
        state[3] = _mm512_aesenclast_epi128(state[3], rki[10]);
        state[4] = _mm512_aesenclast_epi128(state[4], rki[10]);
        state[5] = _mm512_aesenclast_epi128(state[5], rki[10]);
        state[6] = _mm512_aesenclast_epi128(state[6], rki[10]);
        state[7] = _mm512_aesenclast_epi128(state[7], rki[10]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(ciphertext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(ciphertext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(ciphertext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(ciphertext + 7 * 64), state[7]);

        ciphertext += 32 * 16, plaintext += 32 * 16, block_num -= 32;
    }

    while (block_num >= 16)
    {
        __m512i state[4];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[9]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[10]);
        state[2] = _mm512_aesenclast_epi128(state[2], rki[10]);
        state[3] = _mm512_aesenclast_epi128(state[3], rki[10]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);

        ciphertext += 16 * 16, plaintext += 16 * 16, block_num -= 16;
    }

    while (block_num >= 8)
    {
        __m512i state[2];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[10]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);

        ciphertext += 8 * 16, plaintext += 8 * 16, block_num -= 8;
    }

    while (block_num >= 4)
    {
        __m512i state[1];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[10]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);

        ciphertext += 4 * 16, plaintext += 4 * 16, block_num -= 4;
    }

    while (block_num != 0)
    {
        __m128i state = _mm_loadu_si128((const __m128i*)plaintext);
        state         = _mm_xor_si128(state, _mm512_castsi512_si128(rki[0]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[1]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[2]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[3]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[4]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[5]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[6]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[7]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[8]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[9]));
        state = _mm_aesenclast_si128(state, _mm512_castsi512_si128(rki[10]));
        _mm_storeu_si128((__m128i*)ciphertext, state);

        ciphertext += 16, plaintext += 16, block_num -= 1;
    }
}

void aes128_dec_blocks(const std::uint8_t  round_key[11 * 16],
                       std::uint8_t*       plaintext,
                       const std::uint8_t* ciphertext,
                       std::size_t         block_num) noexcept
{
    __m512i rki[11];
    rki[0] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 0 * 16)));
    rki[1] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 1 * 16)));
    rki[2] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 2 * 16)));
    rki[3] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 3 * 16)));
    rki[4] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 4 * 16)));
    rki[5] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 5 * 16)));
    rki[6] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 6 * 16)));
    rki[7] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 7 * 16)));
    rki[8] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 8 * 16)));
    rki[9] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 9 * 16)));
    rki[10] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 10 * 16)));

    while (block_num >= 64)
    {
        __m512i state[16];
        state[0]  = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1]  = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2]  = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3]  = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[4]  = _mm512_loadu_si512((const void*)(ciphertext + 4 * 64));
        state[5]  = _mm512_loadu_si512((const void*)(ciphertext + 5 * 64));
        state[6]  = _mm512_loadu_si512((const void*)(ciphertext + 6 * 64));
        state[7]  = _mm512_loadu_si512((const void*)(ciphertext + 7 * 64));
        state[8]  = _mm512_loadu_si512((const void*)(ciphertext + 8 * 64));
        state[9]  = _mm512_loadu_si512((const void*)(ciphertext + 9 * 64));
        state[10] = _mm512_loadu_si512((const void*)(ciphertext + 10 * 64));
        state[11] = _mm512_loadu_si512((const void*)(ciphertext + 11 * 64));
        state[12] = _mm512_loadu_si512((const void*)(ciphertext + 12 * 64));
        state[13] = _mm512_loadu_si512((const void*)(ciphertext + 13 * 64));
        state[14] = _mm512_loadu_si512((const void*)(ciphertext + 14 * 64));
        state[15] = _mm512_loadu_si512((const void*)(ciphertext + 15 * 64));
        state[0]  = _mm512_xor_si512(state[0], rki[0]);
        state[1]  = _mm512_xor_si512(state[1], rki[0]);
        state[2]  = _mm512_xor_si512(state[2], rki[0]);
        state[3]  = _mm512_xor_si512(state[3], rki[0]);
        state[4]  = _mm512_xor_si512(state[4], rki[0]);
        state[5]  = _mm512_xor_si512(state[5], rki[0]);
        state[6]  = _mm512_xor_si512(state[6], rki[0]);
        state[7]  = _mm512_xor_si512(state[7], rki[0]);
        state[8]  = _mm512_xor_si512(state[8], rki[0]);
        state[9]  = _mm512_xor_si512(state[9], rki[0]);
        state[10] = _mm512_xor_si512(state[10], rki[0]);
        state[11] = _mm512_xor_si512(state[11], rki[0]);
        state[12] = _mm512_xor_si512(state[12], rki[0]);
        state[13] = _mm512_xor_si512(state[13], rki[0]);
        state[14] = _mm512_xor_si512(state[14], rki[0]);
        state[15] = _mm512_xor_si512(state[15], rki[0]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[1]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[1]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[1]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[1]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[1]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[1]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[1]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[1]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[1]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[1]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[1]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[1]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[1]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[2]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[2]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[2]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[2]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[2]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[2]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[2]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[2]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[2]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[2]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[2]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[2]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[2]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[3]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[3]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[3]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[3]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[3]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[3]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[3]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[3]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[3]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[3]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[3]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[3]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[3]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[4]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[4]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[4]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[4]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[4]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[4]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[4]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[4]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[4]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[4]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[4]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[4]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[4]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[5]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[5]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[5]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[5]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[5]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[5]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[5]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[5]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[5]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[5]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[5]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[5]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[5]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[6]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[6]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[6]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[6]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[6]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[6]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[6]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[6]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[6]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[6]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[6]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[6]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[6]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[7]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[7]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[7]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[7]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[7]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[7]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[7]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[7]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[7]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[7]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[7]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[7]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[7]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[8]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[8]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[8]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[8]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[8]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[8]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[8]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[8]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[8]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[8]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[8]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[8]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[8]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[9]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[9]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[9]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[9]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[9]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[9]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[9]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[9]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[9]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[9]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[9]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[9]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[9]);

        state[0]  = _mm512_aesdeclast_epi128(state[0], rki[10]);
        state[1]  = _mm512_aesdeclast_epi128(state[1], rki[10]);
        state[2]  = _mm512_aesdeclast_epi128(state[2], rki[10]);
        state[3]  = _mm512_aesdeclast_epi128(state[3], rki[10]);
        state[4]  = _mm512_aesdeclast_epi128(state[4], rki[10]);
        state[5]  = _mm512_aesdeclast_epi128(state[5], rki[10]);
        state[6]  = _mm512_aesdeclast_epi128(state[6], rki[10]);
        state[7]  = _mm512_aesdeclast_epi128(state[7], rki[10]);
        state[8]  = _mm512_aesdeclast_epi128(state[8], rki[10]);
        state[9]  = _mm512_aesdeclast_epi128(state[9], rki[10]);
        state[10] = _mm512_aesdeclast_epi128(state[10], rki[10]);
        state[11] = _mm512_aesdeclast_epi128(state[11], rki[10]);
        state[12] = _mm512_aesdeclast_epi128(state[12], rki[10]);
        state[13] = _mm512_aesdeclast_epi128(state[13], rki[10]);
        state[14] = _mm512_aesdeclast_epi128(state[14], rki[10]);
        state[15] = _mm512_aesdeclast_epi128(state[15], rki[10]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(plaintext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(plaintext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(plaintext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(plaintext + 7 * 64), state[7]);
        _mm512_storeu_si512((void*)(plaintext + 8 * 64), state[8]);
        _mm512_storeu_si512((void*)(plaintext + 9 * 64), state[9]);
        _mm512_storeu_si512((void*)(plaintext + 10 * 64), state[10]);
        _mm512_storeu_si512((void*)(plaintext + 11 * 64), state[11]);
        _mm512_storeu_si512((void*)(plaintext + 12 * 64), state[12]);
        _mm512_storeu_si512((void*)(plaintext + 13 * 64), state[13]);
        _mm512_storeu_si512((void*)(plaintext + 14 * 64), state[14]);
        _mm512_storeu_si512((void*)(plaintext + 15 * 64), state[15]);

        plaintext += 64 * 16, ciphertext += 64 * 16, block_num -= 64;
    }

    while (block_num >= 32)
    {
        __m512i state[8];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[4] = _mm512_loadu_si512((const void*)(ciphertext + 4 * 64));
        state[5] = _mm512_loadu_si512((const void*)(ciphertext + 5 * 64));
        state[6] = _mm512_loadu_si512((const void*)(ciphertext + 6 * 64));
        state[7] = _mm512_loadu_si512((const void*)(ciphertext + 7 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);
        state[4] = _mm512_xor_si512(state[4], rki[0]);
        state[5] = _mm512_xor_si512(state[5], rki[0]);
        state[6] = _mm512_xor_si512(state[6], rki[0]);
        state[7] = _mm512_xor_si512(state[7], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[1]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[1]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[1]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[1]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[2]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[2]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[2]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[2]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[3]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[3]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[3]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[3]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[4]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[4]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[4]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[4]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[5]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[5]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[5]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[5]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[6]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[6]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[6]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[6]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[7]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[7]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[7]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[7]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[8]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[8]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[8]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[8]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[9]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[9]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[9]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[9]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[9]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[10]);
        state[2] = _mm512_aesdeclast_epi128(state[2], rki[10]);
        state[3] = _mm512_aesdeclast_epi128(state[3], rki[10]);
        state[4] = _mm512_aesdeclast_epi128(state[4], rki[10]);
        state[5] = _mm512_aesdeclast_epi128(state[5], rki[10]);
        state[6] = _mm512_aesdeclast_epi128(state[6], rki[10]);
        state[7] = _mm512_aesdeclast_epi128(state[7], rki[10]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(plaintext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(plaintext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(plaintext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(plaintext + 7 * 64), state[7]);

        plaintext += 32 * 16, ciphertext += 32 * 16, block_num -= 32;
    }

    while (block_num >= 16)
    {
        __m512i state[4];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[9]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[10]);
        state[2] = _mm512_aesdeclast_epi128(state[2], rki[10]);
        state[3] = _mm512_aesdeclast_epi128(state[3], rki[10]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);

        plaintext += 16 * 16, ciphertext += 16 * 16, block_num -= 16;
    }

    while (block_num >= 8)
    {
        __m512i state[2];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[10]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);

        plaintext += 8 * 16, ciphertext += 8 * 16, block_num -= 8;
    }

    while (block_num >= 4)
    {
        __m512i state[1];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[10]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);

        plaintext += 4 * 16, ciphertext += 4 * 16, block_num -= 4;
    }

    while (block_num != 0)
    {
        __m128i state = _mm_loadu_si128((const __m128i*)ciphertext);
        state         = _mm_xor_si128(state, _mm512_castsi512_si128(rki[0]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[1]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[2]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[3]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[4]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[5]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[6]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[7]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[8]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[9]));
        state = _mm_aesdeclast_si128(state, _mm512_castsi512_si128(rki[10]));
        _mm_storeu_si128((__m128i*)plaintext, state);

        plaintext += 16, ciphertext += 16, block_num -= 1;
    }
}

void aes192_enc_blocks(const std::uint8_t  round_key[13 * 16],
                       std::uint8_t*       ciphertext,
                       const std::uint8_t* plaintext,
                       std::size_t         block_num) noexcept
{
    __m512i rki[13];
    rki[0] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 0 * 16)));
    rki[1] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 1 * 16)));
    rki[2] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 2 * 16)));
    rki[3] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 3 * 16)));
    rki[4] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 4 * 16)));
    rki[5] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 5 * 16)));
    rki[6] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 6 * 16)));
    rki[7] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 7 * 16)));
    rki[8] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 8 * 16)));
    rki[9] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 9 * 16)));
    rki[10] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 10 * 16)));
    rki[11] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 11 * 16)));
    rki[12] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 12 * 16)));

    while (block_num >= 64)
    {
        __m512i state[16];
        state[0]  = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1]  = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2]  = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3]  = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[4]  = _mm512_loadu_si512((const void*)(plaintext + 4 * 64));
        state[5]  = _mm512_loadu_si512((const void*)(plaintext + 5 * 64));
        state[6]  = _mm512_loadu_si512((const void*)(plaintext + 6 * 64));
        state[7]  = _mm512_loadu_si512((const void*)(plaintext + 7 * 64));
        state[8]  = _mm512_loadu_si512((const void*)(plaintext + 8 * 64));
        state[9]  = _mm512_loadu_si512((const void*)(plaintext + 9 * 64));
        state[10] = _mm512_loadu_si512((const void*)(plaintext + 10 * 64));
        state[11] = _mm512_loadu_si512((const void*)(plaintext + 11 * 64));
        state[12] = _mm512_loadu_si512((const void*)(plaintext + 12 * 64));
        state[13] = _mm512_loadu_si512((const void*)(plaintext + 13 * 64));
        state[14] = _mm512_loadu_si512((const void*)(plaintext + 14 * 64));
        state[15] = _mm512_loadu_si512((const void*)(plaintext + 15 * 64));
        state[0]  = _mm512_xor_si512(state[0], rki[0]);
        state[1]  = _mm512_xor_si512(state[1], rki[0]);
        state[2]  = _mm512_xor_si512(state[2], rki[0]);
        state[3]  = _mm512_xor_si512(state[3], rki[0]);
        state[4]  = _mm512_xor_si512(state[4], rki[0]);
        state[5]  = _mm512_xor_si512(state[5], rki[0]);
        state[6]  = _mm512_xor_si512(state[6], rki[0]);
        state[7]  = _mm512_xor_si512(state[7], rki[0]);
        state[8]  = _mm512_xor_si512(state[8], rki[0]);
        state[9]  = _mm512_xor_si512(state[9], rki[0]);
        state[10] = _mm512_xor_si512(state[10], rki[0]);
        state[11] = _mm512_xor_si512(state[11], rki[0]);
        state[12] = _mm512_xor_si512(state[12], rki[0]);
        state[13] = _mm512_xor_si512(state[13], rki[0]);
        state[14] = _mm512_xor_si512(state[14], rki[0]);
        state[15] = _mm512_xor_si512(state[15], rki[0]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[1]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[1]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[1]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[1]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[1]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[1]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[1]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[1]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[1]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[1]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[1]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[1]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[1]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[2]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[2]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[2]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[2]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[2]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[2]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[2]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[2]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[2]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[2]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[2]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[2]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[2]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[3]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[3]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[3]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[3]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[3]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[3]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[3]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[3]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[3]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[3]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[3]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[3]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[3]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[4]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[4]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[4]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[4]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[4]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[4]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[4]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[4]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[4]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[4]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[4]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[4]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[4]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[5]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[5]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[5]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[5]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[5]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[5]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[5]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[5]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[5]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[5]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[5]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[5]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[5]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[6]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[6]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[6]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[6]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[6]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[6]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[6]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[6]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[6]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[6]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[6]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[6]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[6]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[7]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[7]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[7]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[7]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[7]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[7]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[7]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[7]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[7]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[7]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[7]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[7]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[7]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[8]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[8]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[8]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[8]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[8]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[8]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[8]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[8]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[8]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[8]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[8]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[8]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[8]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[9]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[9]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[9]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[9]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[9]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[9]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[9]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[9]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[9]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[9]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[9]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[9]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[9]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[10]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[10]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[10]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[10]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[10]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[10]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[10]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[10]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[10]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[10]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[10]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[10]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[10]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[10]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[10]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[11]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[11]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[11]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[11]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[11]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[11]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[11]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[11]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[11]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[11]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[11]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[11]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[11]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[11]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[11]);

        state[0]  = _mm512_aesenclast_epi128(state[0], rki[12]);
        state[1]  = _mm512_aesenclast_epi128(state[1], rki[12]);
        state[2]  = _mm512_aesenclast_epi128(state[2], rki[12]);
        state[3]  = _mm512_aesenclast_epi128(state[3], rki[12]);
        state[4]  = _mm512_aesenclast_epi128(state[4], rki[12]);
        state[5]  = _mm512_aesenclast_epi128(state[5], rki[12]);
        state[6]  = _mm512_aesenclast_epi128(state[6], rki[12]);
        state[7]  = _mm512_aesenclast_epi128(state[7], rki[12]);
        state[8]  = _mm512_aesenclast_epi128(state[8], rki[12]);
        state[9]  = _mm512_aesenclast_epi128(state[9], rki[12]);
        state[10] = _mm512_aesenclast_epi128(state[10], rki[12]);
        state[11] = _mm512_aesenclast_epi128(state[11], rki[12]);
        state[12] = _mm512_aesenclast_epi128(state[12], rki[12]);
        state[13] = _mm512_aesenclast_epi128(state[13], rki[12]);
        state[14] = _mm512_aesenclast_epi128(state[14], rki[12]);
        state[15] = _mm512_aesenclast_epi128(state[15], rki[12]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(ciphertext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(ciphertext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(ciphertext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(ciphertext + 7 * 64), state[7]);
        _mm512_storeu_si512((void*)(ciphertext + 8 * 64), state[8]);
        _mm512_storeu_si512((void*)(ciphertext + 9 * 64), state[9]);
        _mm512_storeu_si512((void*)(ciphertext + 10 * 64), state[10]);
        _mm512_storeu_si512((void*)(ciphertext + 11 * 64), state[11]);
        _mm512_storeu_si512((void*)(ciphertext + 12 * 64), state[12]);
        _mm512_storeu_si512((void*)(ciphertext + 13 * 64), state[13]);
        _mm512_storeu_si512((void*)(ciphertext + 14 * 64), state[14]);
        _mm512_storeu_si512((void*)(ciphertext + 15 * 64), state[15]);

        ciphertext += 64 * 16, plaintext += 64 * 16, block_num -= 64;
    }

    while (block_num >= 32)
    {
        __m512i state[8];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[4] = _mm512_loadu_si512((const void*)(plaintext + 4 * 64));
        state[5] = _mm512_loadu_si512((const void*)(plaintext + 5 * 64));
        state[6] = _mm512_loadu_si512((const void*)(plaintext + 6 * 64));
        state[7] = _mm512_loadu_si512((const void*)(plaintext + 7 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);
        state[4] = _mm512_xor_si512(state[4], rki[0]);
        state[5] = _mm512_xor_si512(state[5], rki[0]);
        state[6] = _mm512_xor_si512(state[6], rki[0]);
        state[7] = _mm512_xor_si512(state[7], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[1]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[1]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[1]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[1]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[2]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[2]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[2]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[2]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[3]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[3]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[3]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[3]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[4]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[4]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[4]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[4]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[5]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[5]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[5]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[5]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[6]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[6]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[6]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[6]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[7]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[7]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[7]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[7]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[8]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[8]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[8]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[8]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[9]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[9]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[9]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[9]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[10]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[10]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[10]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[10]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[10]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[10]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[11]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[11]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[11]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[11]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[11]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[11]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[11]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[12]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[12]);
        state[2] = _mm512_aesenclast_epi128(state[2], rki[12]);
        state[3] = _mm512_aesenclast_epi128(state[3], rki[12]);
        state[4] = _mm512_aesenclast_epi128(state[4], rki[12]);
        state[5] = _mm512_aesenclast_epi128(state[5], rki[12]);
        state[6] = _mm512_aesenclast_epi128(state[6], rki[12]);
        state[7] = _mm512_aesenclast_epi128(state[7], rki[12]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(ciphertext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(ciphertext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(ciphertext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(ciphertext + 7 * 64), state[7]);

        ciphertext += 32 * 16, plaintext += 32 * 16, block_num -= 32;
    }

    while (block_num >= 16)
    {
        __m512i state[4];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[10]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[10]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[11]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[11]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[11]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[12]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[12]);
        state[2] = _mm512_aesenclast_epi128(state[2], rki[12]);
        state[3] = _mm512_aesenclast_epi128(state[3], rki[12]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);

        ciphertext += 16 * 16, plaintext += 16 * 16, block_num -= 16;
    }

    while (block_num >= 8)
    {
        __m512i state[2];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[11]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[12]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[12]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);

        ciphertext += 8 * 16, plaintext += 8 * 16, block_num -= 8;
    }

    while (block_num >= 4)
    {
        __m512i state[1];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[12]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);

        ciphertext += 4 * 16, plaintext += 4 * 16, block_num -= 4;
    }

    while (block_num != 0)
    {
        __m128i state = _mm_loadu_si128((const __m128i*)plaintext);
        state         = _mm_xor_si128(state, _mm512_castsi512_si128(rki[0]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[1]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[2]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[3]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[4]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[5]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[6]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[7]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[8]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[9]));
        state = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[10]));
        state = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[11]));
        state = _mm_aesenclast_si128(state, _mm512_castsi512_si128(rki[12]));
        _mm_storeu_si128((__m128i*)ciphertext, state);

        ciphertext += 16, plaintext += 16, block_num -= 1;
    }
}

void aes192_dec_blocks(const std::uint8_t  round_key[13 * 16],
                       std::uint8_t*       plaintext,
                       const std::uint8_t* ciphertext,
                       std::size_t         block_num) noexcept
{
    __m512i rki[13];
    rki[0] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 0 * 16)));
    rki[1] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 1 * 16)));
    rki[2] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 2 * 16)));
    rki[3] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 3 * 16)));
    rki[4] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 4 * 16)));
    rki[5] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 5 * 16)));
    rki[6] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 6 * 16)));
    rki[7] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 7 * 16)));
    rki[8] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 8 * 16)));
    rki[9] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 9 * 16)));
    rki[10] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 10 * 16)));
    rki[11] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 11 * 16)));
    rki[12] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 12 * 16)));

    while (block_num >= 64)
    {
        __m512i state[16];
        state[0]  = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1]  = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2]  = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3]  = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[4]  = _mm512_loadu_si512((const void*)(ciphertext + 4 * 64));
        state[5]  = _mm512_loadu_si512((const void*)(ciphertext + 5 * 64));
        state[6]  = _mm512_loadu_si512((const void*)(ciphertext + 6 * 64));
        state[7]  = _mm512_loadu_si512((const void*)(ciphertext + 7 * 64));
        state[8]  = _mm512_loadu_si512((const void*)(ciphertext + 8 * 64));
        state[9]  = _mm512_loadu_si512((const void*)(ciphertext + 9 * 64));
        state[10] = _mm512_loadu_si512((const void*)(ciphertext + 10 * 64));
        state[11] = _mm512_loadu_si512((const void*)(ciphertext + 11 * 64));
        state[12] = _mm512_loadu_si512((const void*)(ciphertext + 12 * 64));
        state[13] = _mm512_loadu_si512((const void*)(ciphertext + 13 * 64));
        state[14] = _mm512_loadu_si512((const void*)(ciphertext + 14 * 64));
        state[15] = _mm512_loadu_si512((const void*)(ciphertext + 15 * 64));
        state[0]  = _mm512_xor_si512(state[0], rki[0]);
        state[1]  = _mm512_xor_si512(state[1], rki[0]);
        state[2]  = _mm512_xor_si512(state[2], rki[0]);
        state[3]  = _mm512_xor_si512(state[3], rki[0]);
        state[4]  = _mm512_xor_si512(state[4], rki[0]);
        state[5]  = _mm512_xor_si512(state[5], rki[0]);
        state[6]  = _mm512_xor_si512(state[6], rki[0]);
        state[7]  = _mm512_xor_si512(state[7], rki[0]);
        state[8]  = _mm512_xor_si512(state[8], rki[0]);
        state[9]  = _mm512_xor_si512(state[9], rki[0]);
        state[10] = _mm512_xor_si512(state[10], rki[0]);
        state[11] = _mm512_xor_si512(state[11], rki[0]);
        state[12] = _mm512_xor_si512(state[12], rki[0]);
        state[13] = _mm512_xor_si512(state[13], rki[0]);
        state[14] = _mm512_xor_si512(state[14], rki[0]);
        state[15] = _mm512_xor_si512(state[15], rki[0]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[1]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[1]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[1]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[1]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[1]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[1]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[1]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[1]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[1]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[1]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[1]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[1]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[1]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[2]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[2]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[2]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[2]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[2]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[2]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[2]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[2]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[2]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[2]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[2]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[2]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[2]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[3]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[3]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[3]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[3]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[3]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[3]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[3]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[3]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[3]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[3]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[3]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[3]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[3]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[4]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[4]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[4]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[4]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[4]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[4]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[4]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[4]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[4]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[4]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[4]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[4]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[4]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[5]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[5]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[5]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[5]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[5]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[5]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[5]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[5]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[5]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[5]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[5]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[5]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[5]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[6]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[6]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[6]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[6]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[6]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[6]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[6]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[6]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[6]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[6]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[6]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[6]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[6]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[7]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[7]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[7]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[7]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[7]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[7]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[7]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[7]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[7]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[7]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[7]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[7]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[7]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[8]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[8]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[8]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[8]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[8]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[8]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[8]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[8]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[8]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[8]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[8]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[8]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[8]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[9]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[9]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[9]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[9]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[9]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[9]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[9]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[9]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[9]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[9]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[9]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[9]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[9]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[10]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[10]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[10]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[10]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[10]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[10]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[10]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[10]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[10]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[10]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[10]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[10]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[10]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[10]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[10]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[11]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[11]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[11]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[11]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[11]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[11]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[11]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[11]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[11]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[11]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[11]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[11]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[11]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[11]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[11]);

        state[0]  = _mm512_aesdeclast_epi128(state[0], rki[12]);
        state[1]  = _mm512_aesdeclast_epi128(state[1], rki[12]);
        state[2]  = _mm512_aesdeclast_epi128(state[2], rki[12]);
        state[3]  = _mm512_aesdeclast_epi128(state[3], rki[12]);
        state[4]  = _mm512_aesdeclast_epi128(state[4], rki[12]);
        state[5]  = _mm512_aesdeclast_epi128(state[5], rki[12]);
        state[6]  = _mm512_aesdeclast_epi128(state[6], rki[12]);
        state[7]  = _mm512_aesdeclast_epi128(state[7], rki[12]);
        state[8]  = _mm512_aesdeclast_epi128(state[8], rki[12]);
        state[9]  = _mm512_aesdeclast_epi128(state[9], rki[12]);
        state[10] = _mm512_aesdeclast_epi128(state[10], rki[12]);
        state[11] = _mm512_aesdeclast_epi128(state[11], rki[12]);
        state[12] = _mm512_aesdeclast_epi128(state[12], rki[12]);
        state[13] = _mm512_aesdeclast_epi128(state[13], rki[12]);
        state[14] = _mm512_aesdeclast_epi128(state[14], rki[12]);
        state[15] = _mm512_aesdeclast_epi128(state[15], rki[12]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(plaintext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(plaintext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(plaintext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(plaintext + 7 * 64), state[7]);
        _mm512_storeu_si512((void*)(plaintext + 8 * 64), state[8]);
        _mm512_storeu_si512((void*)(plaintext + 9 * 64), state[9]);
        _mm512_storeu_si512((void*)(plaintext + 10 * 64), state[10]);
        _mm512_storeu_si512((void*)(plaintext + 11 * 64), state[11]);
        _mm512_storeu_si512((void*)(plaintext + 12 * 64), state[12]);
        _mm512_storeu_si512((void*)(plaintext + 13 * 64), state[13]);
        _mm512_storeu_si512((void*)(plaintext + 14 * 64), state[14]);
        _mm512_storeu_si512((void*)(plaintext + 15 * 64), state[15]);

        plaintext += 64 * 16, ciphertext += 64 * 16, block_num -= 64;
    }

    while (block_num >= 32)
    {
        __m512i state[8];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[4] = _mm512_loadu_si512((const void*)(ciphertext + 4 * 64));
        state[5] = _mm512_loadu_si512((const void*)(ciphertext + 5 * 64));
        state[6] = _mm512_loadu_si512((const void*)(ciphertext + 6 * 64));
        state[7] = _mm512_loadu_si512((const void*)(ciphertext + 7 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);
        state[4] = _mm512_xor_si512(state[4], rki[0]);
        state[5] = _mm512_xor_si512(state[5], rki[0]);
        state[6] = _mm512_xor_si512(state[6], rki[0]);
        state[7] = _mm512_xor_si512(state[7], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[1]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[1]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[1]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[1]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[2]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[2]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[2]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[2]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[3]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[3]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[3]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[3]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[4]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[4]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[4]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[4]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[5]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[5]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[5]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[5]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[6]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[6]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[6]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[6]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[7]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[7]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[7]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[7]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[8]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[8]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[8]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[8]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[9]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[9]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[9]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[9]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[10]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[10]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[10]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[10]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[10]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[10]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[11]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[11]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[11]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[11]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[11]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[11]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[11]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[12]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[12]);
        state[2] = _mm512_aesdeclast_epi128(state[2], rki[12]);
        state[3] = _mm512_aesdeclast_epi128(state[3], rki[12]);
        state[4] = _mm512_aesdeclast_epi128(state[4], rki[12]);
        state[5] = _mm512_aesdeclast_epi128(state[5], rki[12]);
        state[6] = _mm512_aesdeclast_epi128(state[6], rki[12]);
        state[7] = _mm512_aesdeclast_epi128(state[7], rki[12]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(plaintext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(plaintext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(plaintext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(plaintext + 7 * 64), state[7]);

        plaintext += 32 * 16, ciphertext += 32 * 16, block_num -= 32;
    }

    while (block_num >= 16)
    {
        __m512i state[4];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[10]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[10]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[11]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[11]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[11]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[12]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[12]);
        state[2] = _mm512_aesdeclast_epi128(state[2], rki[12]);
        state[3] = _mm512_aesdeclast_epi128(state[3], rki[12]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);

        plaintext += 16 * 16, ciphertext += 16 * 16, block_num -= 16;
    }

    while (block_num >= 8)
    {
        __m512i state[2];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[11]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[12]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[12]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);

        plaintext += 8 * 16, ciphertext += 8 * 16, block_num -= 8;
    }

    while (block_num >= 4)
    {
        __m512i state[1];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[12]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);

        plaintext += 4 * 16, ciphertext += 4 * 16, block_num -= 4;
    }

    while (block_num != 0)
    {
        __m128i state = _mm_loadu_si128((const __m128i*)ciphertext);
        state         = _mm_xor_si128(state, _mm512_castsi512_si128(rki[0]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[1]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[2]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[3]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[4]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[5]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[6]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[7]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[8]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[9]));
        state = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[10]));
        state = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[11]));
        state = _mm_aesdeclast_si128(state, _mm512_castsi512_si128(rki[12]));
        _mm_storeu_si128((__m128i*)plaintext, state);

        plaintext += 16, ciphertext += 16, block_num -= 1;
    }
}

void aes256_enc_blocks(const std::uint8_t  round_key[15 * 16],
                       std::uint8_t*       ciphertext,
                       const std::uint8_t* plaintext,
                       std::size_t         block_num) noexcept
{
    __m512i rki[15];
    rki[0] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 0 * 16)));
    rki[1] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 1 * 16)));
    rki[2] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 2 * 16)));
    rki[3] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 3 * 16)));
    rki[4] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 4 * 16)));
    rki[5] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 5 * 16)));
    rki[6] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 6 * 16)));
    rki[7] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 7 * 16)));
    rki[8] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 8 * 16)));
    rki[9] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 9 * 16)));
    rki[10] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 10 * 16)));
    rki[11] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 11 * 16)));
    rki[12] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 12 * 16)));
    rki[13] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 13 * 16)));
    rki[14] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 14 * 16)));

    while (block_num >= 64)
    {
        __m512i state[16];
        state[0]  = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1]  = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2]  = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3]  = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[4]  = _mm512_loadu_si512((const void*)(plaintext + 4 * 64));
        state[5]  = _mm512_loadu_si512((const void*)(plaintext + 5 * 64));
        state[6]  = _mm512_loadu_si512((const void*)(plaintext + 6 * 64));
        state[7]  = _mm512_loadu_si512((const void*)(plaintext + 7 * 64));
        state[8]  = _mm512_loadu_si512((const void*)(plaintext + 8 * 64));
        state[9]  = _mm512_loadu_si512((const void*)(plaintext + 9 * 64));
        state[10] = _mm512_loadu_si512((const void*)(plaintext + 10 * 64));
        state[11] = _mm512_loadu_si512((const void*)(plaintext + 11 * 64));
        state[12] = _mm512_loadu_si512((const void*)(plaintext + 12 * 64));
        state[13] = _mm512_loadu_si512((const void*)(plaintext + 13 * 64));
        state[14] = _mm512_loadu_si512((const void*)(plaintext + 14 * 64));
        state[15] = _mm512_loadu_si512((const void*)(plaintext + 15 * 64));
        state[0]  = _mm512_xor_si512(state[0], rki[0]);
        state[1]  = _mm512_xor_si512(state[1], rki[0]);
        state[2]  = _mm512_xor_si512(state[2], rki[0]);
        state[3]  = _mm512_xor_si512(state[3], rki[0]);
        state[4]  = _mm512_xor_si512(state[4], rki[0]);
        state[5]  = _mm512_xor_si512(state[5], rki[0]);
        state[6]  = _mm512_xor_si512(state[6], rki[0]);
        state[7]  = _mm512_xor_si512(state[7], rki[0]);
        state[8]  = _mm512_xor_si512(state[8], rki[0]);
        state[9]  = _mm512_xor_si512(state[9], rki[0]);
        state[10] = _mm512_xor_si512(state[10], rki[0]);
        state[11] = _mm512_xor_si512(state[11], rki[0]);
        state[12] = _mm512_xor_si512(state[12], rki[0]);
        state[13] = _mm512_xor_si512(state[13], rki[0]);
        state[14] = _mm512_xor_si512(state[14], rki[0]);
        state[15] = _mm512_xor_si512(state[15], rki[0]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[1]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[1]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[1]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[1]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[1]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[1]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[1]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[1]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[1]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[1]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[1]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[1]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[1]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[2]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[2]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[2]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[2]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[2]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[2]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[2]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[2]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[2]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[2]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[2]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[2]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[2]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[3]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[3]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[3]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[3]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[3]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[3]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[3]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[3]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[3]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[3]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[3]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[3]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[3]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[4]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[4]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[4]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[4]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[4]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[4]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[4]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[4]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[4]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[4]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[4]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[4]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[4]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[5]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[5]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[5]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[5]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[5]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[5]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[5]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[5]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[5]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[5]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[5]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[5]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[5]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[6]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[6]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[6]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[6]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[6]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[6]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[6]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[6]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[6]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[6]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[6]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[6]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[6]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[7]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[7]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[7]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[7]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[7]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[7]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[7]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[7]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[7]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[7]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[7]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[7]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[7]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[8]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[8]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[8]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[8]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[8]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[8]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[8]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[8]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[8]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[8]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[8]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[8]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[8]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[9]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[9]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[9]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[9]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[9]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[9]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[9]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[9]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[9]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[9]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[9]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[9]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[9]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[10]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[10]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[10]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[10]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[10]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[10]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[10]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[10]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[10]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[10]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[10]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[10]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[10]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[10]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[10]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[11]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[11]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[11]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[11]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[11]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[11]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[11]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[11]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[11]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[11]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[11]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[11]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[11]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[11]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[11]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[12]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[12]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[12]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[12]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[12]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[12]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[12]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[12]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[12]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[12]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[12]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[12]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[12]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[12]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[12]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[12]);

        state[0]  = _mm512_aesenc_epi128(state[0], rki[13]);
        state[1]  = _mm512_aesenc_epi128(state[1], rki[13]);
        state[2]  = _mm512_aesenc_epi128(state[2], rki[13]);
        state[3]  = _mm512_aesenc_epi128(state[3], rki[13]);
        state[4]  = _mm512_aesenc_epi128(state[4], rki[13]);
        state[5]  = _mm512_aesenc_epi128(state[5], rki[13]);
        state[6]  = _mm512_aesenc_epi128(state[6], rki[13]);
        state[7]  = _mm512_aesenc_epi128(state[7], rki[13]);
        state[8]  = _mm512_aesenc_epi128(state[8], rki[13]);
        state[9]  = _mm512_aesenc_epi128(state[9], rki[13]);
        state[10] = _mm512_aesenc_epi128(state[10], rki[13]);
        state[11] = _mm512_aesenc_epi128(state[11], rki[13]);
        state[12] = _mm512_aesenc_epi128(state[12], rki[13]);
        state[13] = _mm512_aesenc_epi128(state[13], rki[13]);
        state[14] = _mm512_aesenc_epi128(state[14], rki[13]);
        state[15] = _mm512_aesenc_epi128(state[15], rki[13]);

        state[0]  = _mm512_aesenclast_epi128(state[0], rki[14]);
        state[1]  = _mm512_aesenclast_epi128(state[1], rki[14]);
        state[2]  = _mm512_aesenclast_epi128(state[2], rki[14]);
        state[3]  = _mm512_aesenclast_epi128(state[3], rki[14]);
        state[4]  = _mm512_aesenclast_epi128(state[4], rki[14]);
        state[5]  = _mm512_aesenclast_epi128(state[5], rki[14]);
        state[6]  = _mm512_aesenclast_epi128(state[6], rki[14]);
        state[7]  = _mm512_aesenclast_epi128(state[7], rki[14]);
        state[8]  = _mm512_aesenclast_epi128(state[8], rki[14]);
        state[9]  = _mm512_aesenclast_epi128(state[9], rki[14]);
        state[10] = _mm512_aesenclast_epi128(state[10], rki[14]);
        state[11] = _mm512_aesenclast_epi128(state[11], rki[14]);
        state[12] = _mm512_aesenclast_epi128(state[12], rki[14]);
        state[13] = _mm512_aesenclast_epi128(state[13], rki[14]);
        state[14] = _mm512_aesenclast_epi128(state[14], rki[14]);
        state[15] = _mm512_aesenclast_epi128(state[15], rki[14]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(ciphertext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(ciphertext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(ciphertext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(ciphertext + 7 * 64), state[7]);
        _mm512_storeu_si512((void*)(ciphertext + 8 * 64), state[8]);
        _mm512_storeu_si512((void*)(ciphertext + 9 * 64), state[9]);
        _mm512_storeu_si512((void*)(ciphertext + 10 * 64), state[10]);
        _mm512_storeu_si512((void*)(ciphertext + 11 * 64), state[11]);
        _mm512_storeu_si512((void*)(ciphertext + 12 * 64), state[12]);
        _mm512_storeu_si512((void*)(ciphertext + 13 * 64), state[13]);
        _mm512_storeu_si512((void*)(ciphertext + 14 * 64), state[14]);
        _mm512_storeu_si512((void*)(ciphertext + 15 * 64), state[15]);

        ciphertext += 64 * 16, plaintext += 64 * 16, block_num -= 64;
    }

    while (block_num >= 32)
    {
        __m512i state[8];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[4] = _mm512_loadu_si512((const void*)(plaintext + 4 * 64));
        state[5] = _mm512_loadu_si512((const void*)(plaintext + 5 * 64));
        state[6] = _mm512_loadu_si512((const void*)(plaintext + 6 * 64));
        state[7] = _mm512_loadu_si512((const void*)(plaintext + 7 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);
        state[4] = _mm512_xor_si512(state[4], rki[0]);
        state[5] = _mm512_xor_si512(state[5], rki[0]);
        state[6] = _mm512_xor_si512(state[6], rki[0]);
        state[7] = _mm512_xor_si512(state[7], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[1]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[1]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[1]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[1]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[2]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[2]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[2]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[2]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[3]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[3]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[3]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[3]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[4]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[4]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[4]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[4]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[5]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[5]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[5]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[5]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[6]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[6]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[6]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[6]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[7]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[7]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[7]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[7]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[8]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[8]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[8]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[8]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[9]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[9]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[9]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[9]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[10]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[10]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[10]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[10]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[10]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[10]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[11]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[11]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[11]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[11]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[11]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[11]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[11]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[12]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[12]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[12]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[12]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[12]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[12]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[12]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[12]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[13]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[13]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[13]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[13]);
        state[4] = _mm512_aesenc_epi128(state[4], rki[13]);
        state[5] = _mm512_aesenc_epi128(state[5], rki[13]);
        state[6] = _mm512_aesenc_epi128(state[6], rki[13]);
        state[7] = _mm512_aesenc_epi128(state[7], rki[13]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[14]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[14]);
        state[2] = _mm512_aesenclast_epi128(state[2], rki[14]);
        state[3] = _mm512_aesenclast_epi128(state[3], rki[14]);
        state[4] = _mm512_aesenclast_epi128(state[4], rki[14]);
        state[5] = _mm512_aesenclast_epi128(state[5], rki[14]);
        state[6] = _mm512_aesenclast_epi128(state[6], rki[14]);
        state[7] = _mm512_aesenclast_epi128(state[7], rki[14]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(ciphertext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(ciphertext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(ciphertext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(ciphertext + 7 * 64), state[7]);

        ciphertext += 32 * 16, plaintext += 32 * 16, block_num -= 32;
    }

    while (block_num >= 16)
    {
        __m512i state[4];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(plaintext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(plaintext + 3 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[1]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[2]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[3]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[4]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[5]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[6]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[7]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[8]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[9]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[10]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[10]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[11]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[11]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[11]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[12]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[12]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[12]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[12]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[13]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[13]);
        state[2] = _mm512_aesenc_epi128(state[2], rki[13]);
        state[3] = _mm512_aesenc_epi128(state[3], rki[13]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[14]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[14]);
        state[2] = _mm512_aesenclast_epi128(state[2], rki[14]);
        state[3] = _mm512_aesenclast_epi128(state[3], rki[14]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(ciphertext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(ciphertext + 3 * 64), state[3]);

        ciphertext += 16 * 16, plaintext += 16 * 16, block_num -= 16;
    }

    while (block_num >= 8)
    {
        __m512i state[2];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(plaintext + 1 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[11]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[12]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[12]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[13]);
        state[1] = _mm512_aesenc_epi128(state[1], rki[13]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[14]);
        state[1] = _mm512_aesenclast_epi128(state[1], rki[14]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(ciphertext + 1 * 64), state[1]);

        ciphertext += 8 * 16, plaintext += 8 * 16, block_num -= 8;
    }

    while (block_num >= 4)
    {
        __m512i state[1];
        state[0] = _mm512_loadu_si512((const void*)(plaintext + 0 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[1]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[2]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[3]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[4]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[5]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[6]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[7]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[8]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[9]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[10]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[11]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[12]);

        state[0] = _mm512_aesenc_epi128(state[0], rki[13]);

        state[0] = _mm512_aesenclast_epi128(state[0], rki[14]);

        _mm512_storeu_si512((void*)(ciphertext + 0 * 64), state[0]);

        ciphertext += 4 * 16, plaintext += 4 * 16, block_num -= 4;
    }

    while (block_num != 0)
    {
        __m128i state = _mm_loadu_si128((const __m128i*)plaintext);
        state         = _mm_xor_si128(state, _mm512_castsi512_si128(rki[0]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[1]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[2]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[3]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[4]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[5]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[6]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[7]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[8]));
        state         = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[9]));
        state = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[10]));
        state = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[11]));
        state = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[12]));
        state = _mm_aesenc_si128(state, _mm512_castsi512_si128(rki[13]));
        state = _mm_aesenclast_si128(state, _mm512_castsi512_si128(rki[14]));
        _mm_storeu_si128((__m128i*)ciphertext, state);

        ciphertext += 16, plaintext += 16, block_num -= 1;
    }
}

void aes256_dec_blocks(const std::uint8_t  round_key[15 * 16],
                       std::uint8_t*       plaintext,
                       const std::uint8_t* ciphertext,
                       std::size_t         block_num) noexcept
{
    __m512i rki[15];
    rki[0] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 0 * 16)));
    rki[1] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 1 * 16)));
    rki[2] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 2 * 16)));
    rki[3] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 3 * 16)));
    rki[4] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 4 * 16)));
    rki[5] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 5 * 16)));
    rki[6] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 6 * 16)));
    rki[7] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 7 * 16)));
    rki[8] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 8 * 16)));
    rki[9] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 9 * 16)));
    rki[10] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 10 * 16)));
    rki[11] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 11 * 16)));
    rki[12] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 12 * 16)));
    rki[13] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 13 * 16)));
    rki[14] = _mm512_broadcast_i32x4(
        _mm_loadu_si128((const __m128i*)(round_key + 14 * 16)));

    while (block_num >= 64)
    {
        __m512i state[16];
        state[0]  = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1]  = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2]  = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3]  = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[4]  = _mm512_loadu_si512((const void*)(ciphertext + 4 * 64));
        state[5]  = _mm512_loadu_si512((const void*)(ciphertext + 5 * 64));
        state[6]  = _mm512_loadu_si512((const void*)(ciphertext + 6 * 64));
        state[7]  = _mm512_loadu_si512((const void*)(ciphertext + 7 * 64));
        state[8]  = _mm512_loadu_si512((const void*)(ciphertext + 8 * 64));
        state[9]  = _mm512_loadu_si512((const void*)(ciphertext + 9 * 64));
        state[10] = _mm512_loadu_si512((const void*)(ciphertext + 10 * 64));
        state[11] = _mm512_loadu_si512((const void*)(ciphertext + 11 * 64));
        state[12] = _mm512_loadu_si512((const void*)(ciphertext + 12 * 64));
        state[13] = _mm512_loadu_si512((const void*)(ciphertext + 13 * 64));
        state[14] = _mm512_loadu_si512((const void*)(ciphertext + 14 * 64));
        state[15] = _mm512_loadu_si512((const void*)(ciphertext + 15 * 64));
        state[0]  = _mm512_xor_si512(state[0], rki[0]);
        state[1]  = _mm512_xor_si512(state[1], rki[0]);
        state[2]  = _mm512_xor_si512(state[2], rki[0]);
        state[3]  = _mm512_xor_si512(state[3], rki[0]);
        state[4]  = _mm512_xor_si512(state[4], rki[0]);
        state[5]  = _mm512_xor_si512(state[5], rki[0]);
        state[6]  = _mm512_xor_si512(state[6], rki[0]);
        state[7]  = _mm512_xor_si512(state[7], rki[0]);
        state[8]  = _mm512_xor_si512(state[8], rki[0]);
        state[9]  = _mm512_xor_si512(state[9], rki[0]);
        state[10] = _mm512_xor_si512(state[10], rki[0]);
        state[11] = _mm512_xor_si512(state[11], rki[0]);
        state[12] = _mm512_xor_si512(state[12], rki[0]);
        state[13] = _mm512_xor_si512(state[13], rki[0]);
        state[14] = _mm512_xor_si512(state[14], rki[0]);
        state[15] = _mm512_xor_si512(state[15], rki[0]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[1]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[1]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[1]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[1]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[1]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[1]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[1]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[1]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[1]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[1]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[1]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[1]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[1]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[2]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[2]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[2]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[2]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[2]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[2]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[2]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[2]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[2]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[2]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[2]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[2]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[2]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[3]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[3]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[3]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[3]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[3]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[3]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[3]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[3]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[3]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[3]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[3]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[3]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[3]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[4]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[4]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[4]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[4]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[4]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[4]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[4]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[4]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[4]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[4]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[4]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[4]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[4]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[5]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[5]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[5]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[5]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[5]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[5]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[5]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[5]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[5]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[5]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[5]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[5]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[5]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[6]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[6]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[6]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[6]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[6]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[6]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[6]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[6]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[6]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[6]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[6]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[6]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[6]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[7]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[7]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[7]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[7]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[7]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[7]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[7]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[7]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[7]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[7]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[7]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[7]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[7]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[8]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[8]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[8]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[8]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[8]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[8]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[8]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[8]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[8]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[8]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[8]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[8]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[8]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[9]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[9]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[9]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[9]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[9]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[9]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[9]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[9]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[9]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[9]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[9]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[9]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[9]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[10]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[10]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[10]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[10]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[10]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[10]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[10]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[10]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[10]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[10]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[10]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[10]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[10]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[10]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[10]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[11]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[11]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[11]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[11]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[11]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[11]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[11]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[11]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[11]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[11]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[11]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[11]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[11]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[11]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[11]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[12]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[12]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[12]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[12]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[12]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[12]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[12]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[12]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[12]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[12]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[12]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[12]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[12]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[12]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[12]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[12]);

        state[0]  = _mm512_aesdec_epi128(state[0], rki[13]);
        state[1]  = _mm512_aesdec_epi128(state[1], rki[13]);
        state[2]  = _mm512_aesdec_epi128(state[2], rki[13]);
        state[3]  = _mm512_aesdec_epi128(state[3], rki[13]);
        state[4]  = _mm512_aesdec_epi128(state[4], rki[13]);
        state[5]  = _mm512_aesdec_epi128(state[5], rki[13]);
        state[6]  = _mm512_aesdec_epi128(state[6], rki[13]);
        state[7]  = _mm512_aesdec_epi128(state[7], rki[13]);
        state[8]  = _mm512_aesdec_epi128(state[8], rki[13]);
        state[9]  = _mm512_aesdec_epi128(state[9], rki[13]);
        state[10] = _mm512_aesdec_epi128(state[10], rki[13]);
        state[11] = _mm512_aesdec_epi128(state[11], rki[13]);
        state[12] = _mm512_aesdec_epi128(state[12], rki[13]);
        state[13] = _mm512_aesdec_epi128(state[13], rki[13]);
        state[14] = _mm512_aesdec_epi128(state[14], rki[13]);
        state[15] = _mm512_aesdec_epi128(state[15], rki[13]);

        state[0]  = _mm512_aesdeclast_epi128(state[0], rki[14]);
        state[1]  = _mm512_aesdeclast_epi128(state[1], rki[14]);
        state[2]  = _mm512_aesdeclast_epi128(state[2], rki[14]);
        state[3]  = _mm512_aesdeclast_epi128(state[3], rki[14]);
        state[4]  = _mm512_aesdeclast_epi128(state[4], rki[14]);
        state[5]  = _mm512_aesdeclast_epi128(state[5], rki[14]);
        state[6]  = _mm512_aesdeclast_epi128(state[6], rki[14]);
        state[7]  = _mm512_aesdeclast_epi128(state[7], rki[14]);
        state[8]  = _mm512_aesdeclast_epi128(state[8], rki[14]);
        state[9]  = _mm512_aesdeclast_epi128(state[9], rki[14]);
        state[10] = _mm512_aesdeclast_epi128(state[10], rki[14]);
        state[11] = _mm512_aesdeclast_epi128(state[11], rki[14]);
        state[12] = _mm512_aesdeclast_epi128(state[12], rki[14]);
        state[13] = _mm512_aesdeclast_epi128(state[13], rki[14]);
        state[14] = _mm512_aesdeclast_epi128(state[14], rki[14]);
        state[15] = _mm512_aesdeclast_epi128(state[15], rki[14]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(plaintext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(plaintext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(plaintext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(plaintext + 7 * 64), state[7]);
        _mm512_storeu_si512((void*)(plaintext + 8 * 64), state[8]);
        _mm512_storeu_si512((void*)(plaintext + 9 * 64), state[9]);
        _mm512_storeu_si512((void*)(plaintext + 10 * 64), state[10]);
        _mm512_storeu_si512((void*)(plaintext + 11 * 64), state[11]);
        _mm512_storeu_si512((void*)(plaintext + 12 * 64), state[12]);
        _mm512_storeu_si512((void*)(plaintext + 13 * 64), state[13]);
        _mm512_storeu_si512((void*)(plaintext + 14 * 64), state[14]);
        _mm512_storeu_si512((void*)(plaintext + 15 * 64), state[15]);

        plaintext += 64 * 16, ciphertext += 64 * 16, block_num -= 64;
    }

    while (block_num >= 32)
    {
        __m512i state[8];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[4] = _mm512_loadu_si512((const void*)(ciphertext + 4 * 64));
        state[5] = _mm512_loadu_si512((const void*)(ciphertext + 5 * 64));
        state[6] = _mm512_loadu_si512((const void*)(ciphertext + 6 * 64));
        state[7] = _mm512_loadu_si512((const void*)(ciphertext + 7 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);
        state[4] = _mm512_xor_si512(state[4], rki[0]);
        state[5] = _mm512_xor_si512(state[5], rki[0]);
        state[6] = _mm512_xor_si512(state[6], rki[0]);
        state[7] = _mm512_xor_si512(state[7], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[1]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[1]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[1]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[1]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[2]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[2]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[2]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[2]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[3]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[3]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[3]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[3]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[4]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[4]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[4]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[4]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[5]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[5]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[5]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[5]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[6]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[6]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[6]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[6]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[7]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[7]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[7]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[7]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[8]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[8]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[8]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[8]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[9]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[9]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[9]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[9]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[10]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[10]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[10]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[10]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[10]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[10]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[11]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[11]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[11]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[11]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[11]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[11]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[11]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[12]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[12]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[12]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[12]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[12]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[12]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[12]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[12]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[13]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[13]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[13]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[13]);
        state[4] = _mm512_aesdec_epi128(state[4], rki[13]);
        state[5] = _mm512_aesdec_epi128(state[5], rki[13]);
        state[6] = _mm512_aesdec_epi128(state[6], rki[13]);
        state[7] = _mm512_aesdec_epi128(state[7], rki[13]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[14]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[14]);
        state[2] = _mm512_aesdeclast_epi128(state[2], rki[14]);
        state[3] = _mm512_aesdeclast_epi128(state[3], rki[14]);
        state[4] = _mm512_aesdeclast_epi128(state[4], rki[14]);
        state[5] = _mm512_aesdeclast_epi128(state[5], rki[14]);
        state[6] = _mm512_aesdeclast_epi128(state[6], rki[14]);
        state[7] = _mm512_aesdeclast_epi128(state[7], rki[14]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);
        _mm512_storeu_si512((void*)(plaintext + 4 * 64), state[4]);
        _mm512_storeu_si512((void*)(plaintext + 5 * 64), state[5]);
        _mm512_storeu_si512((void*)(plaintext + 6 * 64), state[6]);
        _mm512_storeu_si512((void*)(plaintext + 7 * 64), state[7]);

        plaintext += 32 * 16, ciphertext += 32 * 16, block_num -= 32;
    }

    while (block_num >= 16)
    {
        __m512i state[4];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[2] = _mm512_loadu_si512((const void*)(ciphertext + 2 * 64));
        state[3] = _mm512_loadu_si512((const void*)(ciphertext + 3 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);
        state[2] = _mm512_xor_si512(state[2], rki[0]);
        state[3] = _mm512_xor_si512(state[3], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[1]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[2]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[3]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[4]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[5]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[6]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[7]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[8]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[9]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[10]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[10]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[11]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[11]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[11]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[12]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[12]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[12]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[12]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[13]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[13]);
        state[2] = _mm512_aesdec_epi128(state[2], rki[13]);
        state[3] = _mm512_aesdec_epi128(state[3], rki[13]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[14]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[14]);
        state[2] = _mm512_aesdeclast_epi128(state[2], rki[14]);
        state[3] = _mm512_aesdeclast_epi128(state[3], rki[14]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);
        _mm512_storeu_si512((void*)(plaintext + 2 * 64), state[2]);
        _mm512_storeu_si512((void*)(plaintext + 3 * 64), state[3]);

        plaintext += 16 * 16, ciphertext += 16 * 16, block_num -= 16;
    }

    while (block_num >= 8)
    {
        __m512i state[2];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[1] = _mm512_loadu_si512((const void*)(ciphertext + 1 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);
        state[1] = _mm512_xor_si512(state[1], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[11]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[12]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[12]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[13]);
        state[1] = _mm512_aesdec_epi128(state[1], rki[13]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[14]);
        state[1] = _mm512_aesdeclast_epi128(state[1], rki[14]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);
        _mm512_storeu_si512((void*)(plaintext + 1 * 64), state[1]);

        plaintext += 8 * 16, ciphertext += 8 * 16, block_num -= 8;
    }

    while (block_num >= 4)
    {
        __m512i state[1];
        state[0] = _mm512_loadu_si512((const void*)(ciphertext + 0 * 64));
        state[0] = _mm512_xor_si512(state[0], rki[0]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[1]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[2]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[3]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[4]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[5]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[6]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[7]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[8]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[9]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[10]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[11]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[12]);

        state[0] = _mm512_aesdec_epi128(state[0], rki[13]);

        state[0] = _mm512_aesdeclast_epi128(state[0], rki[14]);

        _mm512_storeu_si512((void*)(plaintext + 0 * 64), state[0]);

        plaintext += 4 * 16, ciphertext += 4 * 16, block_num -= 4;
    }

    while (block_num != 0)
    {
        __m128i state = _mm_loadu_si128((const __m128i*)ciphertext);
        state         = _mm_xor_si128(state, _mm512_castsi512_si128(rki[0]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[1]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[2]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[3]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[4]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[5]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[6]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[7]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[8]));
        state         = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[9]));
        state = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[10]));
        state = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[11]));
        state = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[12]));
        state = _mm_aesdec_si128(state, _mm512_castsi512_si128(rki[13]));
        state = _mm_aesdeclast_si128(state, _mm512_castsi512_si128(rki[14]));
        _mm_storeu_si128((__m128i*)plaintext, state);

        plaintext += 16, ciphertext += 16, block_num -= 1;
    }
}

void aes128_enc_block(const std::uint8_t round_key[11 * 16],
                      std::uint8_t       ciphertext[16],
                      const std::uint8_t plaintext[16]) noexcept
{
    aes128_enc_blocks(round_key, ciphertext, plaintext, 1);
}

void aes128_dec_block(const std::uint8_t round_key[11 * 16],
                      std::uint8_t       plaintext[16],
                      const std::uint8_t ciphertext[16]) noexcept
{
    aes128_dec_blocks(round_key, plaintext, ciphertext, 1);
}

void aes192_enc_block(const std::uint8_t round_key[13 * 16],
                      std::uint8_t       ciphertext[16],
                      const std::uint8_t plaintext[16]) noexcept
{
    aes192_enc_blocks(round_key, ciphertext, plaintext, 1);
}

void aes192_dec_block(const std::uint8_t round_key[13 * 16],
                      std::uint8_t       plaintext[16],
                      const std::uint8_t ciphertext[16]) noexcept
{
    aes192_dec_blocks(round_key, plaintext, ciphertext, 1);
}

void aes256_enc_block(const std::uint8_t round_key[15 * 16],
                      std::uint8_t       ciphertext[16],
                      const std::uint8_t plaintext[16]) noexcept
{
    aes256_enc_blocks(round_key, ciphertext, plaintext, 1);
}

void aes256_dec_block(const std::uint8_t round_key[15 * 16],
                      std::uint8_t       plaintext[16],
                      const std::uint8_t ciphertext[16]) noexcept
{
    aes256_dec_blocks(round_key, plaintext, ciphertext, 1);
}

} // namespace aes::internal::vaes_avx512

#endif
