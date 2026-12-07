#include <gmlib/cpuinfo/cpuinfo.h>

#if defined(__x86_64__) || defined(__amd64__) || defined(_M_X64) || \
    defined(__i386__) || defined(_M_IX86)

#include <bitset>
#include <cstdint>

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <cpuid.h>
#endif

namespace cpuinfo::x86_64 {

static void cpuid(int data[4], unsigned int leaf, unsigned int subleaf) noexcept
{
#if defined(_MSC_VER)
    __cpuidex(data, (int)(leaf), (int)(subleaf));
#else
    unsigned int eax, ebx, ecx, edx;
    __cpuid_count(leaf, subleaf, eax, ebx, ecx, edx);
    data[0] = (int)(eax);
    data[1] = (int)(ebx);
    data[2] = (int)(ecx);
    data[3] = (int)(edx);
#endif
}

static std::uint64_t xgetbv(unsigned int index) noexcept
{
#if defined(_MSC_VER)
    return _xgetbv(index);
#else
    unsigned int eax, edx;
    __asm__ __volatile__("xgetbv" : "=a"(eax), "=d"(edx) : "c"(index));
    return ((std::uint64_t)(edx) << 32) | eax;
#endif
}

class X86InstructionSet
{
public:
    static const X86InstructionSet& instance() noexcept
    {
        static const X86InstructionSet instructions;
        return instructions;
    }

public:
    bool cpu_supports_adx() const noexcept
    {
        return f_7_ebx_[19];
    }

    bool cpu_supports_aes() const noexcept
    {
        return f_1_ecx_[25];
    }

    bool cpu_supports_avx() const noexcept
    {
        return this->check_avx_support();
    }

    bool cpu_supports_avx2() const noexcept
    {
        return f_7_ebx_[5] && this->check_avx_support();
    }

    bool cpu_supports_avx512f() const noexcept
    {
        return this->check_avx512f_support();
    }

