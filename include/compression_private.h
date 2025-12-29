/*
 * Copyright (C) 2026, Samuel Zormeister.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#ifndef __COMPRESSION_PRIVATE__
#define __COMPRESSION_PRIVATE__

#include <compression.h>

/*
 * lzma provided by liblzma.5.dylib (xz-utils, 5.0.5 as of Darwin 19.6)
 *
 * public SDK is bleached, has no lzma headers
 *
 * NOTE: libcompression is probably the only official way to use LZMA on Apple's Darwin.
 */

#if COMPRESSION_LZMA_ENABLED
size_t lzma_encode_scratch_size(void);
size_t lzma_decode_scratch_size(void);

size_t lzma_decode_buffer(void *dst_buffer, size_t dst_size, uint8_t *src_buffer, size_t src_size, void *work);
size_t lzma_encode_buffer(oid *dst_buffer, size_t dst_size, uint8_t *src_buffer, size_t src_size, void *work);
#endif

// Unknown types for compression APIs:
// COMPRESSION_ZLIB5_RFC1950
// COMPRESSION_ZLIB5

//
// Re-export certain functions from imported libraries.
//
size_t lzfse_decode_scratch_size();
size_t lzfse_encode_scratch_size();

size_t lzfse_encode_buffer(uint8_t *__restrict dst_buffer,
                                     size_t dst_size,
                                     const uint8_t *__restrict src_buffer,
                                     size_t src_size,
                                     void *__restrict scratch_buffer);

size_t lzfse_decode_buffer(uint8_t *__restrict dst_buffer,
                                     size_t dst_size,
                                     const uint8_t *__restrict src_buffer,
                                     size_t src_size,
                                     void *__restrict scratch_buffer);

size_t lzvn_decode_scratch_size(void);
size_t lzvn_encode_scratch_size(void);

size_t lzvn_encode_buffer(void *__restrict dst, size_t dst_size,
                          const void *__restrict src, size_t src_size,
                          void *__restrict work);
size_t lzvn_decode_buffer(void *__restrict dst, size_t dst_size,
                          const void *__restrict src, size_t src_size);

#endif /* __COMPRESSION_PRIVATE__ */
