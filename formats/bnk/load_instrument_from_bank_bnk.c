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
int8_t load_instrument_from_bank_bnk (temp_instrument_t *dst, const String *_fname, uint16_t idx, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  FILE *f = NULL;
  header_bnk_t header;
  ins_name_bnk_t name_rec;
  ins_data_bnk_t data_rec;
  char fname[255+1];

  DBG_ENTER ("load_instrument_from_bank_bnk");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fread (&header, sizeof (header), 1, f) == 0) goto _err_fread;

  result = -2;

  if (memcmp (header.id, id_bnk, sizeof (header.id)) != 0) goto _err_format;

  result = -3;

  if ((header.fver_major != 1) || (header.fver_minor != 0)) goto _err_version;

  result = -2;

  if (header.total_entries < header.entries_used) goto _err_header;

  result = -4;

  if ((idx == 0) || (idx > max (header.total_entries, MAX_TIMBRES))) goto _err_index;

  if (fseek (f, header.name_offset + sizeof (name_rec) * (idx - 1), SEEK_SET) != 0) goto _err_fread;
  if (fread (&name_rec, sizeof (name_rec), 1, f) == 0) goto _err_fread;

  if (fseek (f, header.data_offset + sizeof (data_rec) * name_rec.data_index, SEEK_SET) != 0) goto _err_fread;
  if (fread (&data_rec, sizeof (data_rec), 1, f) == 0) goto _err_fread;

  dst->four_op = false;
  dst->use_macro = false;

  // instrument data
  memset (&dst->ins1.fm, 0, sizeof (dst->ins1.fm));
  get_ins_data_bnk (&dst->ins1.fm, &data_rec);

  // instrument name
  SetLength (dst->ins1.name, 0);
  get_ins_name_bnk (&dst->ins1.name, &name_rec);
  set_default_ins_name_if_needed (dst, _fname);

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (result && (error != NULL)) *error = result_error;

  DBG_LEAVE (); //EXIT //load_instrument_from_bank_bnk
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

_err_version:
  result_error = "Unknown file format version";
  goto _exit;

_err_header:
  result_error = "Bad file header";
  goto _exit;

_err_index:
  result_error = "Bad index specified";
  goto _exit;
}
