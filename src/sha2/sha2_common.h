#ifndef SHA2_COMMON_H
#define SHA2_COMMON_H

#include <cstddef>
#include <cstdint>

namespace sha2 {
namespace internal {
namespace common {

constexpr const char* SHA2_ALGO_NAME = "common";

constexpr std::size_t SHA224_BLOCK_SIZE        = 64;
constexpr std::size_t SHA224_DIGEST_SIZE       = 28;
constexpr std::size_t SHA224_SECURITY_STRENGTH = 14;

constexpr std::size_t SHA256_BLOCK_SIZE        = 64;
constexpr std::size_t SHA256_DIGEST_SIZE       = 32;
constexpr std::size_t SHA256_SECURITY_STRENGTH = 16;

constexpr std::size_t SHA384_BLOCK_SIZE        = 128;
constexpr std::size_t SHA384_DIGEST_SIZE       = 48;
constexpr std::size_t SHA384_SECURITY_STRENGTH = 24;

constexpr std::size_t SHA512_BLOCK_SIZE        = 128;
constexpr std::size_t SHA512_DIGEST_SIZE       = 64;
constexpr std::size_t SHA512_SECURITY_STRENGTH = 32;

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

struct SHA384_512Context
{
    std::uint8_t  state[64];
    std::uint64_t data_bits_h;
    std::uint64_t data_bits_l;
};

/**
 * @brief Initialize a new SHA384 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void sha384_init(SHA384_512Context* ctx) noexcept;

/**
 * @brief Reset a SHA384 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void sha384_reset(SHA384_512Context* ctx) noexcept;

/**
 * @brief Process complete SHA384 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha384_update_blocks(SHA384_512Context*  ctx,
                         const std::uint8_t* in,
                         std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining SHA384 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 48 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha384_final_block(SHA384_512Context*  ctx,
                       std::uint8_t        digest[48],
                       const std::uint8_t* in,
                       std::size_t         inl) noexcept;

/**
 * @brief Initialize a new SHA512 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void sha512_init(SHA384_512Context* ctx) noexcept;

/**
 * @brief Reset a SHA512 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void sha512_reset(SHA384_512Context* ctx) noexcept;

/**
 * @brief Process complete SHA512 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha512_update_blocks(SHA384_512Context*  ctx,
                         const std::uint8_t* in,
                         std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining SHA512 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 64 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sha512_final_block(SHA384_512Context*  ctx,
                       std::uint8_t        digest[64],
                       const std::uint8_t* in,
                       std::size_t         inl) noexcept;

} // namespace common
} // namespace internal
} // namespace sha2

#endif
