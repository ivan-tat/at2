// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.c'

#include "formats/a2i.h"
#include "formats/a2i/check_crc16_a2i.c" // static
#include "formats/a2i/unpack_a2i.c" // static
#include "formats/a2i/get_ins_a2i_v1.c" // static
#include "formats/a2i/get_ins_a2i_v5.c" // static
#include "formats/a2i/get_ins_a2i_v9.c" // static
#include "formats/a2i/load_block_0_a2i_v1.c" // static
#include "formats/a2i/load_block_0_a2i_v5.c" // static
#include "formats/a2i/load_block_0_a2i_v9.c" // static
#include "formats/a2i/load_block_0_a2i_v10.c" // static
#include "formats/a2i/load_instrument_a2i.c"
#if !ADT2PLAY
#include "formats/a2i.h"
#include "formats/a2i/put_ins_a2i_v9.c" // static
#include "formats/a2i/pack_a2i.c" // static
#include "formats/a2i/save_block_0_a2i_v10.c" // static
#include "formats/a2i/save_instrument_a2i.c"
#endif // !ADT2PLAY

#include "formats/a2f.h"
#include "formats/a2f/unpack_a2f.c" // static
#include "formats/a2f/get_ins_macro_a2f_v1.c" // static
#include "formats/a2f/get_ins_a2f_v1.c" // static
#include "formats/a2f/load_block_0_a2f_v1.c" // static
#include "formats/a2f/load_block_0_a2f_v2.c" // static
#include "formats/a2f/load_instrument_a2f.c"
#if !ADT2PLAY
#include "formats/a2f/put_ins_macro_a2f_v1.c" // static
#include "formats/a2f/put_ins_a2f_v1.c" // static
#include "formats/a2f/pack_a2f.c" // static
#include "formats/a2f/save_block_0_a2f_v2.c" // static
#include "formats/a2f/save_instrument_a2f.c"
#endif // !ADT2PLAY

#include "formats/cif.h"
#include "formats/cif/get_ins_cif.c" // static
#include "formats/cif/load_instrument_cif.c"

#include "formats/fin.h"
#include "formats/fin/load_instrument_fin.c"

#include "formats/ins.h"
#include "formats/ins/get_ins_name_ins.c" // static
#include "formats/ins/load_instrument_ins.c"

#include "formats/sbi.h"
#include "formats/sbi/get_ins_name_sbi.c" // static
#include "formats/sbi/load_instrument_sbi.c"

#include "formats/sgi.h"
#include "formats/sgi/get_ins_fm_data_sgi.c" // static
#include "formats/sgi/get_ins_data_sgi.c" // static
#include "formats/sgi/load_instrument_sgi.c"
