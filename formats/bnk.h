// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  BNK instrument bank file format
  Supported file format versions: all
  Filename extensions: .bnk
  All values are little-endian.

  File structure:
    `header_bnk_t'
    `ins_name_bnk_t[header_bnk_t.total_entries]'
      (starts from `header_bnk_t.name_offset' in file)
    `ins_data_bnk_t[header_bnk_t.total_entries]'
      (starts from `header_bnk_t.data_offset' in file)

*****************************************************************************/

#pragma once

#ifndef FORMATS_BNK_H
#define FORMATS_BNK_H 1

#pragma pack(push, 1)

#define ID_SIZE_BNK 6
static const char GCC_ATTRIBUTE((nonstring)) id_bnk[ID_SIZE_BNK] = { "ADLIB-" };

#define INSTRUMENT_NAME_MAX_BNK 9

typedef struct {
  uint16_t data_index;
  bool usage_flag;
  char name[INSTRUMENT_NAME_MAX_BNK];
} ins_name_bnk_t;

//get_ins_name_bnk()

typedef struct {
  struct {
    uint8_t ksl;            // bits 1..0
    uint8_t freq_mult;      // bits 3..0
    uint8_t feedback;       // bits 2..0
    uint8_t attack;         // bits 3..0
    uint8_t sustain_level;  // bits 3..0
    uint8_t sustain;        // bit  0
    uint8_t decay;          // bits 3..0
    uint8_t release;        // bits 3..0
    uint8_t volume;         // bits 5..0
    uint8_t volume_vibrato; // bit  0
    uint8_t pitch_vibrato;  // bit  0
    uint8_t scale_envelope; // bit  0
    uint8_t fm;             // bit  0 (0=additive synthesis, 1=FM)
  } m, c;
  struct {
    uint8_t m, c;           // bits 2..0
  } waveform;
} ins_fm_data_bnk_t;

//get_ins_fm_data_bnk()

typedef struct {
  uint8_t mode;
  uint8_t voice_num;
  ins_fm_data_bnk_t fm_data;
} ins_data_bnk_t;

//get_ins_data_bnk()

typedef struct {
  uint8_t fver_major;
  uint8_t fver_minor;
  char id[ID_SIZE_BNK];
  uint16_t entries_used;
  uint16_t total_entries;
  uint32_t name_offset;
  uint32_t data_offset;
  uint8_t filler[8];
} header_bnk_t;

typedef struct {
  uint16_t capacity;
  uint16_t count;
  ins_name_bnk_t *names;
  ins_data_bnk_t *data;
} ins_bank_bnk_t;

//new_ins_bank_bnk()
//free_ins_bank_bnk()
//load_ins_bank_bnk()

//get_instrument_bank_bnk()

#pragma pack(pop)

#endif //!FORMATS_BNK_H
