// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Surprise! AdLib Tracker 1 and 2 song file loader
  Supported file format versions: 1, 5, 6, 8, 9
  Filename extension: .sat .sa2

*****************************************************************************/

// In:
//   * `progress', `state' and `error' may be NULL.
//
// On success:
//   * Return value:
//     0: `version' in 0..7.
//     1: `version' >= 8 (Surprise! AdLib Tracker 2.0).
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
int8_t load_song_sat (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error)
{
  tFIXED_SONGDATA *song = &songdata;
  int8_t result = -1;
  uint8_t result_state = 0;
  char *result_error = NULL;
  FILE *f = NULL;
  header_sat_t header;
  union
  {
    void *data;
    header_sat_v1_t *v1;
    header_sat_v5_t *v5;
    header_sat_v8_t *v8;
  } song_header = { .data = NULL };
  uint16_t channels_set;  // active channels (bit-field)
  unsigned note_inc;
  uint16_t num_patterns, num_tracks;
  char fname[255+1];

  DBG_ENTER ("load_song_sat");

  if (progress != NULL)
  {
    snprintf (progress->msg, sizeof (progress->msg), "Reading file...");
    progress->num_steps = 4;
    progress->value = 1;
    progress->update (progress, 0, -1);
  }

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fread (&header, sizeof (header), 1, f) == 0) goto _err_fread;

  result = -2;

  if (header.id != ID_SAT) goto _err_format;

  result = -4;

  switch (header.version)
  {
    case 1:
      if ((song_header.v1 = malloc (sizeof (*song_header.v1))) == NULL) goto _err_malloc;
      if (fread (song_header.v1, sizeof (*song_header.v1), 1, f) == 0) goto _err_fread;
      song_header.v1->num_patterns = uint16_LE (song_header.v1->num_patterns);
      song_header.v1->calls_per_second = uint16_LE (song_header.v1->calls_per_second);
      if (song_header.v1->num_patterns > PATTERNS_MAX_SAT) goto _err_format;
      num_patterns = song_header.v1->num_patterns;
      num_tracks = 0; // not used
      note_inc = 12 * 2;
      break;

    case 5:
    case 6:
      if ((song_header.v5 = malloc (sizeof (*song_header.v5))) == NULL) goto _err_malloc;
      if (fread (song_header.v5, sizeof (*song_header.v5), 1, f) == 0) goto _err_fread;
      song_header.v5->num_patterns = uint16_LE (song_header.v5->num_patterns);
      song_header.v5->calls_per_second = uint16_LE (song_header.v5->calls_per_second);
      if (   (song_header.v5->num_patterns > PATTERNS_MAX_SAT)
          || (song_header.v5->pat_order_len > PATTERN_ORDER_LEN_SAT_V5)) goto _err_format;
      num_patterns = song_header.v5->num_patterns;
      num_tracks = 0; // not used
      note_inc = header.version == 5 ? 12 : 0;
      break;

    case 8:
    case 9:
      if ((song_header.v8 = malloc (sizeof (*song_header.v8))) == NULL) goto _err_malloc;
      if (fread (song_header.v8, sizeof (*song_header.v8), 1, f) == 0) goto _err_fread;
      song_header.v8->num_patterns = uint16_LE (song_header.v8->num_patterns);
      song_header.v8->bpm = uint16_LE (song_header.v8->bpm);
      if (   (song_header.v8->num_patterns > PATTERNS_MAX_SAT)
          || (song_header.v8->pat_order_len > PATTERN_ORDER_LEN_SAT_V5)) goto _err_format;
      if (header.version == 9)
      {
        if (fread (&channels_set, sizeof (channels_set), 1, f) == 0) goto _err_fread;
        channels_set = uint16_LE (channels_set);
      }
      num_patterns = song_header.v8->num_patterns;
      num_tracks = CHANNELS_MAX_SAT * num_patterns;
      note_inc = 0; // not used
      break;

    default:
      result = -3;
      goto _err_version;
  }

  // calculate actual number of patterns or tracks
  {
    long size, pos;
    size_t count;

    if ((pos = ftell (f)) < 0) goto _err_fread;
    if (fseek (f, 0, SEEK_END)) goto _err_fread;
    if ((size = ftell (f)) < 0) goto _err_fread;
    if ((pos != size) && (fseek (f, pos, SEEK_SET) != 0)) goto _err_fread;
    size -= pos;
    switch (header.version)
    {
      case 1:
      case 5:
      case 6:
        count = size / sizeof (pattern_sat_v1_t);
        if (num_patterns > count) num_patterns = count;
        break;

      case 8:
      case 9:
        count = size / sizeof (track_sat_v8_t);
        if (num_tracks > count) num_tracks = count;
        break;

      default: break;
    }
  }

  init_songdata (song);
  if (adjust_tracks || (song->nm_tracks < CHANNELS_MAX_SAT)) song->nm_tracks = CHANNELS_MAX_SAT;
  song->patt_len = PATTERN_LEN_SAT;
  switch (header.version)
  {
    case 1:
      tempo = song_header.v1->calls_per_second <= 255 ? song_header.v1->calls_per_second : 255;
      break;

    case 5:
    case 6:
      tempo = song_header.v5->calls_per_second <= 255 ? song_header.v5->calls_per_second : 255;
      break;

    case 8:
    case 9:
      {
        uint_least16_t new_tempo = song_header.v8->bpm / 2.5f;
        tempo = new_tempo <= 255 ? new_tempo : 255;
      }
      break;

    default: break;
  }
  speed = 6;
  song->tempo = tempo;
  song->speed = speed;
  song->common_flag |= 0x08 | 0x10;
  apply_song_flags (song);
  for (unsigned chan = 0; chan < CHANNELS_MAX; chan++)
    song->lock_flags[chan] |= 0x04 | 0x08; // must be after a call to `apply_song_flags()'
  {
    String_t s = NameOnly (_fname);
    CopyString (songdata_title, (String *)&s, sizeof (songdata_title) - 1);
  }
  result_state = 1;
  if (progress != NULL) next_progress_step (progress);

  // import instruments
  for (unsigned i = 0; i < INSTRUMENTS_MAX_SAT; i++)
    switch (header.version)
    {
      case 1:
        get_ins_data_sat (&song->instr_data[i], &song_header.v1->ins_fm_data[i]);
        get_ins_name_sat (&song->instr_names[i], &song_header.v1->ins_names, i);
        break;

      case 5:
      case 6:
        get_ins_data_sat (&song->instr_data[i], &song_header.v5->ins_data[i].fm_data);
        get_ins_name_sat (&song->instr_names[i], &song_header.v5->ins_names, i);
        break;

      case 8:
      case 9:
        get_ins_data_sat (&song->instr_data[i], &song_header.v8->ins_data[i].fm_data);
        get_ins_name_sat (&song->instr_names[i], &song_header.v8->ins_names, i);
        break;

      default: break;
    }
  result_state = 2;
  if (progress != NULL) next_progress_step (progress);

  // import patterns order
  switch (header.version)
  {
    case 1:
      get_pat_order_sat (song, song_header.v1->pat_order, song_header.v1->pat_order_len, song_header.v1->restart_pos);
      free (song_header.data);
      song_header.data = NULL;
      break;

    case 5:
    case 6:
      get_pat_order_sat (song, song_header.v5->pat_order, song_header.v5->pat_order_len, song_header.v5->restart_pos);
      free (song_header.data);
      song_header.data = NULL;
      break;

    case 8:
    case 9:
      get_pat_order_sat (song, song_header.v8->pat_order, song_header.v8->pat_order_len, song_header.v8->restart_pos);
      break;

    default: break;
  }
  if (progress != NULL) next_progress_step (progress);

  // import patterns
  if (num_patterns != 0)
    switch (header.version)
    {
      case 1:
      case 5:
      case 6:
        if (load_patterns_sat_v1 (song,
                                  num_patterns,
                                  note_inc,
                                  f,
                                  &result_error)) goto _exit;
        break;

      case 8:
      case 9:
        if (load_patterns_sat_v8 (song,
                                  num_patterns,
                                  num_tracks, &song_header.v8->track_order,
                                  f,
                                  &result_error)) goto _exit;
        break;

      default: break;
    }
  if (progress != NULL) next_progress_step (progress);

  result = header.version <= 7 ? 0 : 1;

_exit:
  if (f != NULL) fclose (f);
  if (song_header.data != NULL) free (song_header.data);
  if (result < 0)
  {
    if (state != NULL) *state = result_state;
    if (error != NULL) *error = result_error;
  }

  DBG_LEAVE (); //EXIT //load_song_sat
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

_err_version:
  result_error = "Unsupported file format version";
  goto _exit;
}
