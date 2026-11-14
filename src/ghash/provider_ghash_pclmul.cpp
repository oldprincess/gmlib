#if defined(SUPPORT_GHASH_PCLMUL)

#include "provider_ghash_pclmul.h"

#include <gmlib/cpuinfo/cpuinfo.h>
#include <gmlib/hash_lib/impl/hash_impl.h>

#include <cstring>
#include <stdexcept>

#include "ghash_pclmul.h"

namespace ghash::internal::pclmul {

using namespace hash_lib::impl;

struct GHashTraits
{
    static constexpr const char* NAME              = "GHash";
    static constexpr const char* ALGO_NAME         = GHASH_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = GHASH_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = GHASH_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = 0;

    using Context = GHashCTX;

    static void init(Context*) noexcept
    {
    }

    static constexpr auto update_blocks = ghash_update_blocks;

    static void final_block(Context*            ctx,
                            std::uint8_t*       digest,
                            const std::uint8_t* in,
                            std::size_t         inl)
    {
        if (ghash_final_block(ctx, digest, in, inl) != 0)
        {
            throw std::runtime_error("ghash final block error");
        }
    }
};

class GHashImpl : public HashImpl<GHashTraits>
{
public:
    void init() override
    {
        HashImpl<GHashTraits>::init();
        ghash_reset(&this->ctx_);
    }

    void init(const std::uint8_t H[16]) noexcept
    {
        ghash_init(&this->ctx_, H);
    }

    std::unique_ptr<hash_lib::Hash> clone() const override
    {
        return std::make_unique<GHashImpl>(*this);
    }

    void ctrl(const char* cmd, std::size_t argc, void* argv[]) override
    {
        if (cmd != nullptr && std::strcmp(cmd, "init") == 0)
        {
            if (argc != 1 || argv == nullptr || argv[0] == nullptr)
            {
                throw std::invalid_argument(
                    "GHashImpl ctrl init requires 1 argument");
            }
            const auto* key = *static_cast<const std::uint8_t**>(argv[0]);
            if (key == nullptr)
            {
                throw std::invalid_argument("GHashImpl init requires a key");
            }
            this->init(key);
            return;
        }
        throw std::runtime_error("GHashImpl does not support ctrl");
    }
};

bool provider_available()
{
    return cpuinfo::x86_64::cpu_supports_pclmulqdq() &&
           cpuinfo::x86_64::cpu_supports_sse2() &&
           cpuinfo::x86_64::cpu_supports_ssse3();
}

hash_lib::Hash::HashPtr create_hash()
{
    return std::make_unique<GHashImpl>();
}

} // namespace ghash::internal::pclmul

#endif
