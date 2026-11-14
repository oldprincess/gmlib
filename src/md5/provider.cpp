#include <gmlib/md5/provider.h>

#include <array>

#include "provider_md5_common.h"

namespace md5 {

using namespace hash_lib::impl;

static const HashProviderEntry* const md5_providers[] = {
    &internal::common::provider,
};

const MD5Provider* get_md5_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(  //
            nullptr, md5_providers, std::size(md5_providers) //
        );                                                   //
        return default_provider;
    }
    return get_provider(algo_name, md5_providers, std::size(md5_providers));
}

const char* const* get_md5_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(md5_providers) + 1> result{};
        get_supported_provider_names(                              //
            result.data(), md5_providers, std::size(md5_providers) //
        );                                                         //
        return result;
    }();
    return names.data();
}

} // namespace md5
