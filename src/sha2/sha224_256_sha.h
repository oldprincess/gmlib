#if defined(SUPPORT_SHA2_SHA)

#ifndef SHA224_256_SHA_H
#define SHA224_256_SHA_H

#include <cstddef>
#include <cstdint>

namespace sha2 {
namespace internal {
namespace sha {

constexpr const char* SHA2_ALGO_NAME = "sha";

constexpr std::size_t SHA224_BLOCK_SIZE        = 64;
constexpr std::size_t SHA224_DIGEST_SIZE       = 28;
constexpr std::size_t SHA224_SECURITY_STRENGTH = 14;

constexpr std::size_t SHA256_BLOCK_SIZE        = 64;
constexpr std::size_t SHA256_DIGEST_SIZE       = 32;
constexpr std::size_t SHA256_SECURITY_STRENGTH = 16;

struct SHA224_256Context
{
    std::uint8_t  state[32];
    std::uint64_t data_bits;
};

/**
 * @brief Initialize a new SHA224 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void sha224_init(SHA224_256Context* ctx) noexcept;

/**
 * @brief Reset a SHA224 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void sha224_reset(SHA224_256Context* ctx) noexcept;

/**
 * @brief Process complete SHA224 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha224_update_blocks(SHA224_256Context*  ctx,
                         const std::uint8_t* in,
                         std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining SHA224 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 28 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha224_final_block(SHA224_256Context*  ctx,
                       std::uint8_t        digest[28],
                       const std::uint8_t* in,
                       std::size_t         inl) noexcept;

/**
 * @brief Initialize a new SHA256 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void sha256_init(SHA224_256Context* ctx) noexcept;

/**
 * @brief Reset a SHA256 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void sha256_reset(SHA224_256Context* ctx) noexcept;

/**
 * @brief Process complete SHA256 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha256_update_blocks(SHA224_256Context*  ctx,
                         const std::uint8_t* in,
                         std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining SHA256 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 32 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha256_final_block(SHA224_256Context*  ctx,
                       std::uint8_t        digest[32],
                       const std::uint8_t* in,
                       std::size_t         inl) noexcept;

} // namespace sha
} // namespace internal
} // namespace sha2

#endif

#endif
