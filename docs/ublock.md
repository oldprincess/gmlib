# uBlock

## 1. 基本介绍

> 吴文玲, 张蕾, 郑雅菲, 李灵琛. 分组密码 uBlock[J]. 密码学报, 2019, 6(6): 690–703.
>
> WU W L, ZHANG L, ZHENG Y F, LI L C. The block cipher uBlock[J]. Journal of Cryptologic Research, 2019, 6(6): 690–703.

## 2. 接口说明

略

## 3. 权利与说明

针对uBlock算法的实现采用了多种优化方案，在本节中进行具体说明。

- ublock common

普通实现。

- ublock lut

以 uBlock-128-128 为例，记 `S` 为逐半字节的 S-box 替换，`B` 为轮内的异或与循环移位混合，`P = PL128 || PR128` 为左右两部分的字节重排，`RK[0..16]` 为原始轮密钥。下标 `inv` 表示对应的逆变换。

通用版本逐步执行各个变换：

```text
Encrypt(plaintext):
    X = LoadBE(plaintext)
    for i = 0 .. 15:
        X = X XOR RK[i]
        X = S(X)
        X = B(X)
        X = P(X)
    return StoreBE(X XOR RK[16])

Decrypt(ciphertext):
    X = LoadBE(ciphertext)
    for i = 16 .. 1:
        X = X XOR RK[i]
        X = P_inv(X)
        X = B_inv(X)
        X = S_inv(X)
    return StoreBE(X XOR RK[0])
```

优化版本将 `S` 与 `B` 融合为 8 位查表，内部状态用 4 个 `u32` 保存。加密时将每轮末尾的 `P` 移到下一轮开始，通过固定位置取字节实现；输入和输出重排分别与加载、保存合并。普通轮密钥预先做 `P_inv`，最后一轮密钥保持原样。

```text
# 加密密钥预处理
for i = 0 .. 15:
    EK[i] = P_inv(RK[i])
EK[16] = RK[16]

Encrypt(plaintext):
    X = P_inv(LoadBE(plaintext))
    for i = 0 .. 15:
        X = X XOR EK[i]
        X = Lookup_B_S(P(X))     # P：固定位置取字节；B(S(...))：查表后异或
    return StoreBE(P(X) XOR EK[16])

# 解密密钥预处理，L = P ∘ B，L_inv = B_inv ∘ P_inv
DK[0] = RK[0]
for i = 1 .. 16:
    DK[i] = L_inv(RK[i])

Decrypt(ciphertext):
    X = Lookup_L_inv(LoadBE(ciphertext)) XOR DK[16]
    for i = 15 .. 1:
        X = Lookup_L_inv_S_inv(X) XOR DK[i]
    return StoreBE(S_inv(X) XOR DK[0])
```

- ublock standard

核心代码复用"全国密码算法设计竞赛"中uBlock密码算法的提交代码，需要处理器平台支持SSSE3指令集。

> <https://sfjs.cacrnet.org.cn/site/term/list_76_1.html>

- ublock gong25

使用龚等人的优化方法加速. [链接](https://jos.org.cn/jos/article/abstract/7316)

> 龚子睿, 郭华, 陈晨, 等. FBS-uBlock: 灵活的 uBlock 算法比特切片优化方法[J]. 软件学报, 2025, 36(10): 4827-4845.

```bibtex
@Article{20254827,
  title   = {FBS-uBlock: 灵活的uBlock算法比特切片优化方法},
  author  = {龚子睿,郭华,陈晨,张宇轩,陈俊鑫,关振宇},
  journal = {软件学报},
  volume  = {36},
  number  = {10},
  pages   = {4827},
  numpages= {19.0000},
  year    = {2025},
  month   = {10},
  doi     = {10.13328/j.cnki.jos.007316},
  publisher = {科学出版社}
}
```