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

// FIB (FM-Kingtracker Instrument Bank)

static const char GCC_ATTRIBUTE((nonstring)) fib_id[4] = { "FIB\xF4" };

#pragma pack(push, 1)
typedef struct
{
  char ident[4];
  uint16_t nmins;
} tFIB_HEADER;

typedef struct
{
  uint16_t capacity;
  uint16_t count;
  ins_fmk_t *instruments;
} fib_t;
#pragma pack(pop)

#include "iloadins/fib_new.c" // static
#include "iloadins/fib_free.c" // static
#include "iloadins/load_fib.c" // static

#include "iloadins/fin_bank_new.c"
#include "iloadins/fin_bank_free.c"
#include "iloadins/import_fin_bank_from_fib.c" // static
#include "iloadins/load_fin_bank.c"

#include "iloadins/fib_file_loader_alt.c"

// IBK (Sound Blaster Instrument Bank)

static const char GCC_ATTRIBUTE((nonstring)) ibk_id[4] = { "IBK\x1A" };

#pragma pack(push, 1)
typedef struct
{
  struct
  {
    ins_fm_data_standard_t fm_data;
    uint8_t perc_voice;
    uint8_t unused[4];
  } instruments[SBI_BANK_CAPACITY];
  char names[SBI_BANK_CAPACITY][8+1];
} ibk_t;
#pragma pack(pop)

#include "iloadins/ibk_new.c" // static
#include "iloadins/ibk_free.c" // static
#include "iloadins/load_ibk.c" // static

#include "iloadins/sbi_bank_new.c"
#include "iloadins/sbi_bank_free.c"
#include "iloadins/import_sbi_bank_from_ibk.c" // static
#include "iloadins/load_sbi_bank.c"

#include "iloadins/ibk_file_loader_alt.c"
