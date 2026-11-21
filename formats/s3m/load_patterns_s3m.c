// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static bool load_patterns_s3m (tFIXED_SONGDATA *song,
                               const int8_t *scale_factors,
                               const uint8_t *default_volumes,
                               const uint16_t *offsets, unsigned count,
                               FILE *f,
                               char **error)
{
  bool result = true;
  char *result_error = NULL;
  void *packed_data = NULL;
  size_t packed_size = 0;

  for (unsigned i = 0; i < count; i++)
    if ((offsets[i] != 0) && touch_pattern (song, i))
    {
      uint16_t packed_blen;
      tRAW_PATTERN_DATA *pat_data;
      mem_stream_t stream;
      uint8_t line;

      if (fseek (f, (long)offsets[i] * 16, SEEK_SET) != 0) goto _err_fread;
      if (fread (&packed_blen, sizeof (packed_blen), 1, f) == 0) goto _err_fread;
      packed_blen = uint16_LE (packed_blen);
      if (packed_blen == 0) continue;
      if (packed_blen < sizeof (packed_blen) + PATTERN_LEN_S3M) goto _err_format;
      packed_blen -= sizeof (packed_blen);

      if (packed_size < packed_blen)
      {
        if (packed_data != NULL)
        {
          void *p = realloc (packed_data, packed_blen);
          if (p == NULL) goto _err_malloc;
          packed_data = p;
        }
        else if ((packed_data = malloc (packed_blen)) == NULL) goto _err_malloc;

        packed_size = packed_blen;
      }
      if (fread (packed_data, packed_blen, 1, f) == 0) goto _err_fread;

      pat_data = get_pattern_data (song, i);
      set_mem_stream (&stream, packed_data, packed_blen);
      line = 0;
      do
      {
        uint8_t x;

        if (read_bytes (&x, sizeof (x), &stream)) goto _err_eod;

        if (x != 0)
        {
          pat_event_s3m_t ev;

          ev.chan = x & 0x1F; // 0..CHANNELS_MAX_S3M-1

          if (x & 0x20)
          {
            if (read_bytes (&ev.note, sizeof (ev.note), &stream)) goto _err_eod;
            if (read_bytes (&ev.ins, sizeof (ev.ins), &stream)) goto _err_eod;
          }
          else
          {
            ev.note = NOTE_EMPTY_S3M;
            ev.ins  = INS_EMPTY_S3M;
          }

          if (x & 0x40)
          {
            if (read_bytes (&ev.vol, sizeof (ev.vol), &stream)) goto _err_eod;
          }
          else
            ev.vol = VOL_EMPTY_S3M;

          if (x & 0x80)
          {
            if (read_bytes (&ev.cmd, sizeof (ev.cmd), &stream)) goto _err_eod;
            if (read_bytes (&ev.info, sizeof (ev.info), &stream)) goto _err_eod;
          }
          else
          {
            ev.cmd  = CMD_EMPTY_S3M;
            ev.info = 0;
          }

          if (adjust_tracks && (ev.chan >= song->nm_tracks) && (ev.chan < MELODIC_CHANNELS_MAX))
            song->nm_tracks = ev.chan + 1;
          if (ev.chan < song->nm_tracks)
            get_pat_event_s3m (&(*pat_data)[ev.chan][line], &ev, default_volumes);
        }
        else line++;
      } while (line != PATTERN_LEN_S3M);
    }

  fix_patterns_s3m (song, scale_factors, count);

  result = false;

_exit:
  if (packed_data != NULL) free (packed_data);
  if (result && (error != NULL)) *error = result_error;

  return result;

_err_malloc:
  result_error = "Memory allocation failed";
  goto _exit;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;

_err_format:
  result_error = "Unknown file format";
  goto _exit;

_err_eod:
  result_error = "Unexpected end of input data";
  goto _exit;
}
