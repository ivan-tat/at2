// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// experimental method to fix up note fine-tuning

static const float _factor_s3m[OCTAVES_MAX_S3M] =
{ // powf (2, octave-3)
  1.0f / 8.0f,  // -3
  1.0f / 4.0f,  // -2
  1.0f / 2.0f,  // -1
  1.0f,         // 0
  2.0f,         // +1
  4.0f,         // +2
  8.0f,         // +3
  16.0f         // +4
};

static const uint16_t _freq_s3m[12+1] =
{
  33453 / 4,  // C-2 = (8363*4+1)/4
  35441 / 4,  // C#2
  37679 / 4,  // D-2
  39772 / 4,  // D#2
  42441 / 4,  // E-2
  44744 / 4,  // F-2
  47727 / 4,  // F#2
  50416 / 4,  // G-2
  53426 / 4,  // G#2
  56370 / 4,  // A-2
  59658 / 4,  // A#2
  63354 / 4,  // B-2
  33453 / 2   // C-3 = (8363*4+1)/2
};

static const uint16_t _fm_freq_s3m[12+1] = // almost the same as in `nFreq()'
{
  0x156,  // C = FreqStart
  0x16B,  // C#
  0x181,  // D
  0x198,  // D#
  0x1B0,  // E
  0x1CA,  // F
  0x1E5,  // F#
  0x202,  // G
  0x220,  // G#
  0x241,  // A (~440 Hz at chip's sampling frequency ~49716 Hz)
  0x263,  // A#
  0x287,  // B
  0x2AE   // C = (FreqStart+1)*2 = FreqEnd
};

static int8_t find_scale_factor_s3m (int32_t freq, int8_t *fine_tune)
{
  for (int8_t octave = 0; octave < OCTAVES_MAX_S3M; octave++)
    for (int8_t i = 0; i < 12; i++)
    {
      float factor = _factor_s3m[octave];
      int_least32_t a = freq - (int_least32_t)((double)_freq_s3m[i] * factor);
      int_least32_t b = (int_least32_t)((double)_freq_s3m[i + 1] * factor) - freq;

      if ((a >= 0) && (b >= 0))
      {
        if (a < b)
        {
          *fine_tune = (int8_t)((double)  (_fm_freq_s3m[i + 1] - _fm_freq_s3m[i])
                                        / (_freq_s3m[i + 1]    - _freq_s3m[i]) * a);
          return 12 * (octave - 3) + i;
        }
        else
        {
          *fine_tune = (int8_t)((double)  (_fm_freq_s3m[i + 1] - _fm_freq_s3m[i])
                                        / (_freq_s3m[i + 1]    - _freq_s3m[i]) * (-b));
          return 12 * (octave - 3) + i + 1;
        }
      }
    }

  *fine_tune = 0;
  return -127;
}

static bool load_instruments_s3m (tFIXED_SONGDATA *song,
                                  int8_t *scale_factors,
                                  uint8_t *default_volumes,
                                  const uint16_t *offsets, unsigned count,
                                  FILE *f,
                                  char **error)
{
  bool result = true;
  char *result_error = NULL;

  for (unsigned i = 0; i < count; i++)
    if (offsets[i] != 0)
    {
      ins_adlib_s3m_t data;

      if (fseek (f, (long)offsets[i] * 16, SEEK_SET) != 0) goto _err_fread;
      if (fread (&data, sizeof (data), 1, f) == 0) goto _err_fread;
      data.freq = uint16_LE (data.freq);

      if ((data.id == ID_INS_ADLIB_S3M) && (data.type >= 2) && (data.type <= 7))
      {
        default_volumes[i] = data.default_volume;
        get_ins_data_s3m (&song->instr_data[i], &data.fm_data);
        if ((data.freq != 0) && (data.freq != 8363))
          scale_factors[i] = find_scale_factor_s3m (data.freq, &song->instr_data[i].fine_tune);
      }
      else if (data.id == ID_INS_SAMPLE_S3M)
        default_volumes[i] = data.default_volume;
      else if (data.id != 0)
      {
        result = -3;
        goto _err_format;
      }

      get_ins_name_s3m (&song->instr_names[i], &data.title, &data.dosname);
    }

  result = false;

_exit:
  if (result && (error != NULL)) *error = result_error;

  return result;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;

_err_format:
  result_error = "Unknown file format";
  goto _exit;
}
