#ifndef SM3_SM3_H
#define SM3_SM3_H

#include <gmlib/hash_lib/hash.h>
#include <gmlib/sm3/provider.h>

namespace sm3 {

/**
 * @brief   SM3 cryptographic hash algorithm
 * @details GB/T 32905-2016
 */
class SM3 : public hash_lib::Hash
{
public:
    static constexpr const char* NAME = "SM3";

    /// @brief SM3 Block Size (in bytes)
    static constexpr std::size_t BLOCK_SIZE = 64;

    /// @brief SM3 Digest Size (in bytes)
    static constexpr std::size_t DIGEST_SIZE = 32;

    /// @brief SM3 Security Strength (in bytes)
    static constexpr std::size_t SECURITY_STRENGTH = 16;

private:
    std::unique_ptr<hash_lib::Hash> impl_;

public:
    explicit SM3(const char* provider = nullptr)
    {
        const auto* p = get_sm3_provider(provider);
        if (p == nullptr || p->create_hash == nullptr)
        {
            throw std::runtime_error("SM3: hash not available");
        }
        impl_ = p->create_hash();
    }

    SM3(const SM3& other) : impl_(other.impl_->clone())
    {
    }

    SM3& operator=(const SM3& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    SM3(SM3&& other) noexcept            = default;
    SM3& operator=(SM3&& other) noexcept = default;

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
        return std::make_unique<SM3>(*this);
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

} // namespace sm3

#endif
