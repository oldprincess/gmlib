#ifndef SHA2_SHA2_H
#define SHA2_SHA2_H

#include <gmlib/hash_lib/hash.h>
#include <gmlib/sha2/provider.h>

namespace sha2 {

class SHA224 : public hash_lib::Hash
{
public:
    static constexpr const char* NAME = "SHA224";

    /// @brief SHA224 Block Size (in bytes)
    static constexpr std::size_t BLOCK_SIZE = 64;

    /// @brief SHA224 Digest Size (in bytes)
    static constexpr std::size_t DIGEST_SIZE = 28;

    /// @brief SHA224 Security Strength (in bytes)
    static constexpr std::size_t SECURITY_STRENGTH = 14;

private:
    std::unique_ptr<hash_lib::Hash> impl_;

public:
    explicit SHA224(const char* provider = nullptr)
    {
        const auto* p = get_sha224_provider(provider);
        if (p == nullptr || p->create_hash == nullptr)
        {
            throw std::runtime_error("SHA224: hash not available");
        }
        impl_ = p->create_hash();
    }

    SHA224(const SHA224& other) : impl_(other.impl_->clone())
    {
    }

    SHA224& operator=(const SHA224& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    SHA224(SHA224&& other) noexcept            = default;
    SHA224& operator=(SHA224&& other) noexcept = default;

public:
    const char* get_name() const override
    {
        return impl_->get_name();
    }

    const char* get_impl_algo() const override
    {
        return impl_->get_impl_algo();
    }

    std::size_t get_security_strength() const override
    {
        return impl_->get_security_strength();
    }

    std::unique_ptr<hash_lib::Hash> clone() const override
    {
        return std::make_unique<SHA224>(*this);
    }

    void copy_from(const hash_lib::Hash& other) override
    {
        impl_->copy_from(other);
    }

    std::size_t get_serialized_size() const override
    {
        return impl_->get_serialized_size();
    }

    void serialize(std::uint8_t* out) const override
    {
        impl_->serialize(out);
    }

    void deserialize(const std::uint8_t* in) override
    {
        impl_->deserialize(in);
    }

    void ctrl(const char* cmd, std::size_t argc, void* argv[]) override
    {
        impl_->ctrl(cmd, argc, argv);
    }

public:
    void reset() override
    {
        impl_->reset();
    }

    void update(const std::uint8_t* in, std::size_t inl) override
    {
        impl_->update(in, inl);
    }

    void do_final(std::uint8_t*       digest,
                  const std::uint8_t* in  = nullptr,
                  std::size_t         inl = 0) override
    {
        impl_->do_final(digest, in, inl);
    }

public:
    std::size_t get_block_size() const override
    {
        return impl_->get_block_size();
    }

    std::size_t get_digest_size() const override
    {
        return impl_->get_digest_size();
    }

};

class SHA256 : public hash_lib::Hash
{
public:
    static constexpr const char* NAME = "SHA256";

    /// @brief SHA256 Block Size (in bytes)
    static constexpr std::size_t BLOCK_SIZE = 64;

    /// @brief SHA256 Digest Size (in bytes)
    static constexpr std::size_t DIGEST_SIZE = 32;

    /// @brief SHA256 Security Strength (in bytes)
    static constexpr std::size_t SECURITY_STRENGTH = 16;

private:
    std::unique_ptr<hash_lib::Hash> impl_;

public:
    explicit SHA256(const char* provider = nullptr)
    {
        const auto* p = get_sha256_provider(provider);
        if (p == nullptr || p->create_hash == nullptr)
        {
            throw std::runtime_error("SHA256: hash not available");
        }
        impl_ = p->create_hash();
    }

    SHA256(const SHA256& other) : impl_(other.impl_->clone())
    {
    }

    SHA256& operator=(const SHA256& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    SHA256(SHA256&& other) noexcept            = default;
    SHA256& operator=(SHA256&& other) noexcept = default;

public:
    const char* get_name() const override
    {
        return impl_->get_name();
    }

    const char* get_impl_algo() const override
    {
        return impl_->get_impl_algo();
    }

    std::size_t get_security_strength() const override
    {
        return impl_->get_security_strength();
    }

    std::unique_ptr<hash_lib::Hash> clone() const override
    {
        return std::make_unique<SHA256>(*this);
    }

    void copy_from(const hash_lib::Hash& other) override
    {
        impl_->copy_from(other);
    }

    std::size_t get_serialized_size() const override
    {
        return impl_->get_serialized_size();
    }

    void serialize(std::uint8_t* out) const override
    {
        impl_->serialize(out);
    }

    void deserialize(const std::uint8_t* in) override
    {
        impl_->deserialize(in);
    }

    void ctrl(const char* cmd, std::size_t argc, void* argv[]) override
    {
        impl_->ctrl(cmd, argc, argv);
    }

public:
    void reset() override
    {
        impl_->reset();
    }

    void update(const std::uint8_t* in, std::size_t inl) override
    {
        impl_->update(in, inl);
    }

    void do_final(std::uint8_t*       digest,
                  const std::uint8_t* in  = nullptr,
                  std::size_t         inl = 0) override
    {
        impl_->do_final(digest, in, inl);
    }

public:
    std::size_t get_block_size() const override
    {
        return impl_->get_block_size();
    }

    std::size_t get_digest_size() const override
    {
        return impl_->get_digest_size();
    }

};

class SHA384 : public hash_lib::Hash
{
public:
    static constexpr const char* NAME = "SHA384";

