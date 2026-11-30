// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// In:
//   `idx': 1..MAX_TIMBRES
//   * `error' may be NULL.
//
// On success:
//   * Returns 0.
//   * `dst' points to a loaded instrument.
//   * `*error' is untouched.
// On error:
//   * Returns:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `*dst' is untouched.
//   * `*error' (if `error' is set) is set to error description.
int8_t load_instrument_from_bank_fib (temp_instrument_t *dst, const String *_fname, uint16_t idx, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  FILE *f = NULL;
  header_fib_t header;
  ins_fmk_t data;
  uint32_t id;
  char fname[255+1];

  DBG_ENTER ("load_instrument_from_bank_fib");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;
  if (fread (&header, sizeof (header), 1, f) == 0) goto _err_fread;

  result = -2;

  if (header.id != ID_FIB) goto _err_format;
  if (fseek (f, sizeof (header) + sizeof (ins_fmk_t) * header.count, SEEK_SET) != 0) goto _err_fread;
  if (fread (&id, sizeof (id), 1, f) == 0) goto _err_fread;
  if (id != ID_FIB) goto _err_format;

  result = -4;

  if (fseek (f, sizeof (header) + sizeof (ins_fmk_t) * (idx - 1), SEEK_SET) != 0) goto _err_fread;
  if (fread (&data, sizeof (data), 1, f) == 0) goto _err_fread;

  dst->four_op = false;
  dst->use_macro = false;

  // instrument data
  memset (&dst->ins1.fm, 0, sizeof (dst->ins1.fm));
  get_ins_data_fmk (&dst->ins1.fm, &data.fm_data);

  // instrument name
  SetLength (dst->ins1.name, 0);
  get_ins_name_fmk (&dst->ins1.name, &data.name, &data.dos_name);
  set_default_ins_name_if_needed (dst, _fname);

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (result && (error != NULL)) *error = result_error;

  DBG_LEAVE (); //EXIT //load_instrument_from_bank_fib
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
