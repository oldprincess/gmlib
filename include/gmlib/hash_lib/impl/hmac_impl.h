#ifndef HASH_LIB_IMPL_HMAC_IMPL_H
#define HASH_LIB_IMPL_HMAC_IMPL_H

#include <gmlib/hash_lib/mac.h>

#include <cstdint>
#include <cstring>
#include <vector>

namespace hash_lib::impl {

template <class Hash>
class HMacImpl : public Mac
{
public:
    static constexpr std::size_t DIGEST_SIZE = Hash::DIGEST_SIZE;

private:
    std::uint8_t K_[Hash::BLOCK_SIZE];
    Hash         h_;

public:
    HMacImpl() = default;

    /**
     * @brief Create a context and begin computation with the supplied key.
     *
     * @param[in] key     Key bytes; may be null when key_len is zero.
     * @param[in] key_len Key length in bytes.
     */
    HMacImpl(const std::uint8_t* key, std::size_t key_len)
    {
        this->set_key(key, key_len);
    }

public:
    /**
     * @brief Get the MAC algorithm name.
     *
     * @return The name "HMAC".
     */
    const char* get_name() const noexcept override
    {
        return "HMAC";
    }

    /**
     * @brief Get the underlying hash implementation name.
     *
     * @return A borrowed, null-terminated implementation name.
     */
    const char* get_impl_algo() const override
    {
        return h_.get_impl_algo();
    }

    /**
     * @brief Create an independent copy of the key and computation state.
     *
     * @return A new MAC context owned by the caller.
     */
    std::unique_ptr<Mac> clone() const override
    {
        return std::make_unique<HMacImpl>(*this);
    }

    /**
     * @brief Copy the key and computation state from a compatible context.
     *
     * @param[in] other Context with matching MAC, digest and implementation.
     *
     * @throws std::runtime_error If the contexts are incompatible.
     */
    void copy_from(const Mac& other) override
    {
        if (this == &other)
        {
            return;
        }
        if (std::strcmp(this->get_name(), other.get_name()) != 0 ||
            std::strcmp(this->get_digest(), other.get_digest()) != 0 ||
            std::strcmp(this->get_impl_algo(), other.get_impl_algo()) != 0 ||
            this->get_serialized_size() != other.get_serialized_size())
        {
            throw std::runtime_error("copy_from: incompatible HMAC context");
        }
        std::vector<std::uint8_t> serialized(this->get_serialized_size());
        other.serialize(serialized.data());
        this->deserialize(serialized.data());
    }

    /**
     * @brief Get the buffer size required to save this context.
     *
     * @return The serialized context size in bytes.
     */
    std::size_t get_serialized_size() const override
    {
        return sizeof(K_) + h_.get_serialized_size();
    }

    /**
     * @brief Save the key and computation state for use in the same build.
     *
     * @param[out] out Buffer of at least get_serialized_size() bytes.
     *
     * @note The saved state contains secret key material.
     */
    void serialize(std::uint8_t* out) const override
    {
        std::memcpy(out, K_, sizeof(K_));
        out += sizeof(K_);
        h_.serialize(out);
    }

    /**
     * @brief Restore a compatible context saved in the same build.
     *
     * @param[in] in Valid state of get_serialized_size() bytes with matching
     *               MAC, digest and implementation names.
     */
    void deserialize(const std::uint8_t* in) override
    {
        std::memcpy(K_, in, sizeof(K_));
        in += sizeof(K_);
        h_.deserialize(in);
    }

public:
    /**
     * @brief Start a message with a new key or reuse the configured key.
     *
     * @param[in] key     Key bytes, or nullptr to reuse the configured key.
     * @param[in] key_len Key length in bytes; zero when key is null.
     *
     * @note The caller must configure a key before requesting key reuse.
     *
     * @throws std::runtime_error If key is null and key_len is nonzero.
     */
    void init(const std::uint8_t* key, std::size_t key_len) override
    {
        if (key != nullptr)
        {
            this->set_key(key, key_len);
            return;
        }
        this->init_inner();
    }

    /**
     * @brief Supply message bytes for the current MAC computation.
     *
     * @param[in] msg     Input bytes; may be null when msg_len is zero.
     * @param[in] msg_len Number of input bytes.
     *
     * @note The caller must initialize the computation before supplying data.
     */
    void update(const std::uint8_t* msg, std::size_t msg_len) override
    {
        h_.update(msg, msg_len);
    }

    /**
     * @brief Process optional final input and write the MAC.
     *
     * @param[out] digest  Buffer of at least get_mac_size() bytes.
     * @param[in]  msg     Optional final input bytes.
     * @param[in]  msg_len Number of final input bytes.
     *
     * @note Call init() before computing another message with the same key.
     */
    void do_final(std::uint8_t*       digest,
                  const std::uint8_t* msg     = nullptr,
                  std::size_t         msg_len = 0) override
    {
        this->update(msg, msg_len);

        std::uint8_t i_digest[Hash::DIGEST_SIZE];
        std::uint8_t o_pad[Hash::BLOCK_SIZE];

        h_.do_final(i_digest, nullptr, 0);
        h_.init();
        for (std::size_t i = 0; i < Hash::BLOCK_SIZE; i++)
        {
            o_pad[i] = K_[i] ^ 0x5c;
        }
        h_.update(o_pad, Hash::BLOCK_SIZE);
        h_.update(i_digest, Hash::DIGEST_SIZE);
        h_.do_final(digest, nullptr, 0);
    }

public:
    /**
     * @brief Get the MAC output length.
     *
     * @return The underlying digest length in bytes.
     */
    std::size_t get_mac_size() const noexcept override
    {
        return Hash::DIGEST_SIZE;
    }

    /**
     * @brief Get the input block size.
     *
     * @return The underlying hash block size in bytes.
     */
    std::size_t get_block_size() const noexcept override
    {
        return Hash::BLOCK_SIZE;
    }

    /**
     * @brief Get the digest selected by the Hash template argument.
     *
     * @return A borrowed, null-terminated digest name.
     */
    const char* get_digest() const override
    {
        return h_.get_name();
    }

    /**
     * @brief Configure a key and start a new HMAC computation.
     *
     * @param[in] key     Key bytes; may be null when key_len is zero.
     * @param[in] key_len Key length in bytes.
     *
     * @throws std::runtime_error If a nonempty key has a null pointer.
     */
    void set_key(const std::uint8_t* key, std::size_t key_len) override
    {
        if (key == nullptr && key_len != 0)
        {
            throw std::runtime_error("set_key: HMAC key must not be null");
        }
        h_.init();
        std::memset(K_, 0, Hash::BLOCK_SIZE);
        if (key_len > Hash::BLOCK_SIZE)
        {
            std::uint8_t digest[Hash::DIGEST_SIZE];
            h_.do_final(digest, key, key_len);
            std::size_t cpy_size = (Hash::BLOCK_SIZE < Hash::DIGEST_SIZE)
                                       ? Hash::BLOCK_SIZE
                                       : Hash::DIGEST_SIZE;
            std::memcpy(K_, digest, cpy_size);
        }
        else if (key_len != 0)
        {
            std::memcpy(K_, key, key_len);
        }

        this->init_inner();
    }

private:
    void init_inner()
    {
        h_.init();
        std::uint8_t i_pad[Hash::BLOCK_SIZE];
        for (std::size_t i = 0; i < Hash::BLOCK_SIZE; i++)
        {
            i_pad[i] = K_[i] ^ 0x36;
        }
        h_.update(i_pad, Hash::BLOCK_SIZE);
    }
};

} // namespace hash_lib::impl

#endif
