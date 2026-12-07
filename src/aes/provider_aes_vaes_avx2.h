#if defined(SUPPORT_AES_VAES_AVX2)

#ifndef AES_INTERNAL_PROVIDER_AES_VAES_AVX2_H
#define AES_INTERNAL_PROVIDER_AES_VAES_AVX2_H

#include <gmlib/block_cipher_mode/impl/block_cipher_mode_provider_impl.h>

namespace aes::internal::vaes_avx2 {

extern const block_cipher_mode::impl::BlockCipherModeProviderEntry provider_128;

extern const block_cipher_mode::impl::BlockCipherModeProviderEntry provider_192;

extern const block_cipher_mode::impl::BlockCipherModeProviderEntry provider_256;

} // namespace aes::internal::vaes_avx2

#endif

#endif
