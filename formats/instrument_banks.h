// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.h'

#pragma once

#ifndef FORMATS_INSTRUMENT_BANKS_H
#define FORMATS_INSTRUMENT_BANKS_H 1

#if !ADT2PLAY
int8_t save_instrument_bank_a2b (const String *_fname, tFIXED_SONGDATA *song, progress_callback_t *progress, char **error);
int8_t save_instrument_bank_a2w (const String *_fname, tFIXED_SONGDATA *song, progress_callback_t *progress, char **error);
#endif // !ADT2PLAY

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
void free_instrument_bank_fib (instrument_bank_fib_t *self);
int8_t load_instrument_bank_fib (instrument_bank_fib_t **dst, const String *fname, char **error);
int8_t load_instrument_from_bank_fib (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

// IBK (Sound Blaster Instrument Bank)

#define INSTRUMENT_NAME_MAX_IBK 9
#define INSTRUMENT_BANK_CAPACITY_IBK 128

typedef struct {
  bool available;
  char name[INSTRUMENT_NAME_MAX_IBK];
  tADTRACK2_INS ins;
} instrument_bank_record_ibk_t;

typedef struct {
  uint8_t count;
  instrument_bank_record_ibk_t list[INSTRUMENT_BANK_CAPACITY_IBK];
} instrument_bank_ibk_t;

instrument_bank_ibk_t *new_instrument_bank_ibk (char **error);
void free_instrument_bank_ibk (instrument_bank_ibk_t *self);
int8_t load_instrument_bank_ibk (instrument_bank_ibk_t **dst, const String *fname, char **error);
int8_t load_instrument_from_bank_ibk (temp_instrument_t *dst, const String *fname, uint16_t idx, char **error);

#endif // !defined(FORMATS_INSTRUMENT_BANKS_H)
