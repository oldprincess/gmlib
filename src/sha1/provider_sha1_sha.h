#if defined(SUPPORT_SHA1_SHA)

#ifndef SHA1_INTERNAL_PROVIDER_SHA1_SHA_H
#define SHA1_INTERNAL_PROVIDER_SHA1_SHA_H

#include <gmlib/hash_lib/impl/hash_provider_impl.h>

namespace sha1::internal::sha {

extern const hash_lib::impl::HashProviderEntry provider;

} // namespace sha1::internal::sha

#endif

#endif
