#ifndef HASH_LIB_IMPL_HASH_PROVIDER_IMPL_H
#define HASH_LIB_IMPL_HASH_PROVIDER_IMPL_H

#include <gmlib/hash_lib/provider.h>

#include <cstring>
#include <type_traits>

namespace hash_lib::impl {

struct HashProviderEntry
{
    bool (*is_available)() noexcept;

    HashProvider provider;
};

template <typename Traits>
struct HashProviderImpl
{
    static_assert(std::is_pod_v<typename Traits::Context>,
                  "Hash provider Context must be a POD type");

    class HashImpl : public Hash
    {
    private:
        typename Traits::Context ctx_;
        std::uint8_t             buf_[Traits::BLOCK_SIZE];
        std::size_t              buf_size_;

    public:
        static constexpr std::size_t SERIALIZED_SIZE =
            sizeof(typename Traits::Context) + // ctx_
            sizeof(std::size_t) +              // buf_size_
            Traits::BLOCK_SIZE;                // buf_

        HashImpl()
        {
            Traits::init(&ctx_);
            buf_size_ = 0;
        }

        ~HashImpl() override
        {
            std::memset(&ctx_, 0, sizeof(ctx_));
            std::memset(buf_, 0, sizeof(buf_));
            buf_size_ = 0;
        }

    public:
        const char* get_name() const noexcept override
        {
            return Traits::NAME;
        }

        const char* get_impl_algo() const noexcept override
        {
            return Traits::ALGO_NAME;
        }

        std::size_t get_security_strength() const noexcept override
        {
            return Traits::SECURITY_STRENGTH;
        }

        std::unique_ptr<Hash> clone() const override
        {
            return std::make_unique<HashImpl>(*this);
        }

        void copy_from(const Hash& other) override
        {
            if (this == &other)
            {
                return;
            }
            if (std::strcmp(Traits::NAME, other.get_name()) != 0 ||
                std::strcmp(Traits::ALGO_NAME, other.get_impl_algo()) != 0 ||
                this->get_serialized_size() != other.get_serialized_size())
            {
                throw std::runtime_error(
                    "copy_from: incompatible hash context");
            }
            std::uint8_t serialized[SERIALIZED_SIZE];
            other.serialize(serialized);
            this->deserialize(serialized);
        }

        std::size_t get_serialized_size() const noexcept override
        {
            return SERIALIZED_SIZE;
        }

        void serialize(std::uint8_t* out) const override
        {
            std::memcpy(out, &ctx_, sizeof(ctx_));
            out += sizeof(ctx_);
            std::memcpy(out, &buf_size_, sizeof(buf_size_));
            out += sizeof(buf_size_);
            std::memcpy(out, buf_, sizeof(buf_));
        }

        void deserialize(const std::uint8_t* in) override
        {
            std::memcpy(&ctx_, in, sizeof(ctx_));
            in += sizeof(ctx_);
            std::memcpy(&buf_size_, in, sizeof(buf_size_));
            in += sizeof(buf_size_);
            std::memcpy(buf_, in, sizeof(buf_));
        }

        void reset() override
        {
            Traits::reset(&ctx_);
            buf_size_ = 0;
        }

        void update(const std::uint8_t* in, std::size_t inl) override
        {
            if (inl == 0)
            {
                return;
            }

            if (buf_size_ != 0)
            {
                std::size_t size = Traits::BLOCK_SIZE - buf_size_;
                if (size > inl)
                {
                    size = inl;
                }
                std::memcpy(buf_ + buf_size_, in, size);
                in += size;
                inl -= size;
                buf_size_ += size;

                if (buf_size_ == Traits::BLOCK_SIZE)
                {
                    Traits::update_blocks(&ctx_, buf_, 1);
                    buf_size_ = 0;
                }
                else
                {
                    return;
                }
            }

            std::size_t block_num = inl / Traits::BLOCK_SIZE;
            Traits::update_blocks(&ctx_, in, block_num);
            in += block_num * Traits::BLOCK_SIZE;
            inl -= block_num * Traits::BLOCK_SIZE;
            if (inl)
            {
                std::memcpy(buf_, in, inl);
                buf_size_ = inl;
            }
        }

        void do_final(std::uint8_t*       digest,
                      const std::uint8_t* in  = nullptr,
                      std::size_t         inl = 0) override
        {
            this->update(in, inl);
            Traits::final_block(&ctx_, digest, buf_, buf_size_);
        }

    public:
        std::size_t get_block_size() const noexcept override
        {
            return Traits::BLOCK_SIZE;
        }

        std::size_t get_digest_size() const noexcept override
        {
            return Traits::DIGEST_SIZE;
        }

    };

    static inline const HashProviderEntry entry = {
        Traits::is_available,
        {
            Traits::NAME,
            Traits::ALGO_NAME,
            []() -> std::unique_ptr<Hash> {
                return std::make_unique<HashImpl>();
            },
        },
    };
};

/**
 * @brief Select an available implementation from one algorithm's provider list.
 * @param[in] algo_name Implementation name, or nullptr to select the first
 *                      available entry in priority order.
 * @param[in] provider_entry_lst List of valid entries for one hash algorithm.
 * @param[in] provider_entry_lst_len Number of entries in the list.
 * @return A provider owned by its entry, or nullptr if none matches.
 */
inline const HashProvider* get_provider(
    const char*                    algo_name,
    const HashProviderEntry* const provider_entry_lst[],
    std::size_t                    provider_entry_lst_len) noexcept
{
    for (std::size_t i = 0; i < provider_entry_lst_len; ++i)
    {
        const HashProviderEntry* entry = provider_entry_lst[i];
        if (entry->is_available() &&
            (algo_name == nullptr ||
             std::strcmp(entry->provider.algo_name, algo_name) == 0))
        {
            return &entry->provider;
        }
    }
    return nullptr;
}

/**
 * @brief Enumerate available implementation names in provider priority order.
 * @param[out] names_buffer Receives borrowed names followed by nullptr.
 * @param[in] provider_entry_lst List of valid entries for one hash algorithm.
 * @param[in] provider_entry_lst_len Number of entries in the list.
 * @pre names_buffer holds at least provider_entry_lst_len + 1 pointers.
 */
inline void get_supported_provider_names(
    const char**                   names_buffer,
    const HashProviderEntry* const provider_entry_lst[],
    std::size_t                    provider_entry_lst_len) noexcept
{
    std::size_t index = 0;
    for (std::size_t i = 0; i < provider_entry_lst_len; ++i)
    {
        if (provider_entry_lst[i]->is_available())
        {
            names_buffer[index++] = provider_entry_lst[i]->provider.algo_name;
        }
    }
    names_buffer[index] = nullptr;
}

} // namespace hash_lib::impl

#endif
