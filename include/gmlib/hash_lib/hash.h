#ifndef HASH_LIB_HASH_H
#define HASH_LIB_HASH_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>

namespace hash_lib {

class Hash
{
public:
    using HashPtr = std::unique_ptr<Hash>;

    /**
     * @brief Destroy the hash context.
     */
    virtual ~Hash() = default;

public:
    /**
     * @brief Get the hash algorithm name.
     *
     * @return A null-terminated algorithm name owned by the implementation
     *         and valid for the lifetime of this context.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual const char* get_name() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the name of the concrete implementation algorithm.
     *
     * @return A null-terminated implementation name owned by the
     *         implementation and valid for the lifetime of this context.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual const char* get_impl_algo() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the collision resistance security strength.
     *
     * @return The security strength in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual std::size_t get_security_strength() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

public:
    /**
     * @brief Create an independent copy of this hash context.
     *
     * @details Copies the current digest state and configuration without
     *          modifying this context.
     *
     * @return A newly allocated hash context owned by the caller.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual std::unique_ptr<Hash> clone() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Copy another hash context into this context.
     *
     * @details Corresponds to OSSL_FUNC_digest_copyctx in OpenSSL. Replaces
     *          this context's digest state and configuration with an
     *          independent copy of the source context. The source context
     *          remains unchanged.
     *
     * @param[in] other Source context with the same algorithm name,
     *                  implementation name and serialization format.
     *
     * @throws std::runtime_error If the operation is not implemented or the
     *                            source context is incompatible.
     */
    virtual void copy_from(const Hash& other)
    {
        (void)other;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the fixed size of a serialized hash context.
     *
     * @return The serialized context size in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual std::size_t get_serialized_size() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Serialize the complete hash computation state.
     *
     * @details This gmlib format uses native memory representations. It is
     *          intended for state exchange within the same build between
     *          contexts with matching algorithm and implementation names.
     *
     * @param[out] out Buffer receiving get_serialized_size() bytes.
     *
     * @pre The caller must provide a non-null buffer of sufficient size that
     *      does not overlap this context's storage.
     *
     * @throws std::runtime_error If the operation is not implemented.
     *
     * @see deserialize()
     */
    virtual void serialize(std::uint8_t* out) const
    {
        (void)out;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Restore the complete hash computation state.
     *
     * @param[in] in Buffer containing get_serialized_size() serialized bytes.
     *
     * @pre The caller must supply a non-null buffer of sufficient size,
     *      produced by a compatible context in the same build. The buffer
     *      must not overlap this context's storage.
     *
     * @throws std::runtime_error If the operation is not implemented.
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
     * @param[in]     argc Number of entries in @p argv.
     * @param[in,out] argv Command arguments whose types and directions are
     *                     defined by the command. May be null when @p argc is
     *                     zero.
     *
     * @throws std::runtime_error If the command is not supported.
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
     * @brief Initialize this context for a new hash computation.
     *
     * @details Discards all previously supplied input and restores the
     *          initial digest state for the current algorithm.
     *          Corresponds to OSSL_FUNC_digest_init in OpenSSL.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual void init()
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Supply input data for the current hash computation.
     *
     * @details May be called multiple times before finalization. After
     *          finalization, call init() before supplying a new message.
     *
     * @param[in] in  Input buffer containing at least @p inl bytes. May be
     *                null when @p inl is zero.
     * @param[in] inl Number of input bytes. A zero length supplies no data.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual void update(const std::uint8_t* in, std::size_t inl)
    {
        (void)in;
        (void)inl;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Finalize the hash computation and write the digest.
     *
     * @details Processes the optional final input before producing the
     *          digest. Does not automatically reset this context. Call
     *          init() before beginning a new hash computation.
     *
     * @param[out] digest Output buffer large enough to hold the current
     *                    digest size in bytes. Must not be null.
     * @param[in]  in     Optional final input containing at least @p inl
     *                    bytes. May be null when @p inl is zero.
     * @param[in]  inl    Number of final input bytes.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual void do_final(std::uint8_t*       digest,
                          const std::uint8_t* in  = nullptr,
                          std::size_t         inl = 0)
    {
        (void)digest;
        (void)in;
        (void)inl;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Squeeze output bytes from an XOF computation.
     *
     * @details Corresponds to OSSL_FUNC_digest_squeeze in OpenSSL. The first
     *          call begins output extraction after update(). Subsequent calls
     *          continue from the current output position. Call init() before
     *          supplying more input. Do not call do_final() after squeezing
     *          has begun.
     *
     * @param[out] out Output buffer containing at least @p len bytes. May be
     *                 null when @p len is zero.
     * @param[in]  len Number of output bytes to produce.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual void squeeze(std::uint8_t* out, std::size_t len)
    {
        (void)out;
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

public:
    /**
     * @brief Get the hash algorithm block size.
     *
     * @return The block size in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual std::size_t get_block_size() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the current digest output size.
     *
     * @details Returns the configured output size, or the default digest size
     *          if no output length has been configured. Corresponds to
     *          OSSL_DIGEST_PARAM_SIZE ("size") in OpenSSL.
     *
     *          For example, BLAKE2B supports output lengths from 1 to 64
     *          bytes, and BLAKE2S supports lengths from 1 to 32 bytes. These
     *          algorithms have configurable digest sizes but are not XOFs.
     *          SHA-256 always produces a 32-byte digest.
     *
     *          For SHAKE, "size" aliases "xoflen", so this getter and
     *          get_xof_len() report the same configured output length.
     *          Changing the BLAKE2 digest size configures the algorithm; it
     *          is not equivalent to truncating a longer digest.
     *
     * @return The digest size in bytes, or zero if no output size is defined.
     *
     * @throws std::runtime_error If the operation is not implemented.
     *
     * @see set_digest_size()
     * @see get_xof_len()
     */
    virtual std::size_t get_digest_size() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the digest output size for a new hash computation.
     *
     * @details Corresponds to OSSL_DIGEST_PARAM_SIZE ("size") in OpenSSL.
     *          Configure this size before calling init(). BLAKE2B supports 1
     *          to 64 bytes; BLAKE2S supports 1 to 32. For SHAKE, this
     *          configures the same length as set_xof_len().
     *
     * @param[in] size Requested digest size in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented or the
     *                            requested size is not supported.
     *
     * @see get_digest_size()
     * @see set_xof_len()
     */
    virtual void set_digest_size(std::size_t size)
    {
        (void)size;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get whether the hash algorithm is an extendable-output function.
     *
     * @details Corresponds to the read-only algorithm parameter
     *          OSSL_DIGEST_PARAM_XOF ("xof") in OpenSSL.
     *
     * @return True if the algorithm is an XOF; otherwise false.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual bool get_xof() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the configured XOF output length.
     *
     * @details Corresponds to the context parameter OSSL_DIGEST_PARAM_XOFLEN
     *          ("xoflen") in OpenSSL.
     *
     * @return The configured output length in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented or no
     *                            output length has been configured.
     *
     * @see set_xof_len()
     */
    virtual std::size_t get_xof_len() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the XOF output length for finalization.
     *
     * @details Corresponds to the context parameter OSSL_DIGEST_PARAM_XOFLEN
     *          ("xoflen") in OpenSSL. Configure this length before calling
     *          do_final(). Applies to XOF algorithms such as SHAKE. For
     *          SHAKE, "size" and "xoflen" configure the same output length.
     *          Configurable non-XOF digests such as BLAKE2 use "size"
     *          instead.
     *
     * @param[in] len Output length in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented or the
     *                            requested length is not supported.
     *
     * @see get_xof_len()
     */
    virtual void set_xof_len(std::size_t len)
    {
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the MDC2 padding type.
     *
     * @details Corresponds to OSSL_DIGEST_PARAM_PAD_TYPE ("pad-type") in
     *          OpenSSL. Type 1 pads the final block with zeros. Type 2 pads
     *          it with 0x80 followed by zeros.
     *
     * @param[in] type Padding type: 1 or 2.
     *
     * @throws std::runtime_error If the operation is not implemented or the
     *                            requested padding type is not supported.
     */
    virtual void set_pad_type(unsigned int type)
    {
        (void)type;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Set the master secret for an SSLv3 signature hash.
     *
     * @details Corresponds to OSSL_DIGEST_PARAM_SSL3_MS ("ssl3-ms") in
     *          OpenSSL. Call after supplying all handshake messages through
     *          update(), then call do_final() without more input.
     *
     * @param[in] secret Master secret buffer. Must not be null.
     * @param[in] len    Master secret length in bytes.
     *
     * @throws std::runtime_error If the operation is not implemented or the
     *                            supplied secret is not supported.
     */
    virtual void set_ssl3_master_secret(const std::uint8_t* secret,
                                        std::size_t         len)
    {
        (void)secret;
        (void)len;
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get the Message Integrity Check algorithm identifier.
     *
     * @details Corresponds to the read-only context parameter
     *          OSSL_DIGEST_PARAM_MICALG ("micalg") in OpenSSL. Used when
     *          constructing S/MIME multipart/signed messages. Example
     *          identifiers include "sha-256" and "sha-512".
     *
     * @return A null-terminated identifier owned by the implementation and
     *         valid for the lifetime of this context. The caller must not
     *         modify or free the returned string.
     *
     * @throws std::runtime_error If the operation is not implemented.
     */
    virtual const char* get_micalg() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }

    /**
     * @brief Get whether the current operation is FIPS approved.
     *
     * @details Corresponds to the read-only context parameter
     *          OSSL_DIGEST_PARAM_FIPS_APPROVED_INDICATOR ("fips-indicator")
     *          in OpenSSL. Reports approval of the current operation, rather
     *          than approval of the algorithm in general.
     *
     * @return True if the operation is FIPS approved; otherwise false.
     *
     * @throws std::runtime_error If the operation is not implemented or the
     *                            approval indicator is unavailable.
     */
    virtual bool get_fips_indicator() const
    {
        throw std::runtime_error(std::string(__func__) + " is not supported");
    }
};

} // namespace hash_lib

#endif
