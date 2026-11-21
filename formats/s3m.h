// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Scream Tracker 3.x song file loader
  Supported file format versions: 16
  Filename extension: .s3m
  All values are little-endian.

  File structure:
    `header_s3m_t'
    optional data follows (variable size):
      pattern order
      instruments offsets
      patterns offsets
      channels panning
      instruments
      patterns (packed)

*****************************************************************************/

#pragma once

#ifndef FORMATS_S3M_H
#define FORMATS_S3M_H 1

#pragma pack(push, 1)

#define OCTAVES_MAX_S3M 8
#define INSTRUMENTS_MAX_S3M 99
#define CHANNELS_MAX_S3M 32
#define PATTERN_LEN_S3M 64
#define PATTERNS_MAX_S3M 100
#define PATTERN_ORDER_LEN_S3M 255

#define PAN_SET_S3M 252

#define TITLE_MAX_S3M 28

typedef char title_s3m_t[TITLE_MAX_S3M];  // ASCIIZ

//get_title_s3m()

// channels set
#define CHAN_TYPE_MASK_S3M  0x7F
#define CHAN_MUTED_S3M      0x80
#define CHAN_UNUSED_S3M     0xFF
#define is_chan_used_s3m(x)   ((x) != CHAN_UNUSED_S3M)
#define is_chan_active_s3m(x) (((x) & CHAN_MUTED_S3M) == 0)

#define ID_SONG_S3M (MK_UINT32 ('S','C','R','M'))

typedef struct {
  title_s3m_t title;
  uint8_t byte1a;   // =0x1A
  uint8_t ftype;    // File type: 16=ST 3.x module
  uint8_t unused1[2];
  uint16_t pat_order_len;  // should be even
  uint16_t num_instruments;
  uint16_t num_patterns;
  uint16_t flags;   // * bit 0: ST 2.x vibrato (not supported in ST 3.01)
                    // * bit 1: ST 2.x tempo (not supported in ST 3.01)
                    // * bit 2: Amiga slides (not supported in ST 3.01)
                    // * bit 3: Zero volume optimizations
                    //          Automatically turn off looping notes whose volume is zero for >2 note rows.
                    // * bit 4: Amiga limits
                    //          Disallow any notes that go beyond the Amiga hardware limits (like Amiga does).
                    //          This means that sliding up stops at B#5 etc.
                    //
                    // * bit 5: Enable SB filter/sfx (not supported in ST 3.01)
                    // * bit 6: ST 3.00 volume slides
                    //          Normally volume slide is not performed on first frame of each row (this is according to Amiga playing).
                    //          If this is set, volume slide is performed ALSO on the first row.
                    //          This is set by default if song was saved with ST 3.0.
                    // * bit 7: Special custom data in file
  uint16_t tracker; // Created with tracker / version: bits 15..12=tracker (1=ST), bits 11..0=version
                    // * 0x1300=ST 3.00 (volume slides on EVERY frame)
                    // * 0x1301=ST 3.01
                    // * 0x1303=ST 3.03
                    // * 0x1320=ST 3.20
  uint16_t ffi;     // File format information:
                    // * 1=signed samples (VERY OLD)
                    // * 2=unsigned samples
  uint32_t id;      // ="SCRM"
  uint8_t global_volume;
  uint8_t speed;    // Initial speed (command `A')
  uint8_t tempo;    // Initial tempo (command `T')
  uint8_t master_volume;  // bit 7: 0=mono, 1=stereo, bits 6..0: master volume
  uint8_t ultra_click;    // UltraSound click removal
  uint8_t def_pan;  // =252 if default channel pan positions are present in the end of the header.
                    // Do not try to load channel pan settings otherwise.
  uint8_t unused2[8];
  uint16_t special; // offset to special data (unused)
  uint8_t chan_set[CHANNELS_MAX_S3M]; // 0xFF = unused, or:
                    // bit 7:     0=active, 1=muted
                    // bits 6..0: type
                    // * 0..7  =left 8 sample channels
                    // * 8..15 =right 8 sample channels
                    // * 16..29=14 Adlib channels (9 melodic + 5 percussive)
} header_s3m_t;

