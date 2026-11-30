// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// In:
//   * `error' may be NULL.
//
// On success:
//   * Returns 0.
//   * `*dst' points to a loaded instrument bank, `*dst->count'=0 (undefined).
//   * `*error' is untouched.
// On error:
//   * Returns:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `*dst' is untouched.
//   * `*error' (if `error' is set) is set to error description.
static int8_t load_ins_bank_fib (ins_bank_fib_t **dst, const String *_fname, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  ins_bank_fib_t *self = NULL;
  FILE *f = NULL;
  header_fib_t header;
  uint32_t id;
  uint_least16_t capacity;
  size_t ins_size;
  char fname[255+1];

  DBG_ENTER ("load_ins_bank_fib");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fread (&header, sizeof (header), 1, f) == 0) goto _err_fread;

  result = -2;

  if (header.id != ID_FIB) goto _err_format;
  if (header.count == 0) goto _err_empty;
  header.count = uint16_LE (header.count);
  if (fseek (f, sizeof (header) + sizeof (self->list[0]) * header.count, SEEK_SET) != 0) goto _err_fread;
  if (fread (&id, sizeof (id), 1, f) == 0) goto _err_fread;
  if (id != ID_FIB) goto _err_format;

  result = -4;

  if (fseek (f, sizeof (header), SEEK_SET) != 0) goto _err_fread;

  capacity = header.count <= MAX_TIMBRES ? header.count : MAX_TIMBRES;
  if ((self = new_ins_bank_fib (capacity, error)) == NULL) goto _exit;

  ins_size = sizeof (self->list[0]) * capacity;
  if (fread (self->list, ins_size, 1, f) == 0) goto _err_fread;

  // we do not update `self->count' because it's expensive

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (!result) *dst = self;
  else
  {
    if (self != NULL) free_ins_bank_fib (self);
    if (error != NULL) *error = result_error;
  }

  DBG_LEAVE (); //EXIT //load_ins_bank_fib
  return result;

_err_fopen:
  result_error = "Failed to open input file";
  goto _exit;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;

_err_format:
  result_error = "Unknown file format";
  goto _exit;

_err_empty:
  result_error = "No instruments in file";
  goto _exit;
}
