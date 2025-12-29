/*
 * Copyright (C) 2026, Samuel Zormeister.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#include "../include/compression_private.h"

#include "lz4/lz4.h"
#include "lzfse/lzfse.h"

extern size_t lzvn_encode_scratch_size();

size_t compression_encode_scratch_buffer_size(compression_algorithm algorithm)
{
    switch (algorithm) {
        case COMPRESSION_LZ4:
        case COMPRESSION_LZ4_RAW:
            return lz4_encode_scratch_size;
        case COMPRESSION_LZFSE:
            return lzfse_encode_scratch_size();
        case COMPRESSION_LZVN:
            return lzvn_encode_scratch_size();
        default:
            return 0;
    }
}


