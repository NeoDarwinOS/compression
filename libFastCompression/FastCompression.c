/*
 * Copyright (C) 2026, Samuel Zormeister.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#include "../include/FastCompression.h"
#include "../libcompression/lzfse/lzfse_internal.h"

//
// These are redirect stubs to lzfse.
//

size_t lzvn_encode(void *dst, size_t dst_size, const void *src, size_t src_size, void *work)
{
    return lzvn_encode_buffer(dst, dst_size, src, src_size, work);
}

size_t lzvn_decode(void *dst, size_t dst_size, const void *src, size_t src_size)
{
    return lzvn_decode_buffer(dst, dst_size, src, src_size);
}

size_t lzvn_encode_work_size()
{
    return lzvn_encode_work_size();
}
