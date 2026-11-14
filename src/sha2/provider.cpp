#include <gmlib/sha2/provider.h>

#include <array>

#if defined(SUPPORT_SHA2_SHA)
#include "provider_sha2_sha.h"
#endif
#include "provider_sha2_common.h"

namespace sha2 {

using namespace hash_lib::impl;

static const HashProviderEntry* const sha224_providers[] = {
#if defined(SUPPORT_SHA2_SHA)
    &internal::sha::sha224_provider,
#endif
    &internal::common::sha224_provider,
};

static const HashProviderEntry* const sha256_providers[] = {
#if defined(SUPPORT_SHA2_SHA)
    &internal::sha::sha256_provider,
#endif
    &internal::common::sha256_provider,
};

static const HashProviderEntry* const sha384_providers[] = {
    &internal::common::sha384_provider,
};

static const HashProviderEntry* const sha512_providers[] = {
    &internal::common::sha512_provider,
};

const SHA224Provider* get_sha224_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(        //
            nullptr, sha224_providers, std::size(sha224_providers) //
        );                                                         //
        return default_provider;
    }
    return get_provider(                                         //
        algo_name, sha224_providers, std::size(sha224_providers) //
    );                                                           //
}

const char* const* get_sha224_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(sha224_providers) + 1> result{};
        get_supported_provider_names(                                    //
            result.data(), sha224_providers, std::size(sha224_providers) //
        );                                                               //
        return result;
    }();
    return names.data();
}

const SHA256Provider* get_sha256_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(        //
            nullptr, sha256_providers, std::size(sha256_providers) //
        );                                                         //
        return default_provider;
    }
    return get_provider(                                         //
        algo_name, sha256_providers, std::size(sha256_providers) //
    );                                                           //
}

const char* const* get_sha256_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(sha256_providers) + 1> result{};
        get_supported_provider_names(                                    //
            result.data(), sha256_providers, std::size(sha256_providers) //
        );                                                               //
        return result;
    }();
    return names.data();
}

const SHA384Provider* get_sha384_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(        //
            nullptr, sha384_providers, std::size(sha384_providers) //
        );                                                         //
        return default_provider;
    }
    return get_provider(                                         //
        algo_name, sha384_providers, std::size(sha384_providers) //
    );                                                           //
}

const char* const* get_sha384_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(sha384_providers) + 1> result{};
        get_supported_provider_names(                                    //
            result.data(), sha384_providers, std::size(sha384_providers) //
        );                                                               //
        return result;
    }();
    return names.data();
}

const SHA512Provider* get_sha512_provider(const char* algo_name) noexcept
{
    if (algo_name == nullptr)
    {
        static const auto* default_provider = get_provider(        //
            nullptr, sha512_providers, std::size(sha512_providers) //
        );                                                         //
        return default_provider;
    }
    return get_provider(                                         //
        algo_name, sha512_providers, std::size(sha512_providers) //
    );                                                           //
}

const char* const* get_sha512_supported_provider_names() noexcept
{
    static const auto names = []() {
        std::array<const char*, std::size(sha512_providers) + 1> result{};
        get_supported_provider_names(                                    //
            result.data(), sha512_providers, std::size(sha512_providers) //
        );                                                               //
        return result;
    }();
    return names.data();
}

} // namespace sha2