    bool cpu_supports_avx512dq() const noexcept
    {
        return f_7_ebx_[17] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512ifma() const noexcept
    {
        return f_7_ebx_[21] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512pf() const noexcept
    {
        return f_7_ebx_[26] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512er() const noexcept
    {
        return f_7_ebx_[27] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512cd() const noexcept
    {
        return f_7_ebx_[28] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512bw() const noexcept
    {
        return f_7_ebx_[30] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512vl() const noexcept
    {
        return f_7_ebx_[31] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512vbmi() const noexcept
    {
        return f_7_ecx_[1] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512vbmi2() const noexcept
    {
        return f_7_ecx_[6] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512vnni() const noexcept
    {
        return f_7_ecx_[11] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512bitalg() const noexcept
    {
        return f_7_ecx_[12] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512vpopcntdq() const noexcept
    {
        return f_7_ecx_[14] && this->check_avx512f_support();
    }

    bool cpu_supports_avx5124vnniw() const noexcept
    {
        return f_7_edx_[2] && this->check_avx512f_support();
    }

    bool cpu_supports_avx5124fmaps() const noexcept
    {
        return f_7_edx_[3] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512vp2intersect() const noexcept
    {
        return f_7_edx_[8] && this->check_avx512f_support();
    }

    bool cpu_supports_avx512fp16() const noexcept
    {
        return f_7_edx_[23] && this->check_avx512f_support() &&
               this->cpu_supports_avx512bw();
    }

    bool cpu_supports_avx512bf16() const noexcept
    {
        return f_71_eax_[5] && this->check_avx512f_support();
    }

    bool cpu_supports_avxvnni() const noexcept
    {
        return f_71_eax_[4] && this->check_avx_support();
    }

    bool cpu_supports_avxifma() const noexcept
    {
        return f_71_eax_[23] && this->check_avx_support();
    }

    bool cpu_supports_avxvnniint8() const noexcept
    {
        return f_71_edx_[4] && this->check_avx_support();
    }

    bool cpu_supports_avxvnniint16() const noexcept
    {
        return f_71_edx_[10] && this->check_avx_support();
    }

    bool cpu_supports_avxneconvert() const noexcept
    {
        return f_71_edx_[5] && this->check_avx_support();
    }

    bool cpu_supports_vaes() const noexcept
    {
        return f_7_ecx_[9] && this->check_avx_support();
    }

    bool cpu_supports_vpclmulqdq() const noexcept
    {
        return f_7_ecx_[10] && this->check_avx_support();
    }

    bool cpu_supports_bmi1() const noexcept
    {
        return f_7_ebx_[3];
    }

    bool cpu_supports_bmi2() const noexcept
    {
        return f_7_ebx_[8];
    }

    bool cpu_supports_f16c() const noexcept
    {
        return f_1_ecx_[29] && this->check_avx_support();
    }

    bool cpu_supports_fma() const noexcept
    {
        return f_1_ecx_[12] && this->check_avx_support();
    }

    bool cpu_supports_gfni() const noexcept
    {
        return f_7_ecx_[8];
    }

    bool cpu_supports_lzcnt() const noexcept
    {
        return f_81_ecx_[5];
    }

    bool cpu_supports_movbe() const noexcept
    {
        return f_1_ecx_[22];
    }

    bool cpu_supports_pclmulqdq() const noexcept
    {
        return f_1_ecx_[1];
    }

    bool cpu_supports_popcnt() const noexcept
    {
        return f_1_ecx_[23];
    }

    bool cpu_supports_rdrand() const noexcept
    {
        return f_1_ecx_[30];
    }

    bool cpu_supports_rdseed() const noexcept
    {
        return f_7_ebx_[18];
    }

    bool cpu_supports_sha() const noexcept
    {
        return f_7_ebx_[29];
    }

    bool cpu_supports_sha512() const noexcept
    {
        return f_71_eax_[0] && this->check_avx_support();
    }

    bool cpu_supports_sm3() const noexcept
    {
        return f_71_eax_[1] && this->check_avx_support();
    }

    bool cpu_supports_sm4() const noexcept
    {
        return f_71_eax_[2] && this->check_avx_support();
    }

    bool cpu_supports_sse() const noexcept
    {
        return f_1_edx_[25];
    }

    bool cpu_supports_sse2() const noexcept
    {
        return f_1_edx_[26];
    }

    bool cpu_supports_sse3() const noexcept
    {
        return f_1_ecx_[0];
    }

    bool cpu_supports_sse4_1() const noexcept
    {
        return f_1_ecx_[19];
    }

    bool cpu_supports_sse4_2() const noexcept
    {
        return f_1_ecx_[20];
    }

    bool cpu_supports_ssse3() const noexcept
    {
        return f_1_ecx_[9];
    }

    bool cpu_supports_xsave() const noexcept
    {
        return f_1_ecx_[26];
    }

    bool cpu_supports_osxsave() const noexcept
    {
        return f_1_ecx_[27];
    }

private:
    bool check_avx_support() const noexcept
    {
        return f_1_ecx_[28] && f_1_ecx_[27] && (xcr0_ & 0x06) == 0x06;
    }

    bool check_avx512f_support() const noexcept
    {
        return f_7_ebx_[16] && this->check_avx_support() &&
               (xcr0_ & 0xe6) == 0xe6;
    }

    std::bitset<32> f_1_ecx_{};
    std::bitset<32> f_1_edx_{};
    std::bitset<32> f_7_ebx_{};
    std::bitset<32> f_7_ecx_{};
    std::bitset<32> f_7_edx_{};
    std::bitset<32> f_71_eax_{};
    std::bitset<32> f_71_edx_{};
    std::bitset<32> f_81_ecx_{};
    std::uint64_t   xcr0_ = 0;

    X86InstructionSet() noexcept
    {
        int data[4];
        cpuid(data, 0, 0);
        unsigned int max_leaf = (unsigned int)(data[0]);
        if (max_leaf >= 1)
        {
            cpuid(data, 1, 0);
            f_1_ecx_ = (unsigned int)(data[2]);
            f_1_edx_ = (unsigned int)(data[3]);
            if (f_1_ecx_[27])
            {
                xcr0_ = xgetbv(0);
            }
        }
        if (max_leaf >= 7)
        {
            cpuid(data, 7, 0);
            unsigned int max_subleaf = (unsigned int)(data[0]);
            f_7_ebx_                 = (unsigned int)(data[1]);
            f_7_ecx_                 = (unsigned int)(data[2]);
            f_7_edx_                 = (unsigned int)(data[3]);
            if (max_subleaf >= 1)
            {
                cpuid(data, 7, 1);
                f_71_eax_ = (unsigned int)(data[0]);
                f_71_edx_ = (unsigned int)(data[3]);
            }
        }
        cpuid(data, 0x80000000u, 0);
        unsigned int max_extended_leaf = (unsigned int)(data[0]);
        if (max_extended_leaf >= 0x80000001u)
        {
            cpuid(data, 0x80000001u, 0);
            f_81_ecx_ = (unsigned int)(data[2]);
        }
    }
};

} // namespace cpuinfo::x86_64

#define CPUINFO_DISPATCH(feature) \
    X86InstructionSet::instance().cpu_supports_##feature()

#else

#define CPUINFO_DISPATCH(feature) false

#endif

namespace cpuinfo::x86_64 {

bool cpu_supports_adx() noexcept
{
    return CPUINFO_DISPATCH(adx);
}

bool cpu_supports_aes() noexcept
{
    return CPUINFO_DISPATCH(aes);
}

bool cpu_supports_avx() noexcept
{
    return CPUINFO_DISPATCH(avx);
}

bool cpu_supports_avx2() noexcept
{
    return CPUINFO_DISPATCH(avx2);
}

bool cpu_supports_avx512f() noexcept
{
    return CPUINFO_DISPATCH(avx512f);
}

bool cpu_supports_avx512dq() noexcept
{
    return CPUINFO_DISPATCH(avx512dq);
}

bool cpu_supports_avx512ifma() noexcept
{
    return CPUINFO_DISPATCH(avx512ifma);
}

bool cpu_supports_avx512pf() noexcept
{
    return CPUINFO_DISPATCH(avx512pf);
}

bool cpu_supports_avx512er() noexcept
{
    return CPUINFO_DISPATCH(avx512er);
}

bool cpu_supports_avx512cd() noexcept
{
    return CPUINFO_DISPATCH(avx512cd);
}

bool cpu_supports_avx512bw() noexcept
{
    return CPUINFO_DISPATCH(avx512bw);
}

bool cpu_supports_avx512vl() noexcept
{
    return CPUINFO_DISPATCH(avx512vl);
}

bool cpu_supports_avx512vbmi() noexcept
{
    return CPUINFO_DISPATCH(avx512vbmi);
}

bool cpu_supports_avx512vbmi2() noexcept
{
    return CPUINFO_DISPATCH(avx512vbmi2);
}

bool cpu_supports_avx512vnni() noexcept
{
    return CPUINFO_DISPATCH(avx512vnni);
}

bool cpu_supports_avx512bitalg() noexcept
{
    return CPUINFO_DISPATCH(avx512bitalg);
}

bool cpu_supports_avx512vpopcntdq() noexcept
{
    return CPUINFO_DISPATCH(avx512vpopcntdq);
}

bool cpu_supports_avx5124vnniw() noexcept
{
    return CPUINFO_DISPATCH(avx5124vnniw);
}

bool cpu_supports_avx5124fmaps() noexcept
{
    return CPUINFO_DISPATCH(avx5124fmaps);
}

bool cpu_supports_avx512vp2intersect() noexcept
{
    return CPUINFO_DISPATCH(avx512vp2intersect);
}

bool cpu_supports_avx512fp16() noexcept
{
    return CPUINFO_DISPATCH(avx512fp16);
}

bool cpu_supports_avx512bf16() noexcept
{
    return CPUINFO_DISPATCH(avx512bf16);
}

bool cpu_supports_avxvnni() noexcept
{
    return CPUINFO_DISPATCH(avxvnni);
}

bool cpu_supports_avxifma() noexcept
{
    return CPUINFO_DISPATCH(avxifma);
}

bool cpu_supports_avxvnniint8() noexcept
{
    return CPUINFO_DISPATCH(avxvnniint8);
}

bool cpu_supports_avxvnniint16() noexcept
{
    return CPUINFO_DISPATCH(avxvnniint16);
}

bool cpu_supports_avxneconvert() noexcept
{
    return CPUINFO_DISPATCH(avxneconvert);
}

bool cpu_supports_vaes() noexcept
{
    return CPUINFO_DISPATCH(vaes);
}

bool cpu_supports_vpclmulqdq() noexcept
{
    return CPUINFO_DISPATCH(vpclmulqdq);
}

bool cpu_supports_bmi1() noexcept
{
    return CPUINFO_DISPATCH(bmi1);
}

bool cpu_supports_bmi2() noexcept
{
    return CPUINFO_DISPATCH(bmi2);
}

bool cpu_supports_f16c() noexcept
{
    return CPUINFO_DISPATCH(f16c);
}

bool cpu_supports_fma() noexcept
{
    return CPUINFO_DISPATCH(fma);
}

bool cpu_supports_gfni() noexcept
{
    return CPUINFO_DISPATCH(gfni);
}

bool cpu_supports_lzcnt() noexcept
{
    return CPUINFO_DISPATCH(lzcnt);
}

bool cpu_supports_movbe() noexcept
{
    return CPUINFO_DISPATCH(movbe);
}

bool cpu_supports_pclmulqdq() noexcept
{
    return CPUINFO_DISPATCH(pclmulqdq);
}

bool cpu_supports_popcnt() noexcept
{
    return CPUINFO_DISPATCH(popcnt);
}

bool cpu_supports_rdrand() noexcept
{
    return CPUINFO_DISPATCH(rdrand);
}

bool cpu_supports_rdseed() noexcept
{
    return CPUINFO_DISPATCH(rdseed);
}

bool cpu_supports_sha() noexcept
{
    return CPUINFO_DISPATCH(sha);
}

bool cpu_supports_sha512() noexcept
{
    return CPUINFO_DISPATCH(sha512);
}

bool cpu_supports_sm3() noexcept
{
    return CPUINFO_DISPATCH(sm3);
}

bool cpu_supports_sm4() noexcept
{
    return CPUINFO_DISPATCH(sm4);
}

bool cpu_supports_sse() noexcept
{
    return CPUINFO_DISPATCH(sse);
}

bool cpu_supports_sse2() noexcept
{
    return CPUINFO_DISPATCH(sse2);
}

bool cpu_supports_sse3() noexcept
{
    return CPUINFO_DISPATCH(sse3);
}

bool cpu_supports_sse4_1() noexcept
{
    return CPUINFO_DISPATCH(sse4_1);
}

bool cpu_supports_sse4_2() noexcept
{
    return CPUINFO_DISPATCH(sse4_2);
}

bool cpu_supports_ssse3() noexcept
{
    return CPUINFO_DISPATCH(ssse3);
}

bool cpu_supports_xsave() noexcept
{
    return CPUINFO_DISPATCH(xsave);
}

bool cpu_supports_osxsave() noexcept
{
    return CPUINFO_DISPATCH(osxsave);
}

} // namespace cpuinfo::x86_64

#undef CPUINFO_DISPATCH
