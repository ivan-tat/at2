// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Surprise! AdLib Tracker 1 and 2 song file format
  Supported file format versions: 1, 5, 6, 8, 9
  Filename extension: .sat .sa2
  All values are little-endian.

  File structure 1:
    `header_sat_t'
    `header_sat_v1_t'
    `pattern_sat_v1_t[header_sat_v1_t.num_patterns]'

  File structure 5, 6:
    `header_sat_t'
    `header_sat_v5_t'
    `pattern_sat_v5_t[header_sat_v5_t.num_patterns]'

  File structure 8:
    `header_sat_t'
    `header_sat_v5_t'
    `track_sat_v8_t[]' (the rest of file)

  File structure 9:
    `header_sat_t'
    `header_sat_v5_t'
    `channel_set' (2 bytes bit-field)
    `track_sat_v8_t[]' (the rest of file)

*****************************************************************************/

#pragma once

#ifndef FORMATS_SAT_H
#define FORMATS_SAT_H 1

#pragma pack(push, 1)

#define NOTE_MAX_SAT (12 * 8) // C-9
#define INSTRUMENTS_MAX_SAT 31
#define CHANNELS_MAX_SAT 9
#define PATTERN_LEN_SAT 64
#define PATTERNS_MAX_SAT 64
#define PATTERN_ORDER_LEN_SAT_V1 255  // file format version 1
#define PATTERN_ORDER_LEN_SAT_V5 128  // file format version 5, 6, 8, 9

#define ID_SAT MK_UINT32 ('S','A','d','T')

typedef struct {  // file header
  uint32_t id;  // ="SAdT"
  uint8_t version;
} header_sat_t; // common for all file format versions

typedef struct {  // instrument FM data
  uint8_t Feedback_FM;        // bits 3..0
  uint8_t AM_Vibrato_EG_modulator;
  uint8_t AM_Vibrato_EG_carrier;
  uint8_t Attack_Decay_modulator;
  uint8_t Attack_Decay_carrier;
  uint8_t Sustain_Release_modulator;
  uint8_t Sustain_Release_carrier;
  uint8_t WaveForm_modulator; // bits 1..0
  uint8_t WaveForm_carrier;   // bits 1..0
  uint8_t KSL_Volume_modulator;
  uint8_t KSL_Volume_carrier;
} ins_fm_data_sat_t;  // common for all file format versions

//get_ins_fm_data_sat()
//get_ins_data_sat()

#define INS_NAME_LEN_SAT 22

typedef uint8_t ins_names_sat_t[496];

//get_ins_name_sat()

/*** File format version 1 ***/

typedef struct {  // data header
  ins_fm_data_sat_t ins_fm_data[INSTRUMENTS_MAX_SAT];
  ins_names_sat_t ins_names;
  uint8_t pat_order[PATTERN_ORDER_LEN_SAT_V1];
  uint16_t num_patterns;
  uint8_t pat_order_len;
  uint8_t restart_pos;
  uint16_t calls_per_second;
  // * here comes pattern data for `num_patterns'
} header_sat_v1_t;  // file format version 1

//get_pat_order_sat()

// pattern event
#define NOTE_UNPACK_SAT(x)  ((x)-1)
#define NOTE_PACK_SAT(x)    ((x)+1)
#define INS_UNPACK_SAT(x)   ((x)-1)
#define INS_PACK_SAT(x)     ((x)+1)

typedef struct {  // pattern event
  uint8_t
    note,   // 0=empty, 1..NOTE_MAX_SAT+1=note
    ins,    // 0=empty, 1..INSTRUMENTS_MAX_SAT=instrument
    effect, // 0..15
    def1,   // 0..15
    def2;   // 0..15
} pat_event_sat_v1_t; // file format version 1

//get_pat_event_effect_sat()
//get_pat_event_sat_v1()

typedef pat_event_sat_v1_t  // pattern data
        pattern_sat_v1_t[PATTERN_LEN_SAT][CHANNELS_MAX_SAT];  // file format version 1

//load_patterns_sat_v1()

/*** File format version 5, 6 ***/

typedef struct {  // instrument data
  ins_fm_data_sat_t fm_data;
  uint8_t arpeggio_start, arpeggio_speed, current_pos, speed_count; // arpeggio (unused)
} ins_data_sat_v5_t;  // file format version 5, 6, 8, 9

typedef struct {  // arpeggio data
  uint8_t list[256], commands[256];
} arp_data_sat_t; // file format version 5, 6, 8, 9

typedef struct {  // data header
  ins_data_sat_v5_t ins_data[INSTRUMENTS_MAX_SAT];
  ins_names_sat_t ins_names;
  uint8_t pat_order[PATTERN_ORDER_LEN_SAT_V5];
  uint16_t num_patterns;
  uint8_t pat_order_len;
  uint8_t restart_pos;
  uint16_t calls_per_second;
  arp_data_sat_t arpeggio_data; // unused
  // * here comes pattern data for `num_patterns'
} header_sat_v5_t;  // file format version 5, 6

/*** File format version 8, 9 ***/

typedef uint8_t // track order
        track_order_sat_v8_t[PATTERNS_MAX_SAT][CHANNELS_MAX_SAT]; // file format version 8, 9
        // 0=empty, 1..255=track number

typedef struct {  // data header
  ins_data_sat_v5_t ins_data[INSTRUMENTS_MAX_SAT];
  ins_names_sat_t ins_names;
  uint8_t pat_order[PATTERN_ORDER_LEN_SAT_V5];
  uint16_t num_patterns;
  uint8_t pat_order_len;
  uint8_t restart_pos;
  uint16_t bpm;
  arp_data_sat_t arpeggio_data; // unused
  track_order_sat_v8_t track_order;
  // * for version 9 here comes a 2-byte `channel_set' bit-filed.
  // * here comes track data for `num_patterns'.
} header_sat_v8_t;  // file format version 8, 9

typedef uint8_t // pattern event
        pat_event_sat_v8_t[3];  // file format version 8, 9
        // nnnnnnni iiiieeee ppppPPPP
        // n: note
        // i: instrument
        // e: effect
        // p, P: effect parameters
        // (all as in `pat_event_sat_v1_t')

//get_pat_event_sat_v8()

typedef pat_event_sat_v8_t  // track data
        track_sat_v8_t[PATTERN_LEN_SAT];  // file format version 8, 9

//load_patterns_sat_v8()

//load_song_sat()

#pragma pack(pop)

#endif  // !defined(FORMATS_SAT_H)
