// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Sound Blaster Instrument file loader
  Supported file format versions: all
  Filename extension: .sbi

*****************************************************************************/

// In:
//   * `progress' and `error' may be NULL.
//
// On success:
//   * Return value is 0.
//   * `error' is untouched.
// On error:
//   * Return value:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `error' (if set) is set to error description.
int8_t load_instrument_sbi (temp_instrument_t *dst,
                            const String *_fname,
                            UNUSED progress_callback_t *progress, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  FILE *f = NULL;
  long fsize;
  ins_sbi_t buffer;
  char fname[255+1];

  DBG_ENTER ("load_instrument_sbi");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fseek (f, 0, SEEK_END) != 0) goto _err_fread;
  if ((fsize = ftell (f)) < 0) goto _err_fread;

  result = -2;

  if (fsize < (long)sizeof (buffer)) goto _err_format;
  if (fseek (f, 0, SEEK_SET) != 0) goto _err_fread;
  if (fread (&buffer, sizeof (buffer), 1, f) == 0) goto _err_fread;
  if (buffer.id != ID_SBI) goto _err_format;

  result = -4;

  dst->four_op = false;
  dst->use_macro = false;

  // instrument data
  memset (&dst->ins1.fm, 0, sizeof (dst->ins1.fm));
  get_ins_data_standard (&dst->ins1.fm, &buffer.fm_data);

  // instrument name
  SetLength (dst->ins1.name, 0);
  get_ins_name_sbi (&dst->ins1.name, &buffer.name);
  set_default_ins_name_if_needed (dst, _fname);

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (result && (error != NULL)) *error = result_error;

  DBG_LEAVE (); //EXIT //load_instrument_sbi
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
