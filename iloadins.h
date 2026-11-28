// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.h'

#pragma once

#ifndef ILOADINS_H
#define ILOADINS_H 1

///--- Instrument banks ---///

// BNK (bank)

typedef struct
{
  uint16_t capacity;
  uint16_t count;
  struct bnk_bank_item_t
  {
    bool available;
    char name[8+1];
    tADTRACK2_INS ins;
  } *items;
} bnk_bank_t;

bnk_bank_t *bnk_bank_new (uint16_t capacity, char **error);
void bnk_bank_free (bnk_bank_t *bnk_bank);
bnk_bank_t *load_bnk_bank (const String *fname, char **error);

int8_t bnk_file_loader_alt (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

// FIB (FM-Kingtracker Instrument Bank)

#define INSTRUMENT_DOS_NAME_MAX_FMK 12 // w/o terminating NUL
#define INSTRUMENT_NAME_MAX_FMK 27 // w/o terminating NUL

typedef struct
{
  uint16_t capacity;
  uint16_t count;
  struct fin_bank_item_t
  {
    bool available;
    char dos_name[INSTRUMENT_DOS_NAME_MAX_FMK+1];
    char name[INSTRUMENT_NAME_MAX_FMK+1];
    tADTRACK2_INS ins;
  } *items;
} fin_bank_t;

fin_bank_t *fin_bank_new (uint16_t capacity, char **error);
void fin_bank_free (fin_bank_t *fin_bank);
fin_bank_t *load_fin_bank (const String *fname, char **error);

int8_t fib_file_loader_alt (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

// IBK (Sound Blaster Instrument Bank)

#define SBI_BANK_CAPACITY 128

typedef struct
{
  uint8_t count;
  struct sbi_bank_item_t
  {
    bool available;
    char name[8+1];
    tADTRACK2_INS ins;
  } items[SBI_BANK_CAPACITY];
} sbi_bank_t;

sbi_bank_t *sbi_bank_new (char **error);
void sbi_bank_free (sbi_bank_t *sbi_bank);
sbi_bank_t *load_sbi_bank (const String *fname, char **error);

int8_t ibk_file_loader_alt (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

#endif // !DEFINED(ILOADINS_H)
