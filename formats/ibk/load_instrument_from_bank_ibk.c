// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// In:
//   `idx': 1..INSTRUMENT_BANK_CAPACITY_IBK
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
int8_t load_instrument_from_bank_ibk (temp_instrument_t *dst, const String *_fname, uint16_t idx, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  FILE *f = NULL;
  long fsize;
  uint32_t id;
  ins_data_ibk_t data_rec;
  ins_name_ibk_t name_rec;
  char fname[255+1];

  DBG_ENTER ("load_instrument_from_bank_ibk");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;
  if (fseek (f, 0, SEEK_END) != 0) goto _err_fread;
  if ((fsize = ftell (f)) < 0) goto _err_fread;

  result = -2;

  if (fsize < (long)sizeof (id)) goto _err_format;

  result = -4;

  if (fseek (f, 0, SEEK_SET) != 0) goto _err_fread;
  if (fread (&id, sizeof (id), 1, f) == 0) goto _err_fread;

  result = -2;

  if (id != ID_IBK) goto _err_format;

  result = -4;

  if (fseek (f, sizeof (id) + sizeof (data_rec) * (idx - 1), SEEK_SET) != 0) goto _err_fread;
  if (fread (&data_rec, sizeof (data_rec), 1, f) == 0) goto _err_fread;

  if (fseek (f, sizeof (id) + sizeof (data_rec) * INSTRUMENT_BANK_CAPACITY_IBK
                            + sizeof (name_rec) * (idx - 1), SEEK_SET) != 0) goto _err_fread;
  if (fread (name_rec, sizeof (name_rec), 1, f) == 0) goto _err_fread;

  dst->four_op = false;
  dst->use_macro = false;

  // instrument data
  memset (&dst->ins1.fm, 0, sizeof (dst->ins1.fm));
  get_ins_data_standard (&dst->ins1.fm, &data_rec.fm_data);

  // instrument name
  SetLength (dst->ins1.name, 0);
  get_ins_name_ibk (&dst->ins1.name, &name_rec);
  set_default_ins_name_if_needed (dst, _fname);

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (result && (error != NULL)) *error = result_error;

  DBG_LEAVE (); //EXIT //load_instrument_from_bank_ibk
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
