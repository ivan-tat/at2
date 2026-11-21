// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Scream Tracker 3.x song file loader
  Supported file format versions: 16
  Filename extension: .s3m

*****************************************************************************/

// In:
//   * `progress', `state' and `error' may be NULL.
//
// On success:
//   * Return value is 0.
//   * `state' and `error' are untouched.
// On error:
//   * Return value:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `state' (if set):
//     0: song is untouched.
//     1: song is cleared.
//     2: song is partly loaded.
//   * `error' (if set) is set to error description.
int8_t load_song_s3m (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error)
{
  tFIXED_SONGDATA *song = &songdata;
  int8_t result = -1;
  uint8_t result_state = 0;
  char *result_error = NULL;
  FILE *f = NULL;
  long fsize;
  header_s3m_t header;
  struct
  {
    var_header_s3m_t header;
    uint8_t ins_default_volumes[INSTRUMENTS_MAX_S3M];
    int8_t ins_scale_factors[INSTRUMENTS_MAX_S3M];  // transpositions
  } *data = NULL;
  uint8_t num_channels;
  bool chan_pan_avail;
  char fname[255+1];

  DBG_ENTER ("load_song_s3m");

  if (progress != NULL)
  {
    snprintf (progress->msg, sizeof (progress->msg), "Reading file...");
    progress->num_steps = 5;
    progress->value = 1;
    progress->update (progress, 0, -1);
  }

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  result = -2;

  // check file size
  if (fseek (f, 0, SEEK_END) != 0) goto _err_fread;
  if ((fsize = ftell (f)) < 0) goto _err_fread;
  if (fsize < (long)sizeof (header)) goto _err_format;
  if (fseek (f, 0, SEEK_SET) != 0) goto _err_fread;

  result = -1;

  if (fread (&header, sizeof (header), 1, f) == 0) goto _err_fread;

  result = -2;

  if (   (header.id != ID_SONG_S3M)
      || (header.byte1a != 0x1A)
      || (header.ftype != 16)) goto _err_format;

  result = -4;

  header.pat_order_len = uint16_LE (header.pat_order_len);
  header.num_instruments = uint16_LE (header.num_instruments);
  header.num_patterns = uint16_LE (header.num_patterns);
/*
  header.flags = uint16_LE (header.flags);
  header.tracker = uint16_LE (header.tracker);
  header.ffi = uint16_LE (header.ffi);
  header.special = uint16_LE (header.special);
*/

  if (   (header.pat_order_len > PATTERN_ORDER_LEN_S3M)
      || (header.num_instruments > INSTRUMENTS_MAX_S3M)
      || (header.num_patterns > PATTERNS_MAX_S3M)) goto _err_format;

  // find playable channels
  for (num_channels = MELODIC_CHANNELS_MAX; num_channels != 0; num_channels--)
    if (is_chan_used_s3m (header.chan_set[num_channels - 1])) break;
  if (num_channels == 0) goto _err_chan;

  // read variable header data
  if ((data = malloc (sizeof (*data))) == NULL) goto _err_malloc;
  if (fread (&data->header.pat_order, header.pat_order_len * sizeof (data->header.pat_order[0]), 1, f) == 0) goto _err_fread;
  if (fread (&data->header.ins_offsets, header.num_instruments * sizeof (data->header.ins_offsets[0]), 1, f) == 0) goto _err_fread;
  if (fread (&data->header.pat_offsets, header.num_patterns * sizeof (data->header.pat_offsets[0]), 1, f) == 0) goto _err_fread;
  if (header.def_pan != PAN_SET_S3M)
    memset (data->header.chan_pan, 0, sizeof (data->header.chan_pan));
  else
    if (fread (&data->header.chan_pan, sizeof (data->header.chan_pan), 1, f) == 0) goto _err_fread;
  for (uint16_t i = 0; i < header.num_instruments; i++) data->header.ins_offsets[i] = uint16_LE (data->header.ins_offsets[i]);
  for (uint16_t i = 0; i < header.num_patterns; i++) data->header.pat_offsets[i] = uint16_LE (data->header.pat_offsets[i]);
  if (progress != NULL) next_progress_step (progress);

  init_songdata (song);

#if !ADT2PLAY
  for (unsigned i = 0; i < num_channels; i++)
    if (!is_chan_active_s3m (header.chan_set[i]))
      channel_flag[i] = false;
#endif // !ADT2PLAY

  if (adjust_tracks)
    song->nm_tracks = max (num_channels, MELODIC_CHANNELS_MAX);

  song->patt_len = PATTERN_LEN_S3M;
  speed = header.speed != 0 ? header.speed : 1;
  tempo = header.tempo / 2.5f <= 255 ? header.tempo / 2.5f : 255;
  song->tempo = tempo;
  song->speed = speed;
  chan_pan_avail = is_chan_pan_avail_s3m (header.chan_set, data->header.chan_pan, num_channels);
  if (chan_pan_avail) song->common_flag |= 0x20;
  song->common_flag |= 0x80;
  apply_song_flags (song);
  if (chan_pan_avail) // must be after a call to `apply_song_flags()'
    get_chan_pan_s3m (song, header.chan_set, data->header.chan_pan, num_channels);

  get_title_s3m (song, &header.title);
  {
    String_t s = NameOnly (_fname);
    CopyString (songdata_title, (String *)&s, sizeof (songdata_title) - 1);
  }
  result_state = 1;
  if (progress != NULL) next_progress_step (progress);

  if (get_pat_order_s3m (song,
                         data->header.pat_order, max (header.pat_order_len, PATTERN_ORDER_LEN),
                         &result_error)) goto _exit;
  result_state = 2;
  if (progress != NULL) next_progress_step (progress);

  memset (data->ins_scale_factors, 0, sizeof (data->ins_scale_factors));
  memset (data->ins_default_volumes, 63, sizeof (data->ins_default_volumes));

  if (load_instruments_s3m (song,
                            data->ins_scale_factors,
                            data->ins_default_volumes,
                            data->header.ins_offsets, max (header.num_instruments, INSTRUMENTS_MAX),
                            f,
                            &result_error)) goto _exit;
  if (progress != NULL) next_progress_step (progress);

  if (load_patterns_s3m (song,
                         data->ins_scale_factors,
                         data->ins_default_volumes,
                         data->header.pat_offsets, max (header.num_patterns, PATTERNS_MAX),
                         f,
                         &result_error)) goto _exit;
  if (progress != NULL) next_progress_step (progress);

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (data != NULL) free (data);
  if (result < 0)
  {
    if (state != NULL) *state = result_state;
    if (error != NULL) *error = result_error;
  }

  DBG_LEAVE (); //EXIT //load_song_s3m
  return result;

_err_malloc:
  result_error = "Memory allocation failed";
  goto _exit;

_err_fopen:
  result_error = "Failed to open input file";
  goto _exit;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;

_err_format:
  result_error = "Unknown file format";
  goto _exit;

_err_chan:
  result_error = "No channels to play";
  goto _exit;
}
