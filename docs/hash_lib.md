# hash lib

## 1. 基本介绍

引用自百度百科. [点击链接跳转原文](https://baike.baidu.com/item/HASH/)

> Hash，一般翻译做散列、杂凑，或音译为哈希，是把任意长度的输入（又叫做预映射pre-image）通过散列算法变换成固定长度的输出，该输出就是散列值。

引用自百度百科. [点击链接跳转原文](https://baike.baidu.com/item/hmac)

> HMAC是密钥相关的哈希运算消息认证码（Hash-based Message Authentication Code）的缩写

## 2. 接口说明

### 2.1 Hash 接口（gmlib/hash_lib/hash.h）

推荐先选择算法的 Provider，再通过 `create_hash()` 创建 `hash_lib::Hash` 对象，或通过 `create_hmac()` 创建 `hash_lib::Mac` 对象。以下示例均使用 Provider 入口。调用不支持的接口会抛出 `std::runtime_error`

| 用途 | 接口 |
| --- | --- |
| 算法和实现信息 | `get_name()`、`get_impl_algo()`、`get_security_strength()` |
| 输入与输出 | `init()`、`update(in, inl)`、`do_final(digest, in, inl)` |
| 复制状态 | `clone()`、`copy_from(other)` |
| 序列化状态 | `get_serialized_size()`、`serialize(out)`、`deserialize(in)` |
| 固定摘要参数 | `get_block_size()`、`get_digest_size()` |

长度和安全强度以字节为单位。`do_final()` 可以接收最后一段输入，输出后不自动重置；开始下一条消息前应调用 `init()`

SM3、SHA1、SHA224/256/384/512 和 MD5 均可使用上述接口。这些算法的摘要长度固定，调用 `set_digest_size()` 会抛出异常

```c++
#include <gmlib/sm3/provider.h>

#include <stdexcept>
#include <vector>

const auto* provider = sm3::get_sm3_provider();
if (provider == nullptr || provider->create_hash == nullptr)
{
    throw std::runtime_error("SM3 provider is unavailable");
}
auto hash = provider->create_hash();
const std::uint8_t message[] = {'a', 'b', 'c'};
std::vector<std::uint8_t> digest(hash->get_digest_size());

hash->update(message, 1);
hash->do_final(digest.data(), message + 1, 2);

hash->init();
hash->do_final(digest.data(), message, sizeof(message));
```

输出缓冲区至少需要 `get_digest_size()` 字节。`update()` 可以调用多次；如果没有剩余输入，使用 `do_final(digest)` 输出摘要

### 2.2 选择 Provider

`hash_lib::HashProvider` 定义算法名称 `name`、实现名称 `algo_name` 和工厂函数 `create_hash()`、`create_hmac()`。各算法在独立的 `provider.h` 中提供查询函数，例如：

```c++
#include <gmlib/sm3/provider.h>

const auto* preferred = sm3::get_sm3_provider();        // 自动选择可用实现
const auto* common = sm3::get_sm3_provider("common");   // 指定实现

if (common != nullptr && common->create_hash != nullptr)
{
    std::unique_ptr<hash_lib::Hash> hash = common->create_hash();
}
```

`get_xxx_provider(nullptr)` 按优先级选择首个可用实现；指定名称查找失败时返回 `nullptr`。 `get_xxx_supported_provider_names()` 返回以 `nullptr` 结尾的可用实现名称列表， 该列表和 Provider 对象由库持有，调用方无需释放

### 2.3 复制和保存计算状态

使用 `clone()` 创建独立副本，或使用 `copy_from(other)` 替换已有上下文的状态。`copy_from()` 要求双方算法名称、实现名称和序列化长度一致，不匹配时抛出 `std::runtime_error`

保存状态前，使用 `get_serialized_size()` 获取缓冲区大小，再调用 `serialize(out)`。恢复时调用 `deserialize(in)`。调用方必须保证缓冲区足够大，且数据来自同一构建中算法和实现均匹配的上下文；不要将保存的数据用于跨平台或跨版本交换

```c++
#include <gmlib/sm3/provider.h>

#include <stdexcept>
#include <vector>

const auto* provider = sm3::get_sm3_provider("common");
if (provider == nullptr || provider->create_hash == nullptr)
{
    throw std::runtime_error("SM3 provider is unavailable");
}
auto hash = provider->create_hash();
const std::uint8_t message[] = {'a', 'b', 'c'};
hash->update(message, 1);

std::unique_ptr<hash_lib::Hash> branch = hash->clone();
auto copied = provider->create_hash();
copied->copy_from(*hash);

std::vector<std::uint8_t> saved(hash->get_serialized_size());
hash->serialize(saved.data());

auto restored = provider->create_hash();
restored->deserialize(saved.data());
std::vector<std::uint8_t> digest(restored->get_digest_size());
restored->do_final(digest.data(), message + 1, 2);
```

### 2.4 通过 Provider 使用 HMAC

推荐通过所选 Hash Provider 的 `create_hmac()` 创建 `hash_lib::Mac` 对象。MD5、SHA1、SHA224/256/384/512 和 SM3 的可用 Provider 均支持此入口。调用 `init(key, key_len)` 设置密钥并开始计算，通过 `update()` 分段输入消息，最后调用 `do_final()` 输出认证码

```c++
#include <gmlib/sm3/provider.h>

#include <stdexcept>
#include <vector>

const auto* provider = sm3::get_sm3_provider();
if (provider == nullptr || provider->create_hmac == nullptr)
{
    throw std::runtime_error("SM3 HMAC provider is unavailable");
}
std::unique_ptr<hash_lib::Mac> hmac = provider->create_hmac();
const std::uint8_t key[] = {'k', 'e', 'y'};
const std::uint8_t message[] = {'a', 'b', 'c'};
std::vector<std::uint8_t> mac(hmac->get_mac_size());

hmac->init(key, sizeof(key));
hmac->update(message, 1);
hmac->do_final(mac.data(), message + 1, 2);

hmac->init(nullptr, 0);
hmac->do_final(mac.data(), message, sizeof(message));
```

输出缓冲区至少需要 `get_mac_size()` 字节。开始下一条消息前，调用 `init(nullptr, 0)` 复用已配置的密钥，或通过 `init(key, key_len)` 设置新密钥。调用方必须保证复用前已配置密钥

### 2.5 具体类型的可选入口

需要具体类型或模板参数时，仍可使用 `sm3::SM3` 等算法类，以及 `<gmlib/hash_lib/hmac.h>` 中的 `hash_lib::HMac<算法类型>`。一般调用推荐使用前面的 Provider 入口

## 3. 权利与说明

无
