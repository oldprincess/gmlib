#ifndef HASH_LIB_PROVIDER_H
#define HASH_LIB_PROVIDER_H

#include <gmlib/hash_lib/hash.h>
#include <gmlib/hash_lib/mac.h>

#include <memory>

namespace hash_lib {

/** @brief Factory and identity of a concrete hash implementation. */
struct HashProvider
{
    /** @brief Algorithm name, for example "SM3" or "SHA256". */
    const char* name;

    /** @brief Implementation name. */
    const char* algo_name;

    /**
     * @brief Create an initialized hash context owned by the caller.
     * @note Check this function pointer for nullptr before calling it.
     */
    std::unique_ptr<Hash> (*create_hash)() = nullptr;

    /**
     * @brief Create an HMAC context using this hash implementation.
     * @note Configure a key before computing a MAC. Check this function
     *       pointer for nullptr before calling it.
     */
    std::unique_ptr<Mac> (*create_hmac)() = nullptr;
};

} // namespace hash_lib

#endif
