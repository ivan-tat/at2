// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.c'

#if !ADT2PLAY
#include "formats/common/get_ins_fm_data_standard.c" // static
#include "formats/common/get_ins_data_standard.c"

#include "formats/calc_packed_limit.c" // static

#include "formats/_block_sizes_crc16.c" // static
#endif // !ADT2PLAY
#include "formats/_block_sizes_crc32.c" // static

#include "formats/next_progress_step.c" // static
#if !ADT2PLAY
#include "formats/next_saver_step.c" // static
#endif // !ADT2PLAY
