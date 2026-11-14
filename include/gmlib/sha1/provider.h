#ifndef SHA1_PROVIDER_H
#define SHA1_PROVIDER_H

#include <gmlib/hash_lib/provider.h>

namespace sha1 {

using SHA1Provider = hash_lib::HashProvider;

/**
 * @brief Select a SHA1 implementation.
 * @param[in] algo_name Implementation name, or nullptr for the preferred one.
 * @return A borrowed provider, or nullptr if no implementation is available.
 */
const SHA1Provider* get_sha1_provider(const char* algo_name = nullptr) noexcept;

/** @brief Get available implementation names, followed by nullptr. */
const char* const* get_sha1_supported_provider_names() noexcept;

} // namespace sha1

#endif
