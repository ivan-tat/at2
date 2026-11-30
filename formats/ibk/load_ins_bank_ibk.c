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
//   * `*dst' points to a loaded instrument bank.
//   * `*error' is untouched.
// On error:
//   * Returns:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `*dst' is untouched.
//   * `*error' (if `error' is set) is set to error description.
static int8_t load_ins_bank_ibk (ins_bank_ibk_t **dst, const String *_fname, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  ins_bank_ibk_t *self = NULL;
  FILE *f = NULL;
  uint32_t id;
  char fname[255+1];

  DBG_ENTER ("load_ins_bank_ibk");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fread (&id, sizeof (id), 1, f) == 0) goto _err_fread;

  result = -2;

  if (id != ID_IBK) goto _err_format;

  result = -4;

  if ((self = new_ins_bank_ibk (&result_error)) == NULL) goto _exit;

  if (fread (self, sizeof (*self), 1, f) == 0) goto _err_fread;

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (!result) *dst = self;
  else
  {
    if (self != NULL) free_ins_bank_ibk (self);
    if (error != NULL) *error = result_error;
  }

  DBG_LEAVE (); //EXIT //load_ins_bank_ibk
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
}
