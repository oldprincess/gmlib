#if defined(SUPPORT_SHA2_SHA)

#ifndef SHA2_INTERNAL_PROVIDER_SHA2_SHA_H
#define SHA2_INTERNAL_PROVIDER_SHA2_SHA_H

#include <gmlib/hash_lib/impl/hash_provider_impl.h>

namespace sha2::internal::sha {

extern const hash_lib::impl::HashProviderEntry sha224_provider;
extern const hash_lib::impl::HashProviderEntry sha256_provider;

} // namespace sha2::internal::sha

#endif

#endif
