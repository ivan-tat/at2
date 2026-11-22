// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_pat_event_effect_sat (tCHUNK *dst, uint8_t effect, uint8_t arg1, uint8_t arg2)
{
  switch (effect)
  {
    case 0: // 0: NORMAL PLAY | ARPEGGIO
      dst->effect_def = ef_Arpeggio;
      dst->effect     = (arg1 << 4) + arg2;
      break;

    case 1: // 1: SLIDE UP
      dst->effect_def = ef_FSlideUp;
      dst->effect     = (arg1 << 4) + arg2;
      break;

    case 2: // 2: SLIDE DOWN
      dst->effect_def = ef_FSlideDown;
      dst->effect     = (arg1 << 4) + arg2;
      break;

    case 3: // 3: TONE PORTAMENTO
      dst->effect_def = ef_TonePortamento;
      dst->effect     = (arg1 << 4) + arg2;
      break;

    case 4: // 4: VIBRATO
      dst->effect_def = ef_Vibrato;
      dst->effect     = (arg1 << 4) + arg2;
      break;

    case 5: // 5: TONE PORTAMENTO + VOLUME SLIDE
      if (arg1 + arg2 != 0)
      {
        if ((arg1 >= 1) && (arg1 <= 15))
        {
          dst->effect_def = ef_TPortamVolSlide;
          dst->effect     = min (arg1 >> 2, 1) << 4;
        }
        else
        {
          dst->effect_def = ef_TPortamVolSlide;
          dst->effect     = min (arg2 >> 2, 1);
        }
      }
      else
      {
        dst->effect_def = ef_TPortamVolSlide;
        dst->effect     = (arg1 << 4) + arg2;
      }
      break;

    case 6: // 6: VIBRATO + VOLUME SLIDE
      if (arg1 + arg2 != 0)
      {
        if ((arg1 >= 1) && (arg1 <= 15))
        {
          dst->effect_def = ef_VibratoVolSlide;
          dst->effect     = min (arg1 >> 2, 1) << 4;
        }
        else
        {
          dst->effect_def = ef_VibratoVolSlide;
          dst->effect     = min (arg2 >> 2, 1);
        }
      }
      else
      {
        dst->effect_def = ef_VibratoVolSlide;
        dst->effect     = (arg1 << 4) + arg2;
      }
      break;

    case 7: // 7: N/A
      break;

    case 8: // 8: RELEASE SUSTAINING SOUND
      dst->effect_def = ef_Extended;
      dst->effect     = (ef_ex_ExtendedCmd2 << 4) + ef_ex_cmd2_RSS;
      break;

    case 9: // 9: N/A
      break;

    case 10:  // A: VOLUME SLIDE
      if (arg1 + arg2 != 0)
      {
        if ((arg1 >= 1) && (arg1 <= 15))
        {
          dst->effect_def = ef_VolSlide;
          dst->effect     = min (arg1 >> 2, 1) << 4;
        }
        else
        {
          dst->effect_def = ef_VolSlide;
          dst->effect     = min (arg2 >> 2, 1);
        }
      }
      else
      {
        dst->effect_def = ef_VolSlide;
        dst->effect     = (arg1 << 4) + arg2;
      }
      break;

    case 11:  // B: POSITION JUMP
      if (arg1 * 16 + arg2 < 128)
      {
        dst->effect_def = ef_PositionJump;
        dst->effect     = (arg1 << 4) + arg2;
      }
      break;

    case 12:  // C: SET VOLUME
      dst->effect_def = ef_SetInsVolume;
      dst->effect     = max ((arg1 << 4) + arg2, 63);
      break;

    case 13:  // D: PATTERN BREAK
      if ((arg1 << 4) + arg2 < 64)
      {
        dst->effect_def = ef_PatternBreak;
        dst->effect     = (arg1 << 4) + arg2;
      }
      break;

    case 14:  // E: N/A
      break;

    case 15:  // F: SET SPEED
      if ((arg1 << 4) + arg2 < 0x20)
      {
        dst->effect_def = ef_SetSpeed;
        dst->effect     = (arg1 << 4) + arg2;
      }
      else if ((arg1 < 16) && (arg2 < 16))
      {
        dst->effect_def = ef_SetTempo;
        dst->effect     = ((arg1 << 4) + arg2) / 2.5f;
      }
      else
      {
        dst->effect_def = 0;
        dst->effect     = 0;
      }
      break;

    default: break;
  }

  if (   (dst->note       == NOTE_EMPTY)
      && (dst->effect_def == ef_Extended)
      && (dst->effect     == (ef_ex_ExtendedCmd2 << 4) + ef_ex_cmd2_RSS))
  {
    dst->note       = NOTE_OFF;
    dst->effect_def = 0;
    dst->effect     = 0;
  }
}
