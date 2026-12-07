#ifndef CPUINFO_CPUINFO_H
#define CPUINFO_CPUINFO_H

namespace cpuinfo {

namespace x86_64 {

bool cpu_supports_adx() noexcept;
bool cpu_supports_aes() noexcept;
bool cpu_supports_avx() noexcept;
bool cpu_supports_avx2() noexcept;
bool cpu_supports_avx512f() noexcept;
bool cpu_supports_avx512dq() noexcept;
bool cpu_supports_avx512ifma() noexcept;
bool cpu_supports_avx512pf() noexcept;
bool cpu_supports_avx512er() noexcept;
bool cpu_supports_avx512cd() noexcept;
bool cpu_supports_avx512bw() noexcept;
bool cpu_supports_avx512vl() noexcept;
bool cpu_supports_avx512vbmi() noexcept;
bool cpu_supports_avx512vbmi2() noexcept;
bool cpu_supports_avx512vnni() noexcept;
bool cpu_supports_avx512bitalg() noexcept;
bool cpu_supports_avx512vpopcntdq() noexcept;
bool cpu_supports_avx5124vnniw() noexcept;
bool cpu_supports_avx5124fmaps() noexcept;
bool cpu_supports_avx512vp2intersect() noexcept;
bool cpu_supports_avx512fp16() noexcept;
bool cpu_supports_avx512bf16() noexcept;
bool cpu_supports_avxvnni() noexcept;
bool cpu_supports_avxifma() noexcept;
bool cpu_supports_avxvnniint8() noexcept;
bool cpu_supports_avxvnniint16() noexcept;
bool cpu_supports_avxneconvert() noexcept;
bool cpu_supports_vaes() noexcept;
bool cpu_supports_vpclmulqdq() noexcept;
bool cpu_supports_bmi1() noexcept;
bool cpu_supports_bmi2() noexcept;
bool cpu_supports_f16c() noexcept;
bool cpu_supports_fma() noexcept;
bool cpu_supports_gfni() noexcept;
bool cpu_supports_lzcnt() noexcept;
bool cpu_supports_movbe() noexcept;
bool cpu_supports_pclmulqdq() noexcept;
bool cpu_supports_popcnt() noexcept;
bool cpu_supports_rdrand() noexcept;
bool cpu_supports_rdseed() noexcept;
bool cpu_supports_sha() noexcept;
bool cpu_supports_sha512() noexcept;
bool cpu_supports_sm3() noexcept;
bool cpu_supports_sm4() noexcept;
bool cpu_supports_sse() noexcept;
bool cpu_supports_sse2() noexcept;
bool cpu_supports_sse3() noexcept;
bool cpu_supports_sse4_1() noexcept;
bool cpu_supports_sse4_2() noexcept;
bool cpu_supports_ssse3() noexcept;
bool cpu_supports_xsave() noexcept;
bool cpu_supports_osxsave() noexcept;

}; // namespace x86_64

namespace arm {

// HWCAP

bool cpu_supports_swp() noexcept;
bool cpu_supports_half() noexcept;
bool cpu_supports_thumb() noexcept;
bool cpu_supports_26bit() noexcept;
bool cpu_supports_fast_mult() noexcept;
bool cpu_supports_fpa() noexcept;
bool cpu_supports_vfp() noexcept;
bool cpu_supports_edsp() noexcept;
bool cpu_supports_java() noexcept;
bool cpu_supports_iwmmxt() noexcept;
bool cpu_supports_crunch() noexcept;
bool cpu_supports_thumbee() noexcept;
bool cpu_supports_neon() noexcept;
bool cpu_supports_vfpv3() noexcept;
bool cpu_supports_vfpv3d16() noexcept;
bool cpu_supports_tls() noexcept;
bool cpu_supports_vfpv4() noexcept;
bool cpu_supports_idiva() noexcept;
bool cpu_supports_idivt() noexcept;
bool cpu_supports_vfpd32() noexcept;
bool cpu_supports_idiv() noexcept;
bool cpu_supports_lpae() noexcept;
bool cpu_supports_evtstrm() noexcept;

// HWCAP2
bool cpu_supports_aes() noexcept;
bool cpu_supports_pmull() noexcept;
bool cpu_supports_sha1() noexcept;
bool cpu_supports_sha2() noexcept;
bool cpu_supports_crc32() noexcept;

}; // namespace arm

namespace aarch64 {

// HWCAP

bool cpu_supports_fp() noexcept;
bool cpu_supports_asimd() noexcept;
bool cpu_supports_evtstrm() noexcept;
bool cpu_supports_aes() noexcept;
bool cpu_supports_pmull() noexcept;
bool cpu_supports_sha1() noexcept;
bool cpu_supports_sha2() noexcept;
bool cpu_supports_crc32() noexcept;
bool cpu_supports_atomics() noexcept;
bool cpu_supports_fphp() noexcept;
bool cpu_supports_asimdhp() noexcept;
bool cpu_supports_cpuid() noexcept;
bool cpu_supports_asimdrdm() noexcept;
bool cpu_supports_jscvt() noexcept;
bool cpu_supports_fcma() noexcept;
bool cpu_supports_lrcpc() noexcept;
bool cpu_supports_dcpop() noexcept;
bool cpu_supports_sha3() noexcept;
bool cpu_supports_sm3() noexcept;
bool cpu_supports_sm4() noexcept;
bool cpu_supports_asimddp() noexcept;
bool cpu_supports_sha512() noexcept;
bool cpu_supports_sve() noexcept;
bool cpu_supports_asimdfhm() noexcept;
bool cpu_supports_dit() noexcept;
bool cpu_supports_uscat() noexcept;
bool cpu_supports_ilrcpc() noexcept;
bool cpu_supports_flagm() noexcept;
bool cpu_supports_ssbs() noexcept;
bool cpu_supports_sb() noexcept;
bool cpu_supports_paca() noexcept;
bool cpu_supports_pacg() noexcept;

// HWCAP2

bool cpu_supports_dcpodp() noexcept;
bool cpu_supports_sve2() noexcept;
bool cpu_supports_sveaes() noexcept;
bool cpu_supports_svepmull() noexcept;
bool cpu_supports_svebitperm() noexcept;
bool cpu_supports_svesha3() noexcept;
bool cpu_supports_svesm4() noexcept;
bool cpu_supports_flagm2() noexcept;
bool cpu_supports_frint() noexcept;
bool cpu_supports_svei8mm() noexcept;
bool cpu_supports_svef32mm() noexcept;
bool cpu_supports_svef64mm() noexcept;
bool cpu_supports_svebf16() noexcept;
bool cpu_supports_i8mm() noexcept;
bool cpu_supports_bf16() noexcept;
bool cpu_supports_dgh() noexcept;
bool cpu_supports_rng() noexcept;
bool cpu_supports_bti() noexcept;
bool cpu_supports_mte() noexcept;

}; // namespace aarch64

} // namespace cpuinfo

#endif
