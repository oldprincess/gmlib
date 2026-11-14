#include "provider_sha2_common.h"

#include <stdexcept>

#include "sha2_common.h"

namespace sha2::internal::common {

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
        return true;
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
        return true;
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

struct SHA384Traits
{
    static constexpr const char* NAME              = "SHA384";
    static constexpr const char* ALGO_NAME         = SHA2_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = SHA384_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = SHA384_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = SHA384_SECURITY_STRENGTH;

    using Context = SHA384_512Context;

    static bool is_available() noexcept
    {
        return true;
    }

    static constexpr auto init  = sha384_init;
    static constexpr auto reset = sha384_reset;

    static void update_blocks(Context*            ctx,
                              const std::uint8_t* in,
                              std::size_t         block_num)
    {
        if (sha384_update_blocks(ctx, in, block_num) != 0)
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
        if (sha384_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }
};

struct SHA512Traits
{
    static constexpr const char* NAME              = "SHA512";
    static constexpr const char* ALGO_NAME         = SHA2_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = SHA512_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = SHA512_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = SHA512_SECURITY_STRENGTH;

    using Context = SHA384_512Context;

    static bool is_available() noexcept
    {
        return true;
    }

    static constexpr auto init  = sha512_init;
    static constexpr auto reset = sha512_reset;

    static void update_blocks(Context*            ctx,
                              const std::uint8_t* in,
                              std::size_t         block_num)
    {
        if (sha512_update_blocks(ctx, in, block_num) != 0)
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
        if (sha512_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::length_error(
                "Hash input length exceeds the algorithm limit");
        }
    }
};

const HashProviderEntry sha224_provider = HashProviderImpl<SHA224Traits>::entry;

const HashProviderEntry sha256_provider = HashProviderImpl<SHA256Traits>::entry;

const HashProviderEntry sha384_provider = HashProviderImpl<SHA384Traits>::entry;

const HashProviderEntry sha512_provider = HashProviderImpl<SHA512Traits>::entry;

} // namespace sha2::internal::common
