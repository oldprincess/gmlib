#include <gmlib/sm3/provider.h>

#include <array>

#if defined(SUPPORT_SM3_YANG15)
#include "provider_sm3_yang15.h"
#endif
#include "provider_sm3_common.h"

namespace sm3 {

using namespace hash_lib::impl;

static const HashProviderEntry* const sm3_providers[] = {
#if defined(SUPPORT_SM3_YANG15)
    &internal::yang15::provider,
#endif
    &internal::common::provider,
};

const SM3Provider* get_sm3_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(  //
            nullptr, sm3_providers, std::size(sm3_providers) //
        );                                                   //
        return default_provider;
    }
    return get_provider(algo_name, sm3_providers, std::size(sm3_providers));
}

const char* const* get_sm3_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(sm3_providers) + 1> result{};
        get_supported_provider_names(                              //
            result.data(), sm3_providers, std::size(sm3_providers) //
        );                                                         //
        return result;
    }();
    return names.data();
}

} // namespace sm3
