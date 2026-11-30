// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Sound Blaster instrument bank file format
  Supported file format versions: all
  Filename extension: .ibk

  File structure:
    4 bytes signature (see `ID_IBK')
    `ins_bank_ibk_t'

*****************************************************************************/

#pragma once

#ifndef FORMATS_IBK_H
#define FORMATS_IBK_H 1

#pragma pack(push, 1)

#define ID_IBK MK_UINT32 ('I', 'B', 'K', '\x1A')

typedef struct {
  ins_fm_data_standard_t fm_data;
  uint8_t unused[5];
} ins_data_ibk_t;

typedef char ins_name_ibk_t[INSTRUMENT_NAME_MAX_IBK];

//get_ins_name_ibk()

typedef struct {
  ins_data_ibk_t data[INSTRUMENT_BANK_CAPACITY_IBK];
  ins_name_ibk_t names[INSTRUMENT_BANK_CAPACITY_IBK];
} ins_bank_ibk_t;

//new_ins_bank_ibk()
//free_ins_bank_ibk()
//load_ins_bank_ibk()

//get_instrument_bank_ibk()

#pragma pack(pop)

#endif // !DEFINED(FORMATS_IBK_H)
