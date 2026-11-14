#ifndef HASH_LIB_IMPL_HASH_PROVIDER_IMPL_H
#define HASH_LIB_IMPL_HASH_PROVIDER_IMPL_H

#include <gmlib/hash_lib/impl/hash_impl.h>
#include <gmlib/hash_lib/impl/hmac_impl.h>
#include <gmlib/hash_lib/provider.h>

#include <cstring>

namespace hash_lib::impl {

struct HashProviderEntry
{
    bool (*is_available)() noexcept;

    HashProvider provider;
};

template <typename Traits>
struct HashProviderImpl
{
    static inline const HashProviderEntry entry = {
        Traits::is_available,
        {
            Traits::NAME,
            Traits::ALGO_NAME,
            []() -> std::unique_ptr<Hash> {
                return std::make_unique<HashImpl<Traits>>();
            },
            []() -> std::unique_ptr<Mac> {
                return std::make_unique<HMacImpl<HashImpl<Traits>>>();
            },
        },
    };
};

/**
 * @brief Select an available implementation from one algorithm's provider list.
 * @param[in] algo_name Implementation name, or nullptr to select the first
 *                      available entry in priority order.
 * @param[in] provider_entry_lst List of valid entries for one hash algorithm.
 * @param[in] provider_entry_lst_len Number of entries in the list.
 * @return A provider owned by its entry, or nullptr if none matches.
 */
inline const HashProvider* get_provider(
    const char*                    algo_name,
    const HashProviderEntry* const provider_entry_lst[],
    std::size_t                    provider_entry_lst_len) noexcept
{
    for (std::size_t i = 0; i < provider_entry_lst_len; ++i)
    {
        const HashProviderEntry* entry = provider_entry_lst[i];
        if (entry->is_available() &&
            (algo_name == nullptr ||
             std::strcmp(entry->provider.algo_name, algo_name) == 0))
        {
            return &entry->provider;
        }
    }
    return nullptr;
}

/**
 * @brief Enumerate available implementation names in provider priority order.
 * @param[out] names_buffer Receives borrowed names followed by nullptr.
 * @param[in] provider_entry_lst List of valid entries for one hash algorithm.
 * @param[in] provider_entry_lst_len Number of entries in the list.
 * @pre names_buffer holds at least provider_entry_lst_len + 1 pointers.
 */
inline void get_supported_provider_names(
    const char**                   names_buffer,
    const HashProviderEntry* const provider_entry_lst[],
    std::size_t                    provider_entry_lst_len) noexcept
{
    std::size_t index = 0;
    for (std::size_t i = 0; i < provider_entry_lst_len; ++i)
    {
        if (provider_entry_lst[i]->is_available())
        {
            names_buffer[index++] = provider_entry_lst[i]->provider.algo_name;
        }
    }
    names_buffer[index] = nullptr;
}

} // namespace hash_lib::impl

#endif
