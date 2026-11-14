#ifndef GHASH_GHASH_H
#define GHASH_GHASH_H

#include <gmlib/hash_lib/hash.h>

#include <cstring>
#include <memory>

namespace ghash {

class GHash : public hash_lib::Hash
{
public:
    static constexpr const char* NAME        = "GHash";
    static constexpr std::size_t BLOCK_SIZE  = 16;
    static constexpr std::size_t DIGEST_SIZE = 16;

public:
    static hash_lib::Hash::HashPtr create_hash(const char* provider = nullptr);

private:
    hash_lib::Hash::HashPtr impl_ = create_hash();

public:
    GHash() noexcept = default;

    GHash(const GHash& other) : impl_(other.impl_->clone())
    {
    }

    GHash(const std::uint8_t H[16]) : impl_(create_hash())
    {
        const std::uint8_t* h      = H;
        void*               args[] = {&h};
        impl_->ctrl("init", 1, args);
    }

    /**
     * @brief Initialize a new computation with the supplied GHASH subkey.
     *
     * @param[in] H Non-null buffer containing the 16-byte hash subkey.
     *
     * @throws std::runtime_error If initialization is not supported or fails.
     */
    void init(const std::uint8_t H[16])
    {
        const std::uint8_t* h      = H;
        void*               args[] = {&h};
        impl_->ctrl("init", 1, args);
    }

public:
    GHash& operator=(const GHash& other)
    {
        if (this != &other)
        {
            impl_ = other.impl_->clone();
        }
        return *this;
    }

    GHash(GHash&& other) noexcept            = default;
    GHash& operator=(GHash&& other) noexcept = default;

public:
    const char* get_name() const noexcept override
    {
        return impl_->get_name();
    }

    const char* get_impl_algo() const noexcept override
    {
        return impl_->get_impl_algo();
    }

    std::size_t get_block_size() const noexcept override
    {
        return BLOCK_SIZE;
    }

    std::size_t get_digest_size() const noexcept override
    {
        return DIGEST_SIZE;
    }

    std::size_t get_security_strength() const noexcept override
    {
        return 0;
    }

public:
    /**
     * @brief Begin a new computation while retaining the GHASH subkey.
     */
    void init() override
    {
        impl_->init();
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
    void ctrl(const char* cmd, std::size_t argc, void* argv[]) override
    {
        impl_->ctrl(cmd, argc, argv);
    }

    hash_lib::Hash::HashPtr clone() const override
    {
        return impl_->clone();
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
};

} // namespace ghash

#endif
