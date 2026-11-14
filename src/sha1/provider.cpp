#include <gmlib/sha1/provider.h>

#include <array>

#if defined(SUPPORT_SHA1_SHA)
#include "provider_sha1_sha.h"
#endif
#include "provider_sha1_common.h"

namespace sha1 {

using namespace hash_lib::impl;

static const HashProviderEntry* const sha1_providers[] = {
#if defined(SUPPORT_SHA1_SHA)
    &internal::sha::provider,
#endif
    &internal::common::provider,
};

const SHA1Provider* get_sha1_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(    //
            nullptr, sha1_providers, std::size(sha1_providers) //
        );                                                     //
        return default_provider;
    }
    return get_provider(algo_name, sha1_providers, std::size(sha1_providers));
}

const char* const* get_sha1_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(sha1_providers) + 1> result{};
        get_supported_provider_names(                                //
            result.data(), sha1_providers, std::size(sha1_providers) //
        );                                                           //
        return result;
    }();
    return names.data();
}

} // namespace sha1
