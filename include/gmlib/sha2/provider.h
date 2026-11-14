#ifndef SHA2_PROVIDER_H
#define SHA2_PROVIDER_H

#include <gmlib/hash_lib/provider.h>

namespace sha2 {

using SHA224Provider = hash_lib::HashProvider;

/**
 * @brief Select a SHA224 implementation.
 * @param[in] algo_name Implementation name, or nullptr for the preferred one.
 * @return A borrowed provider, or nullptr if no implementation is available.
 */
const SHA224Provider* get_sha224_provider(
    const char* algo_name = nullptr) noexcept;

/** @brief Get available implementation names, followed by nullptr. */
const char* const* get_sha224_supported_provider_names() noexcept;

using SHA256Provider = hash_lib::HashProvider;

/**
 * @brief Select a SHA256 implementation.
 * @param[in] algo_name Implementation name, or nullptr for the preferred one.
 * @return A borrowed provider, or nullptr if no implementation is available.
 */
const SHA256Provider* get_sha256_provider(
    const char* algo_name = nullptr) noexcept;

/** @brief Get available implementation names, followed by nullptr. */
const char* const* get_sha256_supported_provider_names() noexcept;

using SHA384Provider = hash_lib::HashProvider;

/**
 * @brief Select a SHA384 implementation.
 * @param[in] algo_name Implementation name, or nullptr for the preferred one.
 * @return A borrowed provider, or nullptr if no implementation is available.
 */
const SHA384Provider* get_sha384_provider(
    const char* algo_name = nullptr) noexcept;

/** @brief Get available implementation names, followed by nullptr. */
const char* const* get_sha384_supported_provider_names() noexcept;

using SHA512Provider = hash_lib::HashProvider;

/**
 * @brief Select a SHA512 implementation.
 * @param[in] algo_name Implementation name, or nullptr for the preferred one.
 * @return A borrowed provider, or nullptr if no implementation is available.
 */
const SHA512Provider* get_sha512_provider(
    const char* algo_name = nullptr) noexcept;

/** @brief Get available implementation names, followed by nullptr. */
const char* const* get_sha512_supported_provider_names() noexcept;

} // namespace sha2

#endif
