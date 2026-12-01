// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.h'

#pragma once

#ifndef FORMATS_SONGS_H
#define FORMATS_SONGS_H 1

/*
  Song description (use `free()' to free):

  struct song_desc_s {
    size_t count; // number of lines (0..inf)
    fast_str_t lines[.count];
  };
*/

int8_t load_song_a2m (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_a2t (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_amd (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_cff (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_dfm (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_fmk (const String *_fname, void **desc, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_hsc (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_mtk (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_rad (const String *_fname, void **desc, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_s3m (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);
int8_t load_song_sat (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);

#if !ADT2PLAY
int8_t save_song_a2m (const String *_fname, tFIXED_SONGDATA *song, progress_callback_t *progress, char **error);
int8_t save_song_a2t (const String *_fname, tFIXED_SONGDATA *song, progress_callback_t *progress, char **error);
#endif // !ADT2PLAY

#endif // !DEFINED(FORMATS_SONGS_H)