// pattern order
#define PATTERN_ORDER_SKIP_S3M 0xFE
#define PATTERN_ORDER_STOP_S3M 0xFF

//get_pat_order_s3m()

// channel pan positions
#define CHAN_PAN_SET_S3M  0x20  // bit 5: 0=use default (3=left, 7=center, 12=right), 1=use bits 3..0
#define CHAN_PAN_MASK_S3M 0x0F  // bits 3..0: pan position (0=left..15=right)

//is_chan_pan_avail_s3m()
//get_chan_pan_s3m()

typedef struct {  // variable header data
  uint8_t pat_order[PATTERN_ORDER_LEN_S3M];
  uint16_t ins_offsets[INSTRUMENTS_MAX_S3M];  // para pointers (x16) to instruments
  uint16_t pat_offsets[PATTERNS_MAX_S3M];     // para pointers (x16) to patterns
  uint8_t chan_pan[CHANNELS_MAX_S3M];
} var_header_s3m_t;

#define INS_TITLE_MAX_S3M 28

typedef char ins_title_s3m_t[INS_TITLE_MAX_S3M];  // ASCIIZ

#define INS_DOSNAME_MAX_S3M 12

typedef char ins_dosname_s3m_t[INS_DOSNAME_MAX_S3M];  // 8.3 ASCIIZ but may not be NUL-terminated

//get_ins_name_s3m()

typedef struct {
  uint8_t AM_Vibrato_EG_modulator;
  uint8_t AM_Vibrato_EG_carrier;
  uint8_t KSL_Volume_modulator;
  uint8_t KSL_Volume_carrier;
  uint8_t Attack_Decay_modulator;
  uint8_t Attack_Decay_carrier;
  uint8_t Sustain_Release_modulator;
  uint8_t Sustain_Release_carrier;
  uint8_t WaveForm_modulator; // bits 1..0
  uint8_t WaveForm_carrier;   // bits 1..0
  uint8_t Feedback_FM;        // bits 3..0
} ins_fm_data_s3m_t;

//get_ins_fm_data()

#define ID_INS_ADLIB_S3M  (MK_UINT32 ('S','C','R','I'))
#define ID_INS_SAMPLE_S3M (MK_UINT32 ('S','C','R','S'))

typedef struct {
  uint8_t type;     // Adlib: 2=melody, 3=bass drum, 4=snare drum, 5=tom-tom, 6=top cymbal, 7=hi-hat
  ins_dosname_s3m_t dosname;
  uint8_t unused1[3];
  ins_fm_data_s3m_t fm_data;
  uint8_t unused2;
  uint8_t default_volume; // 0..64
  uint8_t unused3[3];
  uint16_t freq;    // Middle C frequency (Hertz). ST 3.x uses only lower 16 bits.
                    // Actually this is a modifier since there is no clear frequency for Adlib instruments.
                    // It scales the note frequency sent to Adlib.
  uint16_t freq_hi; // unused
  uint8_t unused4[12];
  ins_title_s3m_t title;
  uint32_t id;      // ="SCRI" or "SCRS"
} ins_adlib_s3m_t;

//get_ins_data()

//load_instruments_s3m()

// pattern event
#define IS_NOTE_S3M(x)     ((((x) >> 4) <= 7) && (((x) & 0x0F) <= 11))
#define NOTE_UNPACK_S3M(x) (((x) >> 4) * 12 + ((x) & 0x0F))
#define NOTE_OFF_S3M       0xFE
#define NOTE_EMPTY_S3M     0xFF
#define INS_EMPTY_S3M      0
#define INS_UNPACK_S3M(x)  ((x)-1)
#define VOL_EMPTY_S3M      0xFF
#define VOL_UNPACK_S3M(x)  (x)
#define CMD_EMPTY_S3M      0

typedef struct {
  uint8_t
    chan, // 0..CHANNELS_MAX_S3M-1
    note,
    ins,
    vol,
    cmd,
    info;
} pat_event_s3m_t;

//get_pat_event_s3m()
//fix_patterns_s3m()
//load_patterns_s3m()

//load_song_s3m()

#pragma pack(pop)

#endif  // !defined(FORMATS_S3M_H)
