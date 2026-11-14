#ifndef SHA2_INTERNAL_PROVIDER_SHA2_COMMON_H
#define SHA2_INTERNAL_PROVIDER_SHA2_COMMON_H

#include <gmlib/hash_lib/impl/hash_provider_impl.h>

namespace sha2::internal::common {

extern const hash_lib::impl::HashProviderEntry sha224_provider;
extern const hash_lib::impl::HashProviderEntry sha256_provider;
extern const hash_lib::impl::HashProviderEntry sha384_provider;
extern const hash_lib::impl::HashProviderEntry sha512_provider;

} // namespace sha2::internal::common

#endif
