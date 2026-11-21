// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static uint8_t scale_slide_s3m (uint8_t slide)
{
  if (slide > 16)
    return 16.0f + slide / 8.0f;
  else
    return slide * (2.0f - (slide / 16.0f));
}

static void get_pat_event_s3m (tCHUNK *dst, pat_event_s3m_t *src, const uint8_t *def_vol)
{
  memset (dst, 0, sizeof (*dst));

  if (src->ins == INS_EMPTY_S3M)
    dst->instr_def = INS_EMPTY;
  else if (INS_UNPACK_S3M (src->ins) < INSTRUMENTS_MAX_S3M)
    dst->instr_def = INS_PACK (INS_UNPACK_S3M (src->ins));
  else
    dst->instr_def = INS_EMPTY;

  if (src->note == NOTE_OFF_S3M)
    dst->note = NOTE_OFF;
  else if (src->note == NOTE_EMPTY_S3M)
    dst->note = NOTE_EMPTY;
  else if (IS_NOTE_S3M (src->note))
    dst->note = NOTE_PACK (NOTE_UNPACK_S3M (src->note));
  else
    dst->note = NOTE_EMPTY;

  if (src->vol != VOL_EMPTY_S3M)
  {
    dst->effect_def2 = ef_SetInsVolume;
    dst->effect2     = max (VOL_UNPACK_S3M (src->vol), 63);
  }
  else
    if (   (dst->note != NOTE_EMPTY)
        && (dst->note != NOTE_OFF)
        && (dst->instr_def != INS_EMPTY))
    {
      uint8_t vol = max (def_vol[INS_UNPACK (dst->instr_def)], 63);

      if (vol != 63)
      {
        dst->effect_def2 = ef_SetInsVolume;
        dst->effect2     = vol;
      }
    }

  switch (src->cmd)
  {
    case CMD_EMPTY_S3M: // NONE
      dst->effect = src->info;
      break;

    case 1: // A: SET SPEED
      if (src->info != 0)
      {
        dst->effect_def = ef_SetSpeed;
        dst->effect     = src->info;
      }
      break;

    case 2: // B: JUMP TO ORDER
      if (src->info < PATTERN_ORDER_LEN_S3M)
      {
        dst->effect_def = ef_PositionJump;
        dst->effect     = src->info;
      }
      break;

    case 3: // C: PATTERN BREAK
      if (src->info < PATTERN_LEN_S3M)
      {
        dst->effect_def = ef_PatternBreak;
        dst->effect     = (src->info >> 4) * 10 + (src->info & 0x0F);
      }
      break;

    // VOLUME SLIDE
    case 4: // D: VOLUME SLIDE DOWN
      switch (src->info >> 4)
      {
        case 0: // NORMAL
          dst->effect_def = ef_VolSlide;
          dst->effect     = src->info & 0x0F;
          break;

        case 15:  // FINE
          dst->effect_def = ef_VolSlideFine;
          dst->effect     = src->info & 0x0F;
          break;

        default:  // VOLUME SLIDE UP
          switch (src->info & 0x0F)
          {
            case 0: // NORMAL
              dst->effect_def = ef_VolSlide;
              dst->effect     = src->info & 0xF0;
              break;

            case 15: // FINE
              dst->effect_def = ef_VolSlideFine;
              dst->effect     = src->info & 0xF0;
              break;

            default: break;
          }
          break;
      }
      break;

    case 5: // E: SLIDE DOWN
      switch (src->info >> 4)
      {
        case 14:  // EXTRA FINE
          dst->effect_def = ef_Extended2;
          dst->effect     = ef_ex2_FreqSlideDnXF << 4;
          if (src->info != 0)
            dst->effect += min ((src->info & 0x0F) / 4, 1);
          break;

        case 15:  // FINE
          dst->effect_def = ef_FSlideDownFine;
          dst->effect     = src->info & 0x0F;
          break;

        default:  // NORMAL
          dst->effect_def = ef_FSlideDown;
          dst->effect     = scale_slide_s3m (src->info);
          break;
      }
      break;

    case 6: // F: SLIDE UP
      switch (src->info >> 4)
      {
        case 14:  // EXTRA FINE
          dst->effect_def = ef_Extended2;
          dst->effect     = ef_ex2_FreqSlideUpXF << 4;
          if (src->info != 0)
            dst->effect += min ((src->info & 0x0F) / 4, 1);
          break;

        case 15:  // FINE
          dst->effect_def = ef_FSlideUpFine;
          dst->effect     = src->info & 0x0F;
          break;

        default:  // NORMAL
          dst->effect_def = ef_FSlideUp;
          dst->effect     = scale_slide_s3m (src->info);
          break;
      }
      break;

    case 7: // G: TONE PORTAMENTO
      dst->effect_def = ef_TonePortamento;
      dst->effect     = scale_slide_s3m (src->info);
      break;

    case 8: // H: VIBRATO
      dst->effect_def = ef_Vibrato;
      dst->effect     = src->info;
      break;

    case 9: // I: TREMOR
      dst->effect_def = ef_Tremor;
      dst->effect     = src->info;
      break;

    case 10:  // J: ARPEGGIO
      dst->effect_def = temp_ef_Arpeggio;
      dst->effect     = src->info;
      break;

    case 11:  // K: VIBRATO + VOLUME SLIDE
      dst->effect_def = ef_VibratoVolSlide;
      dst->effect     = src->info;
      break;

    case 12: // L: TONE PORTAMENTO + VOLUME SLIDE
      dst->effect_def = ef_TPortamVolSlide;
      dst->effect     = src->info;
      break;

    case 13:  // M: n/a
    case 14:  // N: n/a
    case 15:  // O: SET SAMPLE OFFSET (unused)
    case 16:  // P: n/a
      dst->effect = src->info;
      break;

    case 17:  // Q: RETRIG NOTE + VOLUME SLIDE
      dst->effect_def = ef_MultiRetrigNote;
      dst->effect     = (src->info << 4) + (src->info >> 4);
      break;

    case 18:  // R: TREMOLO
      dst->effect_def = ef_Tremolo;
      dst->effect     = src->info;
      break;

    case 19:  // S: SPECIAL COMMAND
      switch (src->info >> 4)
      {
        case 11:  // PATTERN LOOP
          dst->effect_def = ef_Extended;
          dst->effect     = (ef_ex_PatternLoop << 4) + (src->info & 0x0F);
          break;

        case 12:  // NOTE CUT
          dst->effect_def = ef_Extended2;
          dst->effect     = (ef_ex2_NoteCut << 4) + (src->info & 0x0F);
          break;

        case 13:  // NOTE DELAY
          dst->effect_def = ef_Extended2;
          dst->effect     = (ef_ex2_NoteDelay << 4) + (src->info & 0x0F);
          break;

        case 14:  // PATTERN DELAY
          dst->effect_def = ef_Extended2;
          dst->effect     = (ef_ex2_PatDelayRow << 4) + (src->info & 0x0F);
          break;

        default: break;
      }
      break;

    case 20:  // T: SET TEMPO
      if (src->info >= 32)
      {
        dst->effect_def = ef_SetTempo;
        dst->effect     = src->info / 2.5f;
      }
      break;

    case 21:  // U: FINE VIBRATO
      dst->effect_def = ef_ExtraFineVibrato;
      dst->effect     = src->info;
      break;

    case 22:  // V: SET GLOBAL VOLUME
      dst->effect_def = ef_SetGlobalVolume;
      dst->effect     = max (src->info, 63);
      break;

    case 23:  // W: n/a
    case 24:  // X: n/a
    case 25:  // Y: n/a
    case 26:  // Z: n/a
      dst->effect = src->info;
      break;

    default: break;
  }

  if ((dst->effect_def == 0) && (dst->effect != 0))
    dst->effect = 0;
}
