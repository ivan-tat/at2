// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  INS instrument file loader
  Supported file format versions: all
  Filename extension: .ins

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
int8_t load_instrument_ins (temp_instrument_t *dst,
                            const String *_fname,
                            UNUSED progress_callback_t *progress, char **error)
{
  int8_t result = -1;
  char *result_error = NULL;
  FILE *f = NULL;
  long fsize;
  ins_ins_t buffer;
  char fname[255+1];

  DBG_ENTER ("load_instrument_ins");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fseek (f, 0, SEEK_END) != 0) goto _err_fread;
  if ((fsize = ftell (f)) < 0) goto _err_fread;

  result = -2;

  if (fsize < (long)sizeof (buffer.data)) goto _err_format;
  if (fsize > (long)sizeof (buffer)) fsize = sizeof (buffer);

  result = -4;

  if (fseek (f, 0, SEEK_SET) != 0) goto _err_fread;
  if (fread (&buffer, fsize, 1, f) == 0) goto _err_fread;
  if (fsize < (long)sizeof (buffer))
    memset ((char *)&buffer + fsize, 0, sizeof (buffer) - fsize);

  dst->four_op = false;
  dst->use_macro = false;

  // instrument data
  memset (&dst->ins1.fm, 0, sizeof (dst->ins1.fm));
  switch (force_ins)
  {
    case 0:
      if (fsize == sizeof (buffer.data))
      {
        if (   (buffer.data.ins_fm_data_standard.WaveForm_modulator <= 3)
            || (buffer.data.ins_fm_data_standard.WaveForm_carrier <= 3)
            || (buffer.data.ins_fm_data_standard.Feedback_FM <= 15))
          get_ins_data_standard (&dst->ins1.fm, &buffer.data.ins_fm_data_standard);
        else
          get_ins_data_hsc (&dst->ins1.fm, &buffer.data.ins_data_hsc);
      }
      else
        get_ins_data_sat (&dst->ins1.fm, &buffer.data.ins_fm_data_sat);
      break;

    case 1: get_ins_data_hsc (&dst->ins1.fm, &buffer.data.ins_data_hsc); break;
    case 2: get_ins_data_sat (&dst->ins1.fm, &buffer.data.ins_fm_data_sat); break;
    case 3: get_ins_data_standard (&dst->ins1.fm, &buffer.data.ins_fm_data_standard); break;
    default: break;
  }

  // instrument name
  SetLength (dst->ins1.name, 0);
  get_ins_name_ins (&dst->ins1.name, &buffer.name);
  set_default_ins_name_if_needed (dst, _fname);

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (result && (error != NULL)) *error = result_error;

  DBG_LEAVE (); //EXIT //load_instrument_ins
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
