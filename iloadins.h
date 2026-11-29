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

#define INSTRUMENT_NAME_MAX_BNK 9

typedef struct {
  bool available;
  char name[INSTRUMENT_NAME_MAX_BNK];
  tADTRACK2_INS ins;
} instrument_bank_record_bnk_t;

typedef struct {
  uint16_t capacity;
  uint16_t count;
  instrument_bank_record_bnk_t *list;
} instrument_bank_bnk_t;

instrument_bank_bnk_t *new_instrument_bank_bnk (uint16_t capacity, char **error);
void free_instrument_bank_bnk (instrument_bank_bnk_t *self);
int8_t load_instrument_bank_bnk (instrument_bank_bnk_t **dst, const String *fname, char **error);
int8_t load_instrument_from_bank_bnk (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

// FIB (FM-Kingtracker Instrument Bank)

#define INSTRUMENT_DOS_NAME_MAX_FMK 12 // w/o terminating NUL
#define INSTRUMENT_NAME_MAX_FMK 27 // w/o terminating NUL

typedef struct {
  bool available;
  char dos_name[INSTRUMENT_DOS_NAME_MAX_FMK+1];
  char name[INSTRUMENT_NAME_MAX_FMK+1];
  tADTRACK2_INS ins;
} instrument_bank_record_fib_t;

typedef struct {
  uint16_t capacity;
  uint16_t count;
  instrument_bank_record_fib_t *list;
} instrument_bank_fib_t;

instrument_bank_fib_t *new_instrument_bank_fib (uint16_t capacity, char **error);
void free_instrument_bank_fib (instrument_bank_fib_t *fin_bank);
int8_t load_instrument_bank_fib (instrument_bank_fib_t **dst, const String *fname, char **error);
int8_t load_instrument_from_bank_fib (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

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
