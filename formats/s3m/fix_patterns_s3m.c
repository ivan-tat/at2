// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

typedef struct
{
  struct
  {
    uint8_t
      effect_def,
      effect,
      effect_def2,
      effect2;
  } prev[MELODIC_CHANNELS_MAX];
  uint8_t
    ins    [MELODIC_CHANNELS_MAX],
    note   [MELODIC_CHANNELS_MAX],
    volsld [MELODIC_CHANNELS_MAX],
    slide  [MELODIC_CHANNELS_MAX],
    misc   [MELODIC_CHANNELS_MAX],
    arpg   [MELODIC_CHANNELS_MAX],
    patloop[MELODIC_CHANNELS_MAX];
} commands_cache_s3m_t;

#define VIBRATO_COEF_S3M(octave) 0.55f + 0.20f * octave
static const float vibrato_lut_s3m[OCTAVES_MAX_S3M] =
{
  VIBRATO_COEF_S3M (0),
  VIBRATO_COEF_S3M (1),
  VIBRATO_COEF_S3M (2),
  VIBRATO_COEF_S3M (3),
  VIBRATO_COEF_S3M (4),
  VIBRATO_COEF_S3M (5),
  VIBRATO_COEF_S3M (6),
  VIBRATO_COEF_S3M (7)
};

