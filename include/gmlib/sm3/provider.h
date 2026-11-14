#ifndef SM3_PROVIDER_H
#define SM3_PROVIDER_H

#include <gmlib/hash_lib/provider.h>

namespace sm3 {

using SM3Provider = hash_lib::HashProvider;

/**
 * @brief Select a SM3 implementation.
 * @param[in] algo_name Implementation name, or nullptr for the preferred one.
 * @return A borrowed provider, or nullptr if no implementation is available.
 */
const SM3Provider* get_sm3_provider(const char* algo_name = nullptr) noexcept;

/** @brief Get available implementation names, followed by nullptr. */
const char* const* get_sm3_supported_provider_names() noexcept;

} // namespace sm3

#endif
