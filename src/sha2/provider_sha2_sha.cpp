#if defined(SUPPORT_SHA2_SHA)

#include "provider_sha2_sha.h"

#include <gmlib/cpuinfo/cpuinfo.h>

#include <stdexcept>

#include "sha224_256_sha.h"

namespace sha2::internal::sha {

using namespace hash_lib::impl;

struct SHA224Traits
{
    static constexpr const char* NAME              = "SHA224";
    static constexpr const char* ALGO_NAME         = SHA2_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = SHA224_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = SHA224_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = SHA224_SECURITY_STRENGTH;

    using Context = SHA224_256Context;

    static bool is_available() noexcept
    {
        return cpuinfo::x86_64::cpu_supports_sha() &&
               cpuinfo::x86_64::cpu_supports_sse4_1();
    }

    static constexpr auto init  = sha224_init;
    static constexpr auto reset = sha224_reset;

    static void update_blocks(Context*            ctx,
                              const std::uint8_t* in,
                              std::size_t         block_num)
    {
        if (sha224_update_blocks(ctx, in, block_num) != 0)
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
        if (sha224_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }
};

struct SHA256Traits
{
    static constexpr const char* NAME              = "SHA256";
    static constexpr const char* ALGO_NAME         = SHA2_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = SHA256_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = SHA256_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = SHA256_SECURITY_STRENGTH;

    using Context = SHA224_256Context;

    static bool is_available() noexcept
    {
        return cpuinfo::x86_64::cpu_supports_sha() &&
               cpuinfo::x86_64::cpu_supports_sse4_1();
    }

    static constexpr auto init  = sha256_init;
    static constexpr auto reset = sha256_reset;

    static void update_blocks(Context*            ctx,
                              const std::uint8_t* in,
                              std::size_t         block_num)
    {
        if (sha256_update_blocks(ctx, in, block_num) != 0)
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
        if (sha256_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }
};

const HashProviderEntry sha224_provider = HashProviderImpl<SHA224Traits>::entry;

const HashProviderEntry sha256_provider = HashProviderImpl<SHA256Traits>::entry;

} // namespace sha2::internal::sha

#endif