static void fix_pattern_s3m (tRAW_PATTERN_DATA *pat_data,
                             const int8_t *scale_factors,
                             commands_cache_s3m_t *cache)
{
  unsigned pat_break = PATTERN_LEN_S3M;

  memset (cache->prev, 0, sizeof (cache->prev));
  memset (cache->patloop, 0xFF, sizeof (cache->patloop));

  for (unsigned line = 0; line < PATTERN_LEN_S3M; line++)
    for (unsigned chan = 0; chan < MELODIC_CHANNELS_MAX; chan++)
    {
      tCHUNK *a = &(*pat_data)[chan][line];

      if (   (a->effect_def == ef_PositionJump)
          || (a->effect_def == ef_PatternBreak))
        pat_break = line;

      if (line <= pat_break)
      {
        if (a->instr_def != INS_EMPTY)
          cache->ins[chan] = a->instr_def;

        if ((a->note >= NOTE_PACK (0)) && (a->note <= NOTE_PACK (NOTE_MAX)))
          cache->note[chan] = a->note;
      }

      if (   (a->instr_def != INS_EMPTY)
          || (   (cache->ins[chan] != INS_EMPTY)
              && (a->note >= NOTE_PACK (0)) && (a->note <= NOTE_PACK (NOTE_MAX))))
      {
        unsigned ins = INS_UNPACK (a->instr_def != INS_EMPTY ? a->instr_def : cache->ins[chan]);

        if (scale_factors[ins] != 0)
          a->note = NOTE_PACK (scale_factors[ins] != -127
                  ? min (max (NOTE_UNPACK (a->note) + scale_factors[ins], NOTE_MAX), 0)
                  : 0);
      }

      if (    (a->effect_def     == ef_Extended)
          && ((a->effect >> 4)   == ef_ex_PatternLoop)
          && ((a->effect & 0x0F) != 0)
          && (line != 0))
      {
        if (   (cache->patloop[chan] != 0)
            && (cache->patloop[chan] != 0xFF))
        {
          if (   (cache->prev[chan].effect_def == 0)
              && (cache->prev[chan].effect     == 0))
          {
            tCHUNK *b = &(*pat_data)[chan][line - 1];

            if (   (b->effect_def2 != ef_Extended)
                || (b->effect2     != ef_ex_PatternLoop << 4))
            {
              b->effect_def = ef_Extended;
              b->effect     = ef_ex_PatternLoop << 4;
              cache->prev[chan].effect_def = a->effect_def;
              cache->prev[chan].effect     = a->effect;
            }
          }
          else if (   (cache->prev[chan].effect_def2 == 0)
                   && (cache->prev[chan].effect2     == 0))
          {
            tCHUNK *b = &(*pat_data)[chan][line - 1];

            if (   (b->effect_def != ef_Extended)
                || (b->effect     != ef_ex_PatternLoop << 4))
            {
              b->effect_def2 = ef_Extended;
              b->effect2     = ef_ex_PatternLoop << 4;
              cache->prev[chan].effect_def2 = a->effect_def2;
              cache->prev[chan].effect2     = a->effect2;
            }
          }
        }
        else if (cache->patloop[chan] != 0)
        {
          tCHUNK *b = &(*pat_data)[chan][0];

          if ((b->effect_def == 0) && (b->effect == 0))
          {
            if (   (b->effect_def2 != ef_Extended)
                || (b->effect2     != ef_ex_PatternLoop << 4))
            {
              b->effect_def = ef_Extended;
              b->effect     = ef_ex_PatternLoop << 4;
            }
          }
          else if ((b->effect_def2 == 0) && (b->effect2 == 0))
          {
            if (   (b->effect_def != ef_Extended)
                || (b->effect     != ef_ex_PatternLoop << 4))
            {
              b->effect_def2 = ef_Extended;
              b->effect2     = ef_ex_PatternLoop << 4;
            }
          }
        }
      }

      if (line <= pat_break)
      {
        if ((a->effect >> 4) != 0)
          cache->misc[chan] = (a->effect & 0xF0) + (cache->misc[chan] & 0x0F);
        else if (   (a->effect_def == ef_Vibrato)
                 || (a->effect_def == ef_ExtraFineVibrato)
                 || (a->effect_def == ef_Tremolo)
                 || (a->effect_def == ef_Tremor)
                 || (a->effect_def == ef_MultiRetrigNote))
          a->effect = (cache->misc[chan] & 0xF0) + (a->effect & 0x0F);

        if ((a->effect & 0x0F) != 0)
          cache->misc[chan] = (cache->misc[chan] & 0xF0) + (a->effect & 0x0F);
        else if (   (a->effect_def == ef_Vibrato)
                 || (a->effect_def == ef_ExtraFineVibrato)
                 || (a->effect_def == ef_Tremolo)
                 || (a->effect_def == ef_Tremor)
                 || (a->effect_def == ef_MultiRetrigNote))
          a->effect = (a->effect & 0xF0) + (cache->misc[chan] & 0x0F);

        if (a->effect_def == temp_ef_Arpeggio)
        {
          if (a->effect != 0)
            cache->arpg[chan] = a->effect;
          else
            a->effect = cache->arpg[chan];
        }

        if (   (a->effect_def == ef_FSlideDown)
            || (a->effect_def == ef_FSlideDownFine)
            || (a->effect_def == ef_FSlideUp)
            || (a->effect_def == ef_FSlideUpFine)
            || (a->effect_def == ef_TonePortamento))
        {
          if (a->effect != 0)
            cache->slide[chan] = a->effect;
          else
            a->effect = cache->slide[chan];
        }

        // experimental method to fix up frequency slide
        if (   (a->effect_def == ef_FSlideDown)
            || (a->effect_def == ef_FSlideDownFine)
            || (a->effect_def == ef_FSlideUp)
            || (a->effect_def == ef_FSlideUpFine)
            || (a->effect_def == ef_Vibrato)
            || (a->effect_def == ef_ExtraFineVibrato)
            || (a->effect_def == ef_TonePortamento))
        {
          if (cache->note[chan] != NOTE_EMPTY)
          {
            bool vibrato =  (a->effect_def == ef_Vibrato)
                         || (a->effect_def == ef_ExtraFineVibrato);
            uint8_t fx;
            uint8_t octave;

            if (vibrato)
            {
              fx = a->effect & 0xF0;
              a->effect &= 0x0F;
            }

            octave = NOTE_UNPACK (cache->note[chan]) / 12;
            if (octave < OCTAVES_MAX_S3M)
              a->effect = max (a->effect * vibrato_lut_s3m[octave], 255);

            if (vibrato)
              a->effect = max (a->effect, 0x0F) + fx;
          }
        }

        if (   (a->effect_def == ef_Extended2)
            && (   ((a->effect >> 4) == ef_ex2_FreqSlideDnXF)
                || ((a->effect >> 4) == ef_ex2_FreqSlideUpXF)))
        {
          if ((a->effect & 0x0F) != 0)
            cache->slide[chan] = a->effect & 0x0F;
          else
            a->effect = (a->effect & 0xF0) + (cache->slide[chan] & 0x0F);
        }

        if ((   (a->effect_def == ef_TPortamVolSlide)
             || (a->effect_def == ef_VibratoVolSlide)
             || (a->effect_def == ef_VolSlide)
             || (a->effect_def == ef_VolSlideFine))
            && (line <= pat_break))
        {
          if (a->effect != 0)
            cache->volsld[chan] = a->effect;
          else
            a->effect = cache->volsld[chan];
        }

        if (   (a->effect_def == ef_Extended2)
            && (   ((a->effect >> 4) == ef_ex2_VolSlideDnXF)
                || ((a->effect >> 4) == ef_ex2_VolSlideUpXF)))
        {
          if ((a->effect & 0x0F) != 0)
            switch (a->effect >> 4)
            {
              case ef_ex2_VolSlideDnXF: cache->volsld[chan] = a->effect & 0x0F; break;
              case ef_ex2_VolSlideUpXF: cache->volsld[chan] = (a->effect & 0x0F) << 4; break;
              default: break;
            }
          else
            switch (a->effect >> 4)
            {
              case ef_ex2_VolSlideDnXF: a->effect = (a->effect & 0xF0) + (cache->volsld[chan] & 0x0F); break;
              case ef_ex2_VolSlideUpXF: a->effect = (cache->volsld[chan] & 0xF0) + (a->effect & 0x0F); break;
              default: break;
            }
        }
      }

      if ((   (cache->prev[chan].effect_def == ef_Vibrato)
           || (cache->prev[chan].effect_def == ef_ExtraFineVibrato)
           || (cache->prev[chan].effect_def == ef_VibratoVolSlide))
          && (a->effect_def != ef_Vibrato)
          && (a->effect_def != ef_ExtraFineVibrato)
          && (a->effect_def != ef_VibratoVolSlide))
      {
        if ((a->effect_def == 0) && (a->effect == 0))
        {
          if (   (a->effect_def2 != ef_Extended)
              || (a->effect2     != (ef_ex_ExtendedCmd2 << 4) + ef_ex_cmd2_VibrOff))
          {
            a->effect_def = ef_Extended;
            a->effect     = (ef_ex_ExtendedCmd2 << 4) + ef_ex_cmd2_VibrOff;
          }
        }
        else if ((a->effect_def2 == 0) && (a->effect2 == 0))
        {
          if (   (a->effect_def != ef_Extended)
              || (a->effect     != (ef_ex_ExtendedCmd2 << 4) + ef_ex_cmd2_VibrOff))
          {
            a->effect_def2 = ef_Extended;
            a->effect2     = (ef_ex_ExtendedCmd2 << 4) + ef_ex_cmd2_VibrOff;
          }
        }
      }

      if (    (a->effect_def   == ef_Extended)
          && ((a->effect >> 4) == ef_ex_PatternLoop))
        cache->patloop[chan] = a->effect & 0x0F;

      cache->prev[chan].effect_def  = a->effect_def;
      cache->prev[chan].effect      = a->effect;
      cache->prev[chan].effect_def2 = a->effect_def2;
      cache->prev[chan].effect2     = a->effect2;

      if (a->effect_def == temp_ef_Arpeggio)
        a->effect_def = ef_Arpeggio;
    }
}

