#ifndef HASH_LIB_MAC_H
#define HASH_LIB_MAC_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>

namespace hash_lib {

/**
 * @brief Common interface for message authentication code contexts.
 */
class Mac
{
public:
    using MacPtr = std::unique_ptr<Mac>;

    /**
     * @brief Destroy the MAC context.
     */
    virtual ~Mac() = default;

public:
    /**
     * @brief Get the MAC algorithm name.
     *
     * @details Returns a name such as "HMAC", "CMAC" or "GMAC". Corresponds
     *          to EVP_MAC_get0_name() in OpenSSL.
     *
     * @return A borrowed pointer to a null-terminated algorithm name.
     *
     * @note The name remains valid for the lifetime of this context. The
     *       caller must not modify or free the returned string.
     *
     * @throws std::runtime_error If the operation is not supported.
     */
    virtual const char* get_name() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the concrete implementation name.
     *
     * @details Identifies the implementation, for example "common". This
     *          gmlib interface follows Hash::get_impl_algo(). Use
     *          set_digest() to select the underlying HMAC digest.
     *
     * @return A borrowed pointer to a null-terminated implementation name.
     *
     * @note The name remains valid for the lifetime of this context. The
     *       caller must not modify or free the returned string.
     *
     * @throws std::runtime_error If the operation is not supported.
     */
    virtual const char* get_impl_algo() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the authentication security strength.
     *
     * @details This gmlib query reports authentication strength for the
     *          current algorithm, key and configuration. The result is
     *          expressed in bytes, independently of the MAC output length.
     *
     * @return The security strength in bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual std::size_t get_security_strength() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Create an independent copy of this MAC context.
     *
     * @details Corresponds to OSSL_FUNC_mac_dupctx in OpenSSL. Copies the
     *          key, configuration and computation state.
     *
     * @return A new MAC context owned by the caller.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual std::unique_ptr<Mac> clone() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Replace this context with an independent copy of another.
     *
     * @details This gmlib operation leaves the source unchanged.
     *
     * @param[in] other Source with matching algorithm, implementation and
     *                  state format.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void copy_from(const Mac& other)
    {
        (void)other;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the fixed serialized context size.
     *
     * @details This is a gmlib state-exchange operation.
     *
     * @return The required buffer size in bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual std::size_t get_serialized_size() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Save the complete MAC computation state.
     *
     * @details Provide at least get_serialized_size() bytes without
     *          overlapping this context. State exchange requires the same
     *          build and matching algorithm and implementation names. The
     *          state may contain key data.
     *
     * @param[out] out Non-null buffer receiving the serialized state.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see deserialize()
     */
    virtual void serialize(std::uint8_t* out) const
    {
        (void)out;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Restore a previously saved MAC computation state.
     *
     * @details The caller must supply get_serialized_size() valid bytes from
     *          a compatible context in the same build. The input must not
     *          overlap this context. This operation does not validate the
     *          buffer length.
     *
     * @param[in] in Non-null buffer containing compatible serialized state.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see serialize()
     */
    virtual void deserialize(const std::uint8_t* in)
    {
        (void)in;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Execute an implementation-specific control command.
     *
     * @param[in]     cmd  Null-terminated command name.
     * @param[in]     argc Number of argument entries.
     * @param[in,out] argv Arguments defined by the command; may be null if
     *                     argc is zero.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void ctrl(const char* cmd, std::size_t argc, void* argv[])
    {
        (void)cmd;
        (void)argc;
        (void)argv;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

public:
    /**
     * @brief Initialize a MAC computation with a byte-string key.
     *
     * @details Corresponds to OSSL_FUNC_mac_init in OpenSSL. Set the digest,
     *          cipher and other required parameters before this call. A null
     *          key requests reuse of a previously configured key; the
     *          implementation must support reuse and already have a key.
     *
     * @param[in] key     Key bytes, or nullptr to reuse a configured key.
     * @param[in] key_len Key length in bytes; zero when key is null.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void init(const std::uint8_t* key, std::size_t key_len)
    {
        (void)key;
        (void)key_len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Initialize a MAC computation with an opaque key object.
     *
     * @details Corresponds to OSSL_FUNC_mac_init_skey in OpenSSL. The
     *          implementation defines the key object type and its lifetime
     *          requirements. Set other required parameters before this call.
     *
     * @todo Revisit this interface when symmetric key object support is
     *       introduced. The interface may change in a future version.
     *
     * @param[in] key Non-null key object accepted by the selected
     *                implementation.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void init_skey(const void* key)
    {
        (void)key;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Supply message bytes for the current MAC computation.
     *
     * @details Corresponds to OSSL_FUNC_mac_update in OpenSSL. May be called
     *          repeatedly after initialization and before finalization.
     *
     * @param[in] in  Input containing inl bytes; may be null when inl is
     *                zero.
     * @param[in] inl Number of input bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void update(const std::uint8_t* in, std::size_t inl)
    {
        (void)in;
        (void)inl;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Process optional final input and write the MAC.
     *
     * @details Corresponds to update followed by OSSL_FUNC_mac_final in
     *          OpenSSL. The caller supplies at least get_mac_size() output
     *          bytes. This call does not automatically reset the context.
     *          Initialize it before computing the MAC of another
     *          message.
     *
     * @param[out] mac Non-null output buffer receiving the MAC.
     * @param[in]  in  Optional final input; may be null when inl is zero.
     * @param[in]  inl Number of final input bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void do_final(std::uint8_t*       mac,
                          const std::uint8_t* in  = nullptr,
                          std::size_t         inl = 0)
    {
        (void)mac;
        (void)in;
        (void)inl;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

public:
    /**
     * @brief Get the current MAC output length.
     *
     * @details Corresponds to OSSL_MAC_PARAM_SIZE ("size") in OpenSSL.
     *
     * @return The output length in bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see set_mac_size()
     */
    virtual std::size_t get_mac_size() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Configure the MAC output length.
     *
     * @details Corresponds to OSSL_MAC_PARAM_SIZE ("size") in OpenSSL.
     *          Supported by KMAC, BLAKE2 MAC and SipHash. Fixed-length MACs
     *          may reject this operation. Configure the size before
     *          initialization unless the selected algorithm permits changing
     *          it before finalization.
     *
     * @param[in] size Requested MAC length in bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see get_mac_size()
     */
    virtual void set_mac_size(std::size_t size)
    {
        (void)size;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the MAC algorithm block size.
     *
     * @details Corresponds to OSSL_MAC_PARAM_BLOCK_SIZE ("block-size") in
     *          OpenSSL. Not all MAC algorithms expose a block size.
     *
     * @return The block size in bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual std::size_t get_block_size() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the MAC key.
     *
     * @details Corresponds to OSSL_MAC_PARAM_KEY ("key") in OpenSSL. Select
     *          the underlying digest or cipher before setting its key.
     *
     * @param[in] key Input bytes; the selected algorithm defines valid
     *                lengths.
     * @param[in] len Number of input bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_key(const std::uint8_t* key, std::size_t len)
    {
        (void)key;
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the GMAC initialization vector.
     *
     * @details Corresponds to OSSL_MAC_PARAM_IV ("iv") in OpenSSL. Set the IV
     *          before initialization of the corresponding message.
     *
     * @param[in] iv  Input bytes; the selected algorithm defines valid
     *                lengths.
     * @param[in] len Number of input bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_iv(const std::uint8_t* iv, std::size_t len)
    {
        (void)iv;
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the KMAC or BLAKE2 MAC customization string.
     *
     * @details Corresponds to OSSL_MAC_PARAM_CUSTOM ("custom") in OpenSSL.
     *          Supply arbitrary bytes, not necessarily a null-terminated
     *          string. Configure this parameter before initialization.
     *
     * @param[in] custom Input bytes; the selected algorithm defines valid
     *                   lengths.
     * @param[in] len    Number of input bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_custom(const std::uint8_t* custom, std::size_t len)
    {
        (void)custom;
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the BLAKE2 MAC salt.
     *
     * @details Corresponds to OSSL_MAC_PARAM_SALT ("salt") in OpenSSL.
     *          Configure this parameter before initialization.
     *
     * @param[in] salt Input bytes; the selected algorithm defines valid
     *                 lengths.
     * @param[in] len  Number of input bytes.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_salt(const std::uint8_t* salt, std::size_t len)
    {
        (void)salt;
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the underlying HMAC digest name.
     *
     * @details A gmlib extension for querying the digest selection. OpenSSL's
     *          HMAC Provider does not expose a corresponding gettable
     * parameter.
     *
     * @return A null-terminated digest name owned by this object. Do not free
     *         it or retain it after reconfiguration or object destruction.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see set_digest()
     */
    virtual const char* get_digest() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the underlying HMAC digest.
     *
     * @details Corresponds to OSSL_MAC_PARAM_DIGEST ("digest") in OpenSSL.
     *          For example, "SM3" or "SHA256". Configure this parameter
     *          before initialization.
     *
     * @note This parameter is supported by OpenSSL but currently has no
     *       effect in gmlib. The default implementation throws an exception.
     *
     * @param[in] digest Null-terminated parameter value.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_digest(const char* digest)
    {
        (void)digest;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the underlying CMAC or GMAC cipher name.
     *
     * @details A gmlib extension for querying the cipher selection. OpenSSL's
     *          CMAC and GMAC Providers do not expose a corresponding gettable
     *          parameter.
     *
     * @return A null-terminated cipher name owned by this object. Do not free
     *         it or retain it after reconfiguration or object destruction.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see set_cipher()
     */
    virtual const char* get_cipher() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the underlying CMAC or GMAC cipher.
     *
     * @details Corresponds to OSSL_MAC_PARAM_CIPHER ("cipher") in OpenSSL.
     *          Use a CBC cipher for CMAC, or a GCM cipher for GMAC. Configure
     *          this parameter before initialization.
     *
     * @note This parameter is supported by OpenSSL but currently has no
     *       effect in gmlib. The default implementation throws an exception.
     *
     * @param[in] cipher Null-terminated parameter value.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_cipher(const char* cipher)
    {
        (void)cipher;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the property query for the underlying digest or cipher.
     *
     * @details Corresponds to OSSL_MAC_PARAM_PROPERTIES ("properties") in
     *          OpenSSL. Supply it together with the corresponding digest or
     *          cipher selection. Configure this parameter before
     *          initialization.
     *
     * @note Retained for alignment with OpenSSL. This parameter currently
     *       has no effect in gmlib; the default implementation throws an
     *       exception.
     *
     * @param[in] properties Null-terminated parameter value.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_properties(const char* properties)
    {
        (void)properties;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Enable or disable KMAC XOF mode.
     *
     * @details Corresponds to OSSL_MAC_PARAM_XOF ("xof") in OpenSSL. This
     *          configures the computation mode; it is not a capability query.
     *          Set it before finalization. Output length is set separately.
     *
     * @param[in] enabled True to enable XOF mode; false to disable it.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see set_mac_size()
     */
    virtual void set_xof(bool enabled)
    {
        (void)enabled;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the SipHash message compression round count.
     *
     * @details Corresponds to OSSL_MAC_PARAM_C_ROUNDS ("c-rounds") in
     *          OpenSSL.
     *
     * @return The round count; its default is 2.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see set_c_rounds()
     */
    virtual unsigned int get_c_rounds() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the SipHash message compression round count.
     *
     * @details Corresponds to OSSL_MAC_PARAM_C_ROUNDS ("c-rounds") in
     *          OpenSSL. Configure the rounds before initialization.
     *
     * @param[in] rounds Requested round count.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see get_c_rounds()
     */
    virtual void set_c_rounds(unsigned int rounds)
    {
        (void)rounds;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the SipHash finalization round count.
     *
     * @details Corresponds to OSSL_MAC_PARAM_D_ROUNDS ("d-rounds") in
     *          OpenSSL.
     *
     * @return The round count; its default is 4.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see set_d_rounds()
     */
    virtual unsigned int get_d_rounds() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the SipHash finalization round count.
     *
     * @details Corresponds to OSSL_MAC_PARAM_D_ROUNDS ("d-rounds") in
     *          OpenSSL. Configure the rounds before initialization.
     *
     * @param[in] rounds Requested round count.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     *
     * @see get_d_rounds()
     */
    virtual void set_d_rounds(unsigned int rounds)
    {
        (void)rounds;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Configure HMAC handling of a received TLS CBC record.
     *
     * @details Corresponds to OSSL_MAC_PARAM_TLS_DATA_SIZE ("tls-data-size").
     *          Set it before initialization. Supply exactly two update calls:
     *          first the 13-byte TLS header, then the complete record buffer
     *          including its MAC and padding. For the second call, inl is the
     *          message length after removing the received MAC and padding.
     *
     * @param[in] size Complete received record length, including MAC and
     *                 padding.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_tls_data_size(std::size_t size)
    {
        (void)size;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get whether the completed MAC operation is FIPS approved.
     *
     * @details Corresponds to OSSL_MAC_PARAM_FIPS_APPROVED_INDICATOR
     *          ("fips-indicator") in OpenSSL. Query it after finalization.
     *
     * @return True for a FIPS-approved operation; otherwise false.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual bool get_fips_indicator() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Control FIPS key-length checks for HMAC or KMAC.
     *
     * @details Corresponds to OSSL_MAC_PARAM_FIPS_KEY_CHECK ("key-check") in
     *          OpenSSL. The check is enabled by default (true). Configure
     *          before initialization. Disabling a required check can allow
     *          computation without FIPS approval.
     *
     * @param[in] enabled True to enforce the check; false to disable it.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_key_check(bool enabled)
    {
        (void)enabled;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Control the FIPS minimum-output-length check for KMAC.
     *
     * @details Corresponds to OSSL_MAC_PARAM_FIPS_NO_SHORT_MAC
     *          ("no-short-mac") in OpenSSL. The check is enabled by default
     *          (true). Configure before initialization. Disabling a required
     *          check can allow computation without FIPS approval.
     *
     * @param[in] enabled True to enforce the check; false to disable it.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_no_short_mac(bool enabled)
    {
        (void)enabled;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Control the FIPS Triple-DES encryption check for CMAC.
     *
     * @details Corresponds to OSSL_CIPHER_PARAM_FIPS_ENCRYPT_CHECK
     *          ("encrypt-check") in OpenSSL. The check is enabled by default
     *          (true). Configure before initialization. Disabling a required
     *          check can allow computation without FIPS approval.
     *
     * @param[in] enabled True to enforce the check; false to disable it.
     *
     * @throws std::runtime_error If the operation is not supported or fails.
     */
    virtual void set_encrypt_check(bool enabled)
    {
        (void)enabled;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }
};

} // namespace hash_lib

#endif
