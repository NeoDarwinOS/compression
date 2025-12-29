/* x86_features.c - x86 feature check
 *
 * Copyright (C) 2013 Intel Corporation. All rights reserved.
 * Author:
 *  Jim Kukunas
 *
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

#include "zbuild.h"
#include "x86_features.h"

//
// compression project additions.
//
// In this context, we use __APPLE__ to detect Darwin.
//
// It would be better to use <TargetConditionals.h>
//
#if __APPLE__
#if KERNEL
#include <i386/cpuid.h>
#else
#include <System/i386/cpu_capabilities.h>
#endif
#endif

#if defined(HAVE_CPUID_MS)
#   include <intrin.h>
#elif defined(HAVE_CPUID_GNU)
// Newer versions of GCC and clang come with cpuid.h
#  include <cpuid.h>
#  ifdef X86_HAVE_XSAVE_INTRIN
#    if __GNUC__ == 8
#      include <xsaveintrin.h>
#    else
#      include <immintrin.h>
#    endif
#  endif
#endif

#include <string.h>

#if !__APPLE__
static inline void cpuid(int info, unsigned* eax, unsigned* ebx, unsigned* ecx, unsigned* edx) {
#if defined(HAVE_CPUID_MS)
    unsigned int registers[4];
    __cpuid((int *)registers, info);

    *eax = registers[0];
    *ebx = registers[1];
    *ecx = registers[2];
    *edx = registers[3];
#elif defined(HAVE_CPUID_GNU)
    *eax = *ebx = *ecx = *edx = 0;
    __cpuid(info, *eax, *ebx, *ecx, *edx);
#else
    /* When using this fallback, the faster SSE/AVX code is disabled */
    *eax = *ebx = *ecx = *edx = 0;
#endif
}

static inline void cpuidex(int info, int subinfo, unsigned* eax, unsigned* ebx, unsigned* ecx, unsigned* edx) {
#if defined(HAVE_CPUID_MS)
    unsigned int registers[4];
    __cpuidex((int *)registers, info, subinfo);

    *eax = registers[0];
    *ebx = registers[1];
    *ecx = registers[2];
    *edx = registers[3];
#elif defined(HAVE_CPUID_GNU)
    *eax = *ebx = *ecx = *edx = 0;
    __cpuid_count(info, subinfo, *eax, *ebx, *ecx, *edx);
#else
    /* When using this fallback, the faster SSE/AVX code is disabled */
    *eax = *ebx = *ecx = *edx = 0;
#endif
}

static inline uint64_t xgetbv(unsigned int xcr) {
#if defined(_MSC_VER) || defined(X86_HAVE_XSAVE_INTRIN)
    return _xgetbv(xcr);
#elif defined(__GNUC__)
    uint32_t eax, edx;
    __asm__ ( ".byte 0x0f, 0x01, 0xd0" : "=a"(eax), "=d"(edx) : "c"(xcr));
    return (uint64_t)(edx) << 32 | eax;
#else
    /* When using this fallback, some of the faster code is disabled */
    return 0;
#endif
}

void Z_INTERNAL x86_check_features(struct x86_cpu_features *features) {
    unsigned eax, ebx, ecx, edx;
    unsigned maxbasic;

    cpuid(0, &maxbasic, &ebx, &ecx, &edx);
    cpuid(1 /*CPU_PROCINFO_AND_FEATUREBITS*/, &eax, &ebx, &ecx, &edx);

    features->has_sse2 = edx & 0x4000000;
    features->has_ssse3 = ecx & 0x200;
    features->has_sse41 = ecx & 0x80000;
    features->has_sse42 = ecx & 0x100000;
    features->has_pclmulqdq = ecx & 0x2;

    if (ecx & 0x08000000) {
        uint64_t xfeature = xgetbv(0);

        features->has_os_save_ymm = ((xfeature & 0x06) == 0x06);
        features->has_os_save_zmm = ((xfeature & 0xe6) == 0xe6);
    }

    if (maxbasic >= 7) {
        // Reference: https://software.intel.com/sites/default/files/article/405250/how-to-detect-new-instruction-support-in-the-4th-generation-intel-core-processor-family.pdf
        cpuidex(7, 0, &eax, &ebx, &ecx, &edx);

        // check BMI2 bit
        features->has_bmi2 = ebx & 0x100;

        // check AVX2 bit if the OS supports saving YMM registers
        if (features->has_os_save_ymm) {
            features->has_avx2 = ebx & 0x20;
        }

        // check AVX512 bits if the OS supports saving ZMM registers
        if (features->has_os_save_zmm) {
            features->has_avx512f = ebx & 0x00010000;
            if (features->has_avx512f) {
                // According to the Intel Software Developer's Manual, AVX512F must be enabled too in order to enable
                // AVX512(DQ,BW,VL).
                features->has_avx512dq = ebx & 0x00020000;
                features->has_avx512bw = ebx & 0x40000000;
                features->has_avx512vl = ebx & 0x80000000;
            }
            features->has_avx512_common = features->has_avx512f && features->has_avx512dq && features->has_avx512bw \
              && features->has_avx512vl && features->has_bmi2;
            features->has_avx512vnni = ecx & 0x800;
            features->has_vpclmulqdq = ecx & 0x400;
        }
    }
}

#endif

//
// compresison project additions
//
#if __APPLE__ && KERNEL

void Z_INTERNAL x86_check_features(struct x86_cpu_features *features) {
    //
    // Darwin expects SSE 2 and SSE 3. Match it.
    //
    features->has_sse2 = 1;
    
    //
    // have to add conditionals here- is there a better way to do this?
    //
    features->has_ssse3 = (cpuid_features() & CPUID_FEATURE_SSSE3) != 0;
    features->has_sse41 = (cpuid_features() & CPUID_FEATURE_SSE4_1) != 0;
    features->has_sse42 = (cpuid_features() & CPUID_FEATURE_SSE4_2) != 0;
    features->has_avx2 = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_AVX2) != 0;
    features->has_bmi2 = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_BMI2) != 0;
    features->has_pclmulqdq = (cpuid_features() & CPUID_FEATURE_PCLMULQDQ) != 0;
    features->has_avx512f = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_AVX512F) != 0;
    features->has_avx512dq = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_AVX512DQ) != 0;
    features->has_avx512bw = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_AVX512BW) != 0;
    features->has_avx512vl = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_AVX512VL) != 0;
    features->has_avx512_common = features->has_avx512f &&
                                    features->has_avx512bw &&
                                    features->has_avx512dq &&
                                    features->has_avx512vl &&
                                    features->has_bmi2;

    features->has_avx512vnni = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_AVX512VNNI) != 0;
    features->has_vpclmulqdq = (cpuid_info()->cpuid_leaf7_features & CPUID_LEAF7_FEATURE_VPCLMULQDQ) != 0;
    
    features->has_os_save_ymm = 0;
    features->has_os_save_zmm = 0;
}

#endif
