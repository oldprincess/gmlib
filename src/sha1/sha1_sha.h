#if defined(SUPPORT_SHA1_SHA)

#ifndef SHA1_INTERNAL_SHA1_SHA_H
#define SHA1_INTERNAL_SHA1_SHA_H

#include <cstddef>
#include <cstdint>

namespace sha1::internal::sha {

constexpr const char* SHA1_ALGO_NAME = "sha";

constexpr std::size_t SHA1_BLOCK_SIZE        = 64;
constexpr std::size_t SHA1_DIGEST_SIZE       = 20;
constexpr std::size_t SHA1_SECURITY_STRENGTH = 10;

struct SHA1Context
{
    std::uint32_t state[5];
    std::uint64_t data_bits;
};

/**
 * @brief Initialize a new SHA1 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void sha1_init(SHA1Context* ctx) noexcept;

/**
 * @brief Reset a SHA1 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void sha1_reset(SHA1Context* ctx) noexcept;

/**
 * @brief Process complete SHA1 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha1_update_blocks(SHA1Context*        ctx,
                       const std::uint8_t* in,
                       std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining SHA1 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 20 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha1_final_block(SHA1Context*        ctx,
                     std::uint8_t        digest[20],
                     const std::uint8_t* in,
                     std::size_t         inl) noexcept;

} // namespace sha1::internal::sha

#endif

#endif
