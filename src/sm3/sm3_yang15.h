#if defined(SUPPORT_SM3_YANG15)

#ifndef SM3_INTERNAL_SM3_YANG15_H
#define SM3_INTERNAL_SM3_YANG15_H

#include <cstddef>
#include <cstdint>

namespace sm3::internal::yang15 {

constexpr const char* SM3_ALGO_NAME = "yang15";

constexpr std::size_t SM3_BLOCK_SIZE        = 64;
constexpr std::size_t SM3_DIGEST_SIZE       = 32;
constexpr std::size_t SM3_SECURITY_STRENGTH = 16;

struct SM3Context
{
    std::uint32_t state[8];
    std::uint64_t data_bits;
};

/**
 * @brief Initialize a new SM3 computation.
 * @param[out] ctx Context receiving the initial state and zero bit count.
 */
void sm3_init(SM3Context* ctx) noexcept;

/**
 * @brief Reset a SM3 context for a new message.
 * @param[out] ctx Context to reinitialize.
 */
void sm3_reset(SM3Context* ctx) noexcept;

/**
 * @brief Process complete SM3 input blocks.
 * @param[in,out] ctx       Chaining state and processed message bit count.
 * @param[in]     in        Input containing block_num complete blocks.
 *                          May be null when block_num is zero.
 * @param[in]     block_num Number of complete input blocks.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sm3_update_blocks(SM3Context*         ctx,
                      const std::uint8_t* in,
                      std::size_t         block_num) noexcept;

/**
 * @brief Pad the remaining SM3 input and write the digest.
 * @param[in,out] ctx    Chaining state and processed message bit count.
 * @param[out]    digest Output buffer receiving 32 digest bytes.
 * @param[in]     in     Remaining input containing fewer than one block.
 * @param[in]     inl    Number of remaining input bytes.
 * @return 0 on success, or -1 if the message bit count overflows.
 */
int sm3_final_block(SM3Context*         ctx,
                    std::uint8_t        digest[32],
                    const std::uint8_t* in,
                    std::size_t         inl) noexcept;

} // namespace sm3::internal::yang15

#endif
#endif
