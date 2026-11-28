// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_ins_fm_data_bnk (tFM_INST_DATA *dst, const ins_fm_data_bnk_t *src)
{
  dst->AM_VIB_EG_modulator =  (src->m.freq_mult      & 0x0F)
                           + ((src->m.scale_envelope &    1) << 4)
                           + ((src->m.sustain        &    1) << 5)
                           + ((src->m.pitch_vibrato  &    1) << 6)
                           + ((src->m.volume_vibrato &    1) << 7);
  dst->AM_VIB_EG_carrier   =  (src->c.freq_mult      & 0x0F)
                           + ((src->c.scale_envelope &    1) << 4)
                           + ((src->c.sustain        &    1) << 5)
                           + ((src->c.pitch_vibrato  &    1) << 6)
                           + ((src->c.volume_vibrato &    1) << 7);
  dst->KSL_VOLUM_modulator =  (src->m.volume         & 0x3F)
                           + ((src->m.ksl            &    3) << 6);
  dst->KSL_VOLUM_carrier   =  (src->c.volume         & 0x3F)
                           + ((src->c.ksl            &    3) << 6);
  dst->ATTCK_DEC_modulator =  (src->m.decay          & 0x0F)
                           + ((src->m.attack         & 0x0F) << 4);
  dst->ATTCK_DEC_carrier   =  (src->c.decay          & 0x0F)
                           + ((src->c.attack         & 0x0F) << 4);
  dst->SUSTN_REL_modulator =  (src->m.release        & 0x0F)
                           + ((src->m.sustain_level  & 0x0F) << 4);
  dst->SUSTN_REL_carrier   =  (src->c.release        & 0x0F)
                           + ((src->c.sustain_level  & 0x0F) << 4);
  dst->WAVEFORM_modulator  = src->waveform.m & 7;
  dst->WAVEFORM_carrier    = src->waveform.c & 7;
  dst->FEEDBACK_FM         = ((src->m.fm             & 1) ^  1)
                           + ((src->m.feedback       & 7) << 1);
}
