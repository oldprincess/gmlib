#ifndef MD5_INTERNAL_MD5_COMMON_H
#define MD5_INTERNAL_MD5_COMMON_H

#include <cstddef>
#include <cstdint>

namespace md5::internal::common {

constexpr const char* MD5_ALGO_NAME = "common";

constexpr std::size_t MD5_BLOCK_SIZE        = 64;
constexpr std::size_t MD5_DIGEST_SIZE       = 16;
constexpr std::size_t MD5_SECURITY_STRENGTH = 8;

struct MD5Context
{
    std::uint32_t state[4];
    std::uint64_t data_bits;
};

/**
 * @brief Initialize a new MD5 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void md5_init(MD5Context* ctx) noexcept;

/**
 * @brief Reset a MD5 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void md5_reset(MD5Context* ctx) noexcept;

/**
 * @brief Process complete MD5 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 */
void md5_update_blocks(MD5Context*         ctx,
                       const std::uint8_t* in,
                       std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining MD5 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 16 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 */
void md5_final_block(MD5Context*         ctx,
                     std::uint8_t        digest[16],
                     const std::uint8_t* in,
                     std::size_t         inl) noexcept;

} // namespace md5::internal::common

#endif