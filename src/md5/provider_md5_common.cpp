#include "provider_md5_common.h"

#include "md5_common.h"

namespace md5::internal::common {

using namespace hash_lib::impl;

struct MD5Traits
{
    static constexpr const char* NAME              = "MD5";
    static constexpr const char* ALGO_NAME         = MD5_ALGO_NAME;
    static constexpr std::size_t BLOCK_SIZE        = MD5_BLOCK_SIZE;
    static constexpr std::size_t DIGEST_SIZE       = MD5_DIGEST_SIZE;
    static constexpr std::size_t SECURITY_STRENGTH = MD5_SECURITY_STRENGTH;

    using Context = MD5Context;

    static bool is_available() noexcept
    {
        return true;
    }

    static constexpr auto init          = md5_init;
    static constexpr auto reset         = md5_reset;
    static constexpr auto update_blocks = md5_update_blocks;
    static constexpr auto final_block   = md5_final_block;
};

const HashProviderEntry provider = HashProviderImpl<MD5Traits>::entry;

} // namespace md5::internal::common
