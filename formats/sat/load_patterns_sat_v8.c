// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

#define GET_PATTERN_SAT                                                      \
  pat_avail = touch_pattern (song, pat);                                     \
  pat_data = pat_avail ? get_pattern_data (song, pat) : NULL;

#define NEXT_PATTERN_SAT                                                     \
  if (chan == CHANNELS_MAX_SAT)                                              \
  {                                                                          \
    chan = 0;                                                                \
    if (++pat < num_patterns)                                                \
    {                                                                        \
      GET_PATTERN_SAT                                                        \
    }                                                                        \
  }

static bool load_patterns_sat_v8 (tFIXED_SONGDATA *song,
                                  unsigned num_patterns,
                                  unsigned num_tracks, track_order_sat_v8_t *track_order,
                                  FILE *f,
                                  char **error)
{
  bool result = true;
  char *result_error = NULL;
  track_sat_v8_t *tracks = NULL;
  size_t size = sizeof (track_sat_v8_t) * num_tracks;
  unsigned pat, chan;
  bool pat_avail;
  tRAW_PATTERN_DATA *pat_data;

  if ((tracks = malloc (size)) == NULL) goto _err_malloc;
  if (fread (tracks, size, 1, f) == 0) goto _err_fread;

  pat = 0;
  chan = 0;
  GET_PATTERN_SAT
  do
  {
    // skip empty patterns
    while (   (pat < num_patterns)
           && ((*track_order)[pat][chan] == 0))
    {
      chan++;
      NEXT_PATTERN_SAT
    }

    if (pat < num_patterns)
    {
      if (pat_avail)
      {
        unsigned track = (*track_order)[pat][chan] - 1;

        if (track < num_tracks) // store track
          for (unsigned line = 0; line < PATTERN_LEN_SAT; line++)
            get_pat_event_sat_v8 (&(*pat_data)[chan][line], &(tracks[track][line]));

        chan++;
      }
      else chan = CHANNELS_MAX_SAT; // skip whole pattern

      NEXT_PATTERN_SAT
    }
  } while (pat < num_patterns);

  result = false;

_exit:
  if (tracks != NULL) free (tracks);
  if (result && (error != NULL)) *error = result_error;

  return result;

_err_malloc:
  result_error = "Memory allocation failed";
  goto _exit;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;
}

#undef GET_PATTERN_SAT
#undef NEXT_PATTERN_SAT