static void fix_patterns_s3m (tFIXED_SONGDATA *song,
                              const int8_t *scale_factors, unsigned count)
{
  commands_cache_s3m_t cache;
  uint8_t processed[(PATTERNS_MAX_S3M+7)/8];
  unsigned pat = PATTERNS_MAX_S3M;

  memset (cache.ins, INS_EMPTY, sizeof (cache.ins));
  memset (cache.note, NOTE_EMPTY, sizeof (cache.note));
  memset (cache.volsld, 0, sizeof (cache.volsld));
  memset (cache.slide, 0, sizeof (cache.slide));
  memset (cache.misc, 0, sizeof (cache.misc));
  memset (cache.arpg, 0, sizeof (cache.arpg));
  memset (processed, 0, sizeof (processed));

  for (unsigned pos = 0; pos < PATTERN_ORDER_LEN; pos++)
  {
    unsigned x = song->pattern_order[pos];

    if (x < PATTERNS_MAX_S3M)
    {
      pat = x;
      if (!bit_test (processed, pat))
      {
        fix_pattern_s3m (get_pattern_data (song, pat), scale_factors, &cache);
        bit_set (processed, pat);
      }
    }
    if (pat >= count) break;
  }

  for (unsigned i = 0; i < count; i++)
    if (!bit_test (processed, i))
      fix_pattern_s3m (get_pattern_data (song, i), scale_factors, &cache);
}

