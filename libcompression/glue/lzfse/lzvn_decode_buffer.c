/*
 * Copyright (C) 2026, Samuel Zormeister.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#include "lzfse_internal.h"
#include "lzvn_decode_base.h"

//
// Despite claiming to export this, LZFSE does not.
//
size_t lzvn_decode_buffer(void *__restrict dst, 
    size_t dst_size, const void *__restrict src, 
    size_t src_size)
{
    lzvn_decoder_state s;

    memset(&s, 0x00, sizeof(s));

    s.dst_begin = dst;
    s.dst_end = dst + dst_size;
    s.src = src;
    s.src_end = src + src_size;

    lzvn_decode_base(&s);

    return (size_t)(s.dst - (uint8_t*)dst);
}
