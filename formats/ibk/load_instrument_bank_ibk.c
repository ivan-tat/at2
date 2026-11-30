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
//   * `*dst' points to an allocated structure.
//   * `*error' is untouched.
// On error:
//   * Returns:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `*dst' is untouched.
//   * `*error' (if `error' is set) is set to error description.
int8_t load_instrument_bank_ibk (instrument_bank_ibk_t **dst, const String *fname, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  ins_bank_ibk_t *in = NULL;
  instrument_bank_ibk_t *out = NULL;

  DBG_ENTER ("load_instrument_bank_ibk");

  if ((result = load_ins_bank_ibk (&in, fname, &result_error)) != 0) goto _exit;

  result = -4;

  if ((out = get_instrument_bank_ibk (in, &result_error)) == NULL) goto _exit;

  free_ins_bank_ibk (in);
  in = NULL;

  if (out->count == 0) goto _err_empty;

  *dst = out;
  result = 0;

_exit:
  if (in != NULL) free_ins_bank_ibk (in);
  if (result)
  {
    if (out != NULL) free_instrument_bank_ibk (out);
    if (error != NULL) *error = result_error;
  }

  DBG_LEAVE (); //EXIT //load_instrument_bank_ibk
  return result;

_err_empty:
  result_error = "No instruments in file";
  goto _exit;
}
