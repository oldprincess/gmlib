#ifndef SHA1_SHA1_H
#define SHA1_SHA1_H

#include <gmlib/hash_lib/hash.h>
#include <gmlib/sha1/provider.h>

namespace sha1 {

class SHA1 : public hash_lib::Hash
{
public:
    static constexpr const char* NAME = "SHA1";

    /// @brief SHA1 Block Size (in bytes)
    static constexpr std::size_t BLOCK_SIZE = 64;

    /// @brief SHA1 Digest Size (in bytes)
    static constexpr std::size_t DIGEST_SIZE = 20;

    /// @brief SHA1 Security Strength (in bytes)
    static constexpr std::size_t SECURITY_STRENGTH = 10;

private:
    std::unique_ptr<hash_lib::Hash> impl_;

public:
    explicit SHA1(const char* provider = nullptr)
    {
        const auto* p = get_sha1_provider(provider);
        if (p == nullptr || p->create_hash == nullptr)
        {
            throw std::runtime_error("SHA1: hash not available");
        }
        impl_ = p->create_hash();
    }

    SHA1(const SHA1& other) : impl_(other.impl_->clone())
    {
    }

    SHA1& operator=(const SHA1& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    SHA1(SHA1&& other) noexcept            = default;
    SHA1& operator=(SHA1&& other) noexcept = default;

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
        return std::make_unique<SHA1>(*this);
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

} // namespace sha1

#endif