    /// @brief SHA384 Block Size (in bytes)
    static constexpr std::size_t BLOCK_SIZE = 128;

    /// @brief SHA384 Digest Size (in bytes)
    static constexpr std::size_t DIGEST_SIZE = 48;

    /// @brief SHA384 Security Strength (in bytes)
    static constexpr std::size_t SECURITY_STRENGTH = 24;

private:
    std::unique_ptr<hash_lib::Hash> impl_;

public:
    explicit SHA384(const char* provider = nullptr)
    {
        const auto* p = get_sha384_provider(provider);
        if (p == nullptr || p->create_hash == nullptr)
        {
            throw std::runtime_error("SHA384: hash not available");
        }
        impl_ = p->create_hash();
    }

    /// @brief Copy the provider and complete computation state.
    SHA384(const SHA384& other) : impl_(other.impl_->clone())
    {
    }

    SHA384& operator=(const SHA384& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    SHA384(SHA384&& other) noexcept            = default;
    SHA384& operator=(SHA384&& other) noexcept = default;

public:
    const char* get_name() const override
    {
        return impl_->get_name();
    }

    const char* get_impl_algo() const override
    {
        return impl_->get_impl_algo();
    }

    std::size_t get_security_strength() const override
    {
        return impl_->get_security_strength();
    }

    std::unique_ptr<hash_lib::Hash> clone() const override
    {
        return std::make_unique<SHA384>(*this);
    }

    void copy_from(const hash_lib::Hash& other) override
    {
        impl_->copy_from(other);
    }

    std::size_t get_serialized_size() const override
    {
        return impl_->get_serialized_size();
    }

    void serialize(std::uint8_t* out) const override
    {
        impl_->serialize(out);
    }

    void deserialize(const std::uint8_t* in) override
    {
        impl_->deserialize(in);
    }

    void ctrl(const char* cmd, std::size_t argc, void* argv[]) override
    {
        impl_->ctrl(cmd, argc, argv);
    }

public:
    void reset() override
    {
        impl_->reset();
    }

    void update(const std::uint8_t* in, std::size_t inl) override
    {
        impl_->update(in, inl);
    }

    void do_final(std::uint8_t*       digest,
                  const std::uint8_t* in  = nullptr,
                  std::size_t         inl = 0) override
    {
        impl_->do_final(digest, in, inl);
    }

public:
    std::size_t get_block_size() const override
    {
        return impl_->get_block_size();
    }

    std::size_t get_digest_size() const override
    {
        return impl_->get_digest_size();
    }

};

class SHA512 : public hash_lib::Hash
{
public:
    static constexpr const char* NAME = "SHA512";

    /// @brief SHA512 Block Size (in bytes)
    static constexpr std::size_t BLOCK_SIZE = 128;

    /// @brief SHA512 Digest Size (in bytes)
    static constexpr std::size_t DIGEST_SIZE = 64;

    /// @brief SHA512 Security Strength (in bytes)
    static constexpr std::size_t SECURITY_STRENGTH = 32;

private:
    std::unique_ptr<hash_lib::Hash> impl_;

public:
    explicit SHA512(const char* provider = nullptr)
    {
        const auto* p = get_sha512_provider(provider);
        if (p == nullptr || p->create_hash == nullptr)
        {
            throw std::runtime_error("SHA512: hash not available");
        }
        impl_ = p->create_hash();
    }

    SHA512(const SHA512& other) : impl_(other.impl_->clone())
    {
    }

    SHA512& operator=(const SHA512& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    SHA512(SHA512&& other) noexcept            = default;
    SHA512& operator=(SHA512&& other) noexcept = default;

public:
    const char* get_name() const override
    {
        return impl_->get_name();
    }

    const char* get_impl_algo() const override
    {
        return impl_->get_impl_algo();
    }

    std::size_t get_security_strength() const override
    {
        return impl_->get_security_strength();
    }

    std::unique_ptr<hash_lib::Hash> clone() const override
    {
        return std::make_unique<SHA512>(*this);
    }

    void copy_from(const hash_lib::Hash& other) override
    {
        impl_->copy_from(other);
    }

    std::size_t get_serialized_size() const override
    {
        return impl_->get_serialized_size();
    }

    void serialize(std::uint8_t* out) const override
    {
        impl_->serialize(out);
    }

    void deserialize(const std::uint8_t* in) override
    {
        impl_->deserialize(in);
    }

    void ctrl(const char* cmd, std::size_t argc, void* argv[]) override
    {
        impl_->ctrl(cmd, argc, argv);
    }

public:
    void reset() override
    {
        impl_->reset();
    }

    void update(const std::uint8_t* in, std::size_t inl) override
    {
        impl_->update(in, inl);
    }

    void do_final(std::uint8_t*       digest,
                  const std::uint8_t* in  = nullptr,
                  std::size_t         inl = 0) override
    {
        impl_->do_final(digest, in, inl);
    }

public:
    std::size_t get_block_size() const override
    {
        return impl_->get_block_size();
    }

    std::size_t get_digest_size() const override
    {
        return impl_->get_digest_size();
    }

};

} // namespace sha2

#endif
