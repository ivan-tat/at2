// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.c'

///--- Instrument banks ---///

#define MAX_TIMBRES 4096

#include "formats/bnk.h"
#include "formats/bnk/get_ins_name_bnk.c" // static
#include "formats/bnk/get_ins_fm_data_bnk.c" // static
#include "formats/bnk/get_ins_data_bnk.c" // static
#include "formats/bnk/new_ins_bank_bnk.c" // static
#include "formats/bnk/free_ins_bank_bnk.c" // static
#include "formats/bnk/load_ins_bank_bnk.c" // static
#include "formats/bnk/new_instrument_bank_bnk.c"
#include "formats/bnk/free_instrument_bank_bnk.c"
#include "formats/bnk/get_instrument_bank_bnk.c" // static
#include "formats/bnk/load_instrument_bank_bnk.c"
#include "formats/bnk/load_instrument_from_bank_bnk.c"

#include "formats/fib.h"
#include "formats/fib/new_ins_bank_fib.c" // static
#include "formats/fib/free_ins_bank_fib.c" // static
#include "formats/fib/load_ins_bank_fib.c" // static
#include "formats/fib/new_instrument_bank_fib.c"
#include "formats/fib/free_instrument_bank_fib.c"
#include "formats/fib/get_instrument_bank_fib.c" // static
#include "formats/fib/load_instrument_bank_fib.c"
#include "formats/fib/load_instrument_from_bank_fib.c"

#include "formats/ibk.h"
#include "formats/ibk/get_ins_name_ibk.c" // static
#include "formats/ibk/new_ins_bank_ibk.c" // static
#include "formats/ibk/free_ins_bank_ibk.c" // static
#include "formats/ibk/load_ins_bank_ibk.c" // static
#include "formats/ibk/new_instrument_bank_ibk.c"
#include "formats/ibk/free_instrument_bank_ibk.c"
#include "formats/ibk/get_instrument_bank_ibk.c" // static
#include "formats/ibk/load_instrument_bank_ibk.c"
#include "formats/ibk/load_instrument_from_bank_ibk.c"
