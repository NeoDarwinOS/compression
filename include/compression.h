/*
 * Copyright (C) 2026, Samuel Zormeister.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#ifndef __COMPRESSION__
#define __COMPRESSION__

#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

#if __has_feature(assume_nonnull)
    _Pragma("clang assume_nonnull begin")
#else
    #define __nullable
#endif

//
// PROPOSAL:
//
// For an API-breaking change, for algorithms such as LZMA and ZLIB could we encode the level
// in the lower byte?
//
// ex: when passing to deflate or lzma run "level = algorithm & 0x00FF"
//
typedef enum {
    COMPRESSION_LZ4 = 0x100,
    COMPRESSION_LZ4_RAW = 0x101,
    
    COMPRESSION_ZLIB = 0x205,

#if COMPRESSION_LZMA_ENABLED
    COMPRESSION_LZMA = 0x306,
#endif
    
    COMPRESSION_LZFSE = 0x801,

    // The value is a guess, several open source tools reference this as 'COMPRESSION_LZFSE_SMALL' or 'COMPRESSION_LZFSE_IBOOT'
    // Apple's own pccvre tool decodes an IMG4 using 'COMPRESSION_LZFSE_SMALL_BLOCKS'.
    COMPRESSION_LZFSE_SMALL_BLOCKS = 0x891,

    COMPRESSION_LZVN = 0x900,
} compression_algorithm;

#pragma mark - Encode APIs

/*!
 * @function compression_encode_scratch_buffer_size
 */
size_t compression_encode_scratch_buffer_size(compression_algorithm algorithm);

size_t compression_encode_buffer(uint8_t * __restrict dst_buffer, size_t dst_size,
                                 const uint8_t * __restrict src_buffer, size_t src_size,
                                 void *__restrict scratch_buffer,
                                 compression_algorithm algorithm);

#pragma mark - Decode APIs

size_t compression_decode_scratch_buffer_size(compression_algorithm algorithm);

size_t compression_decode_buffer(uint8_t * __restrict dst_buffer, size_t dst_size,
                                 const uint8_t * __restrict src_buffer, size_t src_size,
                                 void *__restrict scratch_buffer,
                                 compression_algorithm algorithm);

#pragma mark - Stream APIs

typedef struct {
    uint8_t *dst_ptr;
    size_t dst_size;
    const uint8_t *src_ptr;
    size_t src_size;
    void *state;
} compression_stream;

typedef enum {
    COMPRESSION_STREAM_ENCODE = 0,
    COMPRESSION_STREAM_DECODE = 1,
} compression_stream_operation;

#if __has_feature(assume_nonnull)
    _Pragma("clang assume_nonnull end")
#endif

#endif /* __DARWIN_COMPRESSION__ */
