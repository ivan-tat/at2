// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.c'

#pragma once

#ifndef FORMATS_COMMON_H
#define FORMATS_COMMON_H 1

#pragma pack(push, 1)

typedef struct {
  uint8_t AM_Vibrato_EG_modulator;    // bit 7:     volume vibrato
                                      // bit 6:     pitch vibrato
                                      // bit 5:     sustain
                                      // bit 4:     scale envelope
                                      // bits 3..0: frequency multiplier (1/2, 1..15)
  uint8_t AM_Vibrato_EG_carrier;      // --"--
  uint8_t KSL_Volume_modulator;       // bits 7..6: key scale level (0, 3dB/oct., 1.5dB/oct., 6dB/oct.)
                                      // bits 5..0: 63-volume
  uint8_t KSL_Volume_carrier;         // --"--
  uint8_t Attack_Decay_modulator;     // bits 7..4: attack
                                      // bits 3..0: decay
  uint8_t Attack_Decay_carrier;       // --"--
  uint8_t Sustain_Release_modulator;  // bits 7..4: 15-sustain
                                      // bits 3..0: release
  uint8_t Sustain_Release_carrier;    // --"--
  uint8_t WaveForm_modulator;         // bits 1..0: waveform select (sine, half-sine, abs-sine, pulse-sine)
  uint8_t WaveForm_carrier;           // --"--
  uint8_t Feedback_FM;                // bits 3..1: feedback modulation factor (0, 1/16, 1/8, 1/4, 1/2, 1, 2, 4)
                                      // bit 0:     FM/AS (frequency modulation, additive synthesis)
} ins_fm_data_standard_t;

//get_ins_fm_data_standard()
//get_ins_data_standard()

#if !ADT2PLAY
//calc_packed_limit()

//_block_sizes_crc16()
#endif // !ADT2PLAY
//_block_sizes_crc32()

//next_progress_step()
#if !ADT2PLAY
//next_saver_step()
#endif // !ADT2PLAY

#pragma pack(pop)

#endif  // !defined(FORMATS_COMMON_H)
