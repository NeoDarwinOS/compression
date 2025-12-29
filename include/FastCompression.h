/*
 * Copyright (C) 2026, Samuel Zormeister.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#ifndef __FASTCOMPRESSION__
#define __FASTCOMPRESSION__

//
// FastCompression notes:
//
// the lzfse encoder's symbol collide with these ones.
//

#if __has_include(<stdint.h>)
#include <stdint.h>
#elif __has_include(<Base.h>)
/* I want to reuse libFastCompression for EDK II. */
#include <Base.h>
#endif

size_t lzvn_encode(void *       dst,
                   size_t       dst_size,
                   const void * src,
                   size_t       src_size,
                   void *       work);

size_t lzvn_decode(void *       dst,
                   size_t       dst_size,
                   const void * src,
                   size_t       src_size);

size_t lzvn_encode_work_size(void);

#endif
