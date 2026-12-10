#ifndef UBLOCK_INTERNAL_UBLOCK_LUT_H
#define UBLOCK_INTERNAL_UBLOCK_LUT_H

#include <cstddef>
#include <cstdint>

namespace ublock::internal::lut {

constexpr const char* UBLOCK_ALGO_NAME = "lut";

constexpr std::size_t UBLOCK128128_BLOCK_SIZE   = 16;
constexpr std::size_t UBLOCK128128_USER_KEY_LEN = 16;
constexpr std::size_t UBLOCK128128_PARALLEL_NUM = 1;

constexpr std::size_t UBLOCK128256_BLOCK_SIZE   = 16;
constexpr std::size_t UBLOCK128256_USER_KEY_LEN = 32;
constexpr std::size_t UBLOCK128256_PARALLEL_NUM = 1;

constexpr std::size_t UBLOCK256256_BLOCK_SIZE   = 32;
constexpr std::size_t UBLOCK256256_USER_KEY_LEN = 32;
constexpr std::size_t UBLOCK256256_PARALLEL_NUM = 1;

struct UBlock128128RoundKey
{
    std::uint32_t round_key[17][4];
};

struct UBlock128256RoundKey
{
    std::uint32_t round_key[25][4];
};

struct UBlock256256RoundKey
{
    std::uint32_t round_key[25][8];
};

// ****************************************
// ********** uBlock 128/128 **************
// ****************************************

/**
 * @brief                   uBlock key initialization.
 * @param[out]  round_key   Round-key context.
 * @param[in]   user_key    Secret key.
 */
void ublock128128_enc_key_init(UBlock128128RoundKey* round_key,
                               const std::uint8_t    user_key[16]) noexcept;

/**
 * @brief                   uBlock decryption key initialization.
 * @param[out]  round_key   Decryption round-key context.
 * @param[in]   user_key    Secret key.
 */
void ublock128128_dec_key_init(UBlock128128RoundKey* round_key,
                               const std::uint8_t    user_key[16]) noexcept;

/**
 * @brief                   uBlock block encryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  ciphertext  Ciphertext buffer.
 * @param[in]   plaintext   Plaintext buffer.
 */
void ublock128128_enc_block(const UBlock128128RoundKey* round_key,
                            std::uint8_t                ciphertext[16],
                            const std::uint8_t          plaintext[16]) noexcept;

/**
 * @brief                   uBlock block decryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  plaintext   Plaintext buffer.
 * @param[in]   ciphertext  Ciphertext buffer.
 */
void ublock128128_dec_block(const UBlock128128RoundKey* round_key,
                            std::uint8_t                plaintext[16],
                            const std::uint8_t ciphertext[16]) noexcept;

/**
 * @brief                   uBlock block encryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  ciphertext  Ciphertext buffer.
 * @param[in]   plaintext   Plaintext buffer.
 * @param[in]   block_num   Number of blocks.
 */
void ublock128128_enc_blocks(const UBlock128128RoundKey* round_key,
                             std::uint8_t*               ciphertext,
                             const std::uint8_t*         plaintext,
                             std::size_t                 block_num) noexcept;

/**
 * @brief                   uBlock block decryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  plaintext   Plaintext buffer.
 * @param[in]   ciphertext  Ciphertext buffer.
 * @param[in]   block_num   Number of blocks.
 */
void ublock128128_dec_blocks(const UBlock128128RoundKey* round_key,
                             std::uint8_t*               plaintext,
                             const std::uint8_t*         ciphertext,
                             std::size_t                 block_num) noexcept;

// ****************************************
// ********** uBlock 128/256 **************
// ****************************************

/**
 * @brief                   uBlock key initialization.
 * @param[out]  round_key   Round-key context.
 * @param[in]   user_key    Secret key.
 */
void ublock128256_enc_key_init(UBlock128256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief                   uBlock decryption key initialization.
 * @param[out]  round_key   Decryption round-key context.
 * @param[in]   user_key    Secret key.
 */
void ublock128256_dec_key_init(UBlock128256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief                   uBlock block encryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  ciphertext  Ciphertext buffer.
 * @param[in]   plaintext   Plaintext buffer.
 */
void ublock128256_enc_block(const UBlock128256RoundKey* round_key,
                            std::uint8_t                ciphertext[16],
                            const std::uint8_t          plaintext[16]) noexcept;

/**
 * @brief                   uBlock block decryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  plaintext   Plaintext buffer.
 * @param[in]   ciphertext  Ciphertext buffer.
 */
void ublock128256_dec_block(const UBlock128256RoundKey* round_key,
                            std::uint8_t                plaintext[16],
                            const std::uint8_t ciphertext[16]) noexcept;

/**
 * @brief                   uBlock block encryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  ciphertext  Ciphertext buffer.
 * @param[in]   plaintext   Plaintext buffer.
 * @param[in]   block_num   Number of blocks.
 */
void ublock128256_enc_blocks(const UBlock128256RoundKey* round_key,
                             std::uint8_t*               ciphertext,
                             const std::uint8_t*         plaintext,
                             std::size_t                 block_num) noexcept;

/**
 * @brief                   uBlock block decryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  plaintext   Plaintext buffer.
 * @param[in]   ciphertext  Ciphertext buffer.
 * @param[in]   block_num   Number of blocks.
 */
void ublock128256_dec_blocks(const UBlock128256RoundKey* round_key,
                             std::uint8_t*               plaintext,
                             const std::uint8_t*         ciphertext,
                             std::size_t                 block_num) noexcept;

// ****************************************
// ********** uBlock 256/256 **************
// ****************************************

/**
 * @brief                   uBlock key initialization.
 * @param[out]  round_key   Round-key context.
 * @param[in]   user_key    Secret key.
 */
void ublock256256_enc_key_init(UBlock256256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief                   uBlock decryption key initialization.
 * @param[out]  round_key   Decryption round-key context.
 * @param[in]   user_key    Secret key.
 */
void ublock256256_dec_key_init(UBlock256256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief                   uBlock block encryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  ciphertext  Ciphertext buffer.
 * @param[in]   plaintext   Plaintext buffer.
 */
void ublock256256_enc_block(const UBlock256256RoundKey* round_key,
                            std::uint8_t                ciphertext[32],
                            const std::uint8_t          plaintext[32]) noexcept;

/**
 * @brief                   uBlock block decryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  plaintext   Plaintext buffer.
 * @param[in]   ciphertext  Ciphertext buffer.
 */
void ublock256256_dec_block(const UBlock256256RoundKey* round_key,
                            std::uint8_t                plaintext[32],
                            const std::uint8_t ciphertext[32]) noexcept;

/**
 * @brief                   uBlock block encryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  ciphertext  Ciphertext buffer.
 * @param[in]   plaintext   Plaintext buffer.
 * @param[in]   block_num   Number of blocks.
 */
void ublock256256_enc_blocks(const UBlock256256RoundKey* round_key,
                             std::uint8_t*               ciphertext,
                             const std::uint8_t*         plaintext,
                             std::size_t                 block_num) noexcept;

/**
 * @brief                   uBlock block decryption.
 * @param[in]   round_key   Round-key context.
 * @param[out]  plaintext   Plaintext buffer.
 * @param[in]   ciphertext  Ciphertext buffer.
 * @param[in]   block_num   Number of blocks.
 */
void ublock256256_dec_blocks(const UBlock256256RoundKey* round_key,
                             std::uint8_t*               plaintext,
                             const std::uint8_t*         ciphertext,
                             std::size_t                 block_num) noexcept;

}; // namespace ublock::internal::lut

#endif
