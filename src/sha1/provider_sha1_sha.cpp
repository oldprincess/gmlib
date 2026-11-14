#if defined(SUPPORT_SHA1_SHA)

#include "provider_sha1_sha.h"

#include <gmlib/cpuinfo/cpuinfo.h>

#include <stdexcept>

#include "sha1_sha.h"

namespace sha1::internal::sha {

using namespace hash_lib::impl;

struct SHA1Traits
{
    static constexpr const char* NAME              = "SHA1";
    static constexpr const char* ALGO_NAME         = SHA1_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = SHA1_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = SHA1_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = SHA1_SECURITY_STRENGTH;

    using Context = SHA1Context;

    static bool is_available() noexcept
    {
        return cpuinfo::x86_64::cpu_supports_sha() &&
               cpuinfo::x86_64::cpu_supports_sse4_1();
    }

    static constexpr auto init  = sha1_init;
    static constexpr auto reset = sha1_reset;

    static void update_blocks(Context*            ctx,
                              const std::uint8_t* in,
                              std::size_t         block_num)
    {
        if (sha1_update_blocks(ctx, in, block_num) != 0)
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
        if (sha1_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }
};

const HashProviderEntry provider = HashProviderImpl<SHA1Traits>::entry;

} // namespace sha1::internal::sha

#endif
