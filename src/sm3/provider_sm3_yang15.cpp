#if defined(SUPPORT_SM3_YANG15)

#include "provider_sm3_yang15.h"

#include <stdexcept>

#include "sm3_yang15.h"

namespace sm3::internal::yang15 {

using namespace hash_lib::impl;

struct SM3Traits
{
    static constexpr const char* NAME              = "SM3";
    static constexpr const char* ALGO_NAME         = SM3_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = SM3_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = SM3_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = SM3_SECURITY_STRENGTH;

    using Context = SM3Context;

    static bool is_available() noexcept
    {
        return true;
    }

    static constexpr auto init  = sm3_init;
    static constexpr auto reset = sm3_reset;

    static void update_blocks(Context*            ctx,
                              const std::uint8_t* in,
                              std::size_t         block_num)
    {
        if (sm3_update_blocks(ctx, in, block_num) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }

    static void final_block(Context*            ctx,
                            std::uint8_t*       digest,
                            const std::uint8_t* in,
                            std::size_t         inl)
    {
        if (sm3_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }
};

const HashProviderEntry provider = HashProviderImpl<SM3Traits>::entry;

} // namespace sm3::internal::yang15

#endif
