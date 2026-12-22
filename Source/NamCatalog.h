#pragma once
#include "AmpDataA.h"
#include "AmpDataB.h"
#include "PedalData.h"
#include "IrData.h"
#include <vector>

struct NamEntry
{
    int ampIndex;
    const char* label;
    const char* data;
    int size;
};

struct PedalEntry
{
    const char* label;
    const char* data;
    int size;
};

struct IrEntry
{
    const char* label;
    const char* data;
    int size;
};

inline const std::vector<const char*>& getNamAmpNames()
{
    static const std::vector<const char*> names = {
        "Mesa Boogie Mark IIC+",
        "Mesa Boogie Mark IV",
        "Mesa Dual Rectifier (Orange)",
        "Peavey 5150 Block Letter",
        "Peavey 6505",
        "Marshall JCM800 2203X",
        "Soldano SLO-100",
        "ENGL Fireball 100",
        "Diezel VH4 / CH4",
        "Bogner Uberschall",
        "Bogner Ecstasy (XTC)",
        "Fortin Cali 50",
        "Fortin Evil Pumpkin",
        "Yerasov Meshuggah",
        "Roland JC-120 (Clean)",
        "Fender Twin Reverb (Clean)",
        "VOX AC30 V2 (Clean)",
    };
    return names;
}

inline const std::vector<NamEntry>& getAllNamEntries()
{
    static const std::vector<NamEntry> entries = {
        {  0, "Mark IIC+ Head", AmpDataA::Amp_MesaMarkIIC_01_Mesa_Boogie_Mark_IIC_Head_nam, AmpDataA::Amp_MesaMarkIIC_01_Mesa_Boogie_Mark_IIC_Head_namSize },
        {  1, "Morton Live", AmpDataA::Amp_MesaMarkIV_01_Mark_IV_Morton_Live_nam, AmpDataA::Amp_MesaMarkIV_01_Mark_IV_Morton_Live_namSize },
        {  1, "Morton Studio", AmpDataA::Amp_MesaMarkIV_02_Mark_IV_Morton_Studio_nam, AmpDataA::Amp_MesaMarkIV_02_Mark_IV_Morton_Studio_namSize },
        {  1, "ch2 Mudkiller", AmpDataA::Amp_MesaMarkIV_03_Mark_IV_ch2_Mudkiller_nam, AmpDataA::Amp_MesaMarkIV_03_Mark_IV_ch2_Mudkiller_namSize },
        {  1, "ch2", AmpDataA::Amp_MesaMarkIV_04_Mark_IV_ch2_nam, AmpDataA::Amp_MesaMarkIV_04_Mark_IV_ch2_namSize },
        {  1, "ch3 triode harmonics", AmpDataA::Amp_MesaMarkIV_05_Mark_IV_ch3_triode_harmonics_nam, AmpDataA::Amp_MesaMarkIV_05_Mark_IV_ch3_triode_harmonics_namSize },
        {  1, "ch4 pentode midgain", AmpDataA::Amp_MesaMarkIV_06_Mark_IV_ch4_pentode_midgain_nam, AmpDataA::Amp_MesaMarkIV_06_Mark_IV_ch4_pentode_midgain_namSize },
        {  2, "Orange Rev 2", AmpDataA::Amp_MesaDualRect_01_Mesa_Boogie_Dual_Rectifier_Orange_No_nam, AmpDataA::Amp_MesaDualRect_01_Mesa_Boogie_Dual_Rectifier_Orange_No_namSize },
        {  2, "Orange Rev 3", AmpDataA::Amp_MesaDualRect_02_Mesa_Boogie_Dual_Rectifier_Orange_No_nam, AmpDataA::Amp_MesaDualRect_02_Mesa_Boogie_Dual_Rectifier_Orange_No_namSize },
        {  3, "G CRUNCH #1", AmpDataA::Amp_Peavey5150_01_5150BL_G_CRUNCH_1_nam, AmpDataA::Amp_Peavey5150_01_5150BL_G_CRUNCH_1_namSize },
        {  3, "G CRUNCH #2", AmpDataA::Amp_Peavey5150_02_5150BL_G_CRUNCH_2_nam, AmpDataA::Amp_Peavey5150_02_5150BL_G_CRUNCH_2_namSize },
        {  3, "R GAIN #1", AmpDataA::Amp_Peavey5150_03_5150BL_R_GAIN_1_nam, AmpDataA::Amp_Peavey5150_03_5150BL_R_GAIN_1_namSize },
        {  3, "R GAIN #2", AmpDataA::Amp_Peavey5150_04_5150BL_R_GAIN_2_nam, AmpDataA::Amp_Peavey5150_04_5150BL_R_GAIN_2_namSize },
        {  3, "R GAIN #3", AmpDataA::Amp_Peavey5150_05_5150BL_R_GAIN_3_nam, AmpDataA::Amp_Peavey5150_05_5150BL_R_GAIN_3_namSize },
        {  4, "02 crunch no boost", AmpDataA::Amp_Peavey6505_01_6505_02_crunch_no_boost_nam, AmpDataA::Amp_Peavey6505_01_6505_02_crunch_no_boost_namSize },
        {  4, "04 crunch no boost", AmpDataA::Amp_Peavey6505_02_6505_04_crunch_no_boost_nam, AmpDataA::Amp_Peavey6505_02_6505_04_crunch_no_boost_namSize },
        {  4, "06 lead no boost", AmpDataA::Amp_Peavey6505_03_6505_06_lead_no_boost_nam, AmpDataA::Amp_Peavey6505_03_6505_06_lead_no_boost_namSize },
        {  4, "08 crunch no boost", AmpDataA::Amp_Peavey6505_04_6505_08_crunch_no_boost_nam, AmpDataA::Amp_Peavey6505_04_6505_08_crunch_no_boost_namSize },
        {  4, "10 lead no boost", AmpDataA::Amp_Peavey6505_05_6505_10_lead_no_boost_nam, AmpDataA::Amp_Peavey6505_05_6505_10_lead_no_boost_namSize },
        {  5, "JCM800 2203X", AmpDataA::Amp_MarshallJCM800_01_JCM800_2203X_nam, AmpDataA::Amp_MarshallJCM800_01_JCM800_2203X_namSize },
        {  6, "SLO-100 OD G5 (B6 M3 T6 P6 D5)", AmpDataA::Amp_SoldanoSLO100_01_VA_S100_OD_G5_B6_M3_T6_P6_D5_nam, AmpDataA::Amp_SoldanoSLO100_01_VA_S100_OD_G5_B6_M3_T6_P6_D5_namSize },
        {  7, "LEAD GAIN 1", AmpDataA::Amp_ENGLFireball100_01_ENGL_FIREBALL_100_LEAD_GAIN_1_nam, AmpDataA::Amp_ENGLFireball100_01_ENGL_FIREBALL_100_LEAD_GAIN_1_namSize },
        {  7, "LEAD GAIN 10", AmpDataA::Amp_ENGLFireball100_02_ENGL_FIREBALL_100_LEAD_GAIN_10_nam, AmpDataA::Amp_ENGLFireball100_02_ENGL_FIREBALL_100_LEAD_GAIN_10_namSize },
        {  7, "LEAD GAIN 2", AmpDataA::Amp_ENGLFireball100_03_ENGL_FIREBALL_100_LEAD_GAIN_2_nam, AmpDataA::Amp_ENGLFireball100_03_ENGL_FIREBALL_100_LEAD_GAIN_2_namSize },
        {  7, "LEAD GAIN 3", AmpDataA::Amp_ENGLFireball100_04_ENGL_FIREBALL_100_LEAD_GAIN_3_nam, AmpDataA::Amp_ENGLFireball100_04_ENGL_FIREBALL_100_LEAD_GAIN_3_namSize },
        {  7, "LEAD GAIN 4", AmpDataA::Amp_ENGLFireball100_05_ENGL_FIREBALL_100_LEAD_GAIN_4_nam, AmpDataA::Amp_ENGLFireball100_05_ENGL_FIREBALL_100_LEAD_GAIN_4_namSize },
        {  7, "LEAD GAIN 5", AmpDataA::Amp_ENGLFireball100_06_ENGL_FIREBALL_100_LEAD_GAIN_5_nam, AmpDataA::Amp_ENGLFireball100_06_ENGL_FIREBALL_100_LEAD_GAIN_5_namSize },
        {  7, "LEAD GAIN 6", AmpDataA::Amp_ENGLFireball100_07_ENGL_FIREBALL_100_LEAD_GAIN_6_nam, AmpDataA::Amp_ENGLFireball100_07_ENGL_FIREBALL_100_LEAD_GAIN_6_namSize },
        {  7, "LEAD GAIN 7", AmpDataA::Amp_ENGLFireball100_08_ENGL_FIREBALL_100_LEAD_GAIN_7_nam, AmpDataA::Amp_ENGLFireball100_08_ENGL_FIREBALL_100_LEAD_GAIN_7_namSize },
        {  7, "LEAD GAIN 8", AmpDataA::Amp_ENGLFireball100_09_ENGL_FIREBALL_100_LEAD_GAIN_8_nam, AmpDataA::Amp_ENGLFireball100_09_ENGL_FIREBALL_100_LEAD_GAIN_8_namSize },
        {  7, "LEAD GAIN 9", AmpDataA::Amp_ENGLFireball100_10_ENGL_FIREBALL_100_LEAD_GAIN_9_nam, AmpDataA::Amp_ENGLFireball100_10_ENGL_FIREBALL_100_LEAD_GAIN_9_namSize },
        {  8, "Diezel CH 2 Crunch 1", AmpDataA::Amp_DiezelCH4_01_Diezel_CH_2_Crunch_1_nam, AmpDataA::Amp_DiezelCH4_01_Diezel_CH_2_Crunch_1_namSize },
        {  8, "Diezel CH 2 Crunch 2", AmpDataA::Amp_DiezelCH4_02_Diezel_CH_2_Crunch_2_nam, AmpDataA::Amp_DiezelCH4_02_Diezel_CH_2_Crunch_2_namSize },
        {  8, "Diezel CH 2 Crunch 3", AmpDataA::Amp_DiezelCH4_03_Diezel_CH_2_Crunch_3_nam, AmpDataA::Amp_DiezelCH4_03_Diezel_CH_2_Crunch_3_namSize },
        {  8, "Diezel CH 4 Rhythm 1", AmpDataA::Amp_DiezelCH4_04_Diezel_CH_4_Rhythm_1_nam, AmpDataA::Amp_DiezelCH4_04_Diezel_CH_4_Rhythm_1_namSize },
        {  8, "Diezel CH 4 Rhythm 2", AmpDataA::Amp_DiezelCH4_05_Diezel_CH_4_Rhythm_2_nam, AmpDataA::Amp_DiezelCH4_05_Diezel_CH_4_Rhythm_2_namSize },
        {  8, "Diezel CH 4 Rhythm 3", AmpDataB::Amp_DiezelCH4_06_Diezel_CH_4_Rhythm_3_nam, AmpDataB::Amp_DiezelCH4_06_Diezel_CH_4_Rhythm_3_namSize },
        {  9, "p5 t5 m5 b5 g2.5", AmpDataB::Amp_BognerUber_01_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g2_5_nam, AmpDataB::Amp_BognerUber_01_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g2_5_namSize },
        {  9, "p5 t5 m5 b5 g5", AmpDataB::Amp_BognerUber_02_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g5_nam, AmpDataB::Amp_BognerUber_02_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g5_namSize },
        {  9, "p5 t5 m5 b5 g8", AmpDataB::Amp_BognerUber_03_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g8_nam, AmpDataB::Amp_BognerUber_03_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g8_namSize },
        {  9, "p6 t6 m4 b6 g2.5", AmpDataB::Amp_BognerUber_04_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g2_5_nam, AmpDataB::Amp_BognerUber_04_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g2_5_namSize },
        {  9, "p6 t6 m4 b6 g5", AmpDataB::Amp_BognerUber_05_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g5_nam, AmpDataB::Amp_BognerUber_05_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g5_namSize },
        {  9, "p6 t6 m4 b6 g8", AmpDataB::Amp_BognerUber_06_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g8_nam, AmpDataB::Amp_BognerUber_06_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g8_namSize },
        {  9, "p7 t7 m7 b7 g2.5", AmpDataB::Amp_BognerUber_07_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g2_5_nam, AmpDataB::Amp_BognerUber_07_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g2_5_namSize },
        {  9, "p7 t7 m7 b7 g5", AmpDataB::Amp_BognerUber_08_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g5_nam, AmpDataB::Amp_BognerUber_08_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g5_namSize },
        {  9, "p7 t7 m7 b7 g8", AmpDataB::Amp_BognerUber_09_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g8_nam, AmpDataB::Amp_BognerUber_09_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g8_namSize },
        { 10, "Blue Classic", AmpDataB::Amp_BognerXTC_01_Bogner_XTC_Pandora_Blue_Classic_nam, AmpDataB::Amp_BognerXTC_01_Bogner_XTC_Pandora_Blue_Classic_namSize },
        { 10, "Green Clean PreEQ B1", AmpDataB::Amp_BognerXTC_02_Bogner_XTC_Pandora_Green_Clean_PreEQ_nam, AmpDataB::Amp_BognerXTC_02_Bogner_XTC_Pandora_Green_Clean_PreEQ_namSize },
        { 10, "Green Clean PreEQ N", AmpDataB::Amp_BognerXTC_03_Bogner_XTC_Pandora_Green_Clean_PreEQ_nam, AmpDataB::Amp_BognerXTC_03_Bogner_XTC_Pandora_Green_Clean_PreEQ_namSize },
        { 10, "Red 101", AmpDataB::Amp_BognerXTC_04_Bogner_XTC_Pandora_Red_101_nam, AmpDataB::Amp_BognerXTC_04_Bogner_XTC_Pandora_Red_101_namSize },
        { 10, "Red Modern Higain", AmpDataB::Amp_BognerXTC_05_Bogner_XTC_Pandora_Red_Modern_Higain_nam, AmpDataB::Amp_BognerXTC_05_Bogner_XTC_Pandora_Red_Modern_Higain_namSize },
        { 11, "Fortin Cali DI 10", AmpDataB::Amp_FortinCali50_01_Fortin_Cali_DI_10_nam, AmpDataB::Amp_FortinCali50_01_Fortin_Cali_DI_10_namSize },
        { 12, "Mar4x12-CLN Homecoming", AmpDataB::Amp_FortinEvilPmpkn_01_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Homec_nam, AmpDataB::Amp_FortinEvilPmpkn_01_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Homec_namSize },
        { 12, "Mar4x12-CLN Jason's Settings", AmpDataB::Amp_FortinEvilPmpkn_02_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Jason_nam, AmpDataB::Amp_FortinEvilPmpkn_02_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Jason_namSize },
        { 12, "Mar4x12-EP Jason Chugs", AmpDataB::Amp_FortinEvilPmpkn_03_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_03_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__namSize },
        { 12, "Mar4x12-EP Jason's Settings", AmpDataB::Amp_FortinEvilPmpkn_04_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_04_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__namSize },
        { 12, "Mar4x12-KK Jason Leads", AmpDataB::Amp_FortinEvilPmpkn_05_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_05_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__namSize },
        { 12, "Mar4x12-KK Jason's Settings", AmpDataB::Amp_FortinEvilPmpkn_06_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_06_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__namSize },
        { 12, "Mes4x12-CLN Homecoming", AmpDataB::Amp_FortinEvilPmpkn_07_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Homec_nam, AmpDataB::Amp_FortinEvilPmpkn_07_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Homec_namSize },
        { 12, "Mes4x12-CLN Jason's Settings", AmpDataB::Amp_FortinEvilPmpkn_08_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Jason_nam, AmpDataB::Amp_FortinEvilPmpkn_08_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Jason_namSize },
        { 12, "Mes4x12-EP Jason Chugs", AmpDataB::Amp_FortinEvilPmpkn_09_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_09_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__namSize },
        { 12, "Mes4x12-EP Jason's Settings", AmpDataB::Amp_FortinEvilPmpkn_10_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_10_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__namSize },
        { 12, "Mes4x12-KK Jason Leads", AmpDataB::Amp_FortinEvilPmpkn_11_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_11_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__namSize },
        { 12, "Mes4x12-KK Jason's Settings", AmpDataB::Amp_FortinEvilPmpkn_12_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__nam, AmpDataB::Amp_FortinEvilPmpkn_12_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__namSize },
        { 13, "YERASOV_MESHUGGAH", AmpDataB::Amp_YerasovMesh_01_YERASOV_MESHUGGAH_nam, AmpDataB::Amp_YerasovMesh_01_YERASOV_MESHUGGAH_namSize },
        { 14, "BRIGHT", AmpDataB::Amp_RolandJC120_01_Roland_JC120_BRIGHT_nam, AmpDataB::Amp_RolandJC120_01_Roland_JC120_BRIGHT_namSize },
        { 14, "CLEAN", AmpDataB::Amp_RolandJC120_02_Roland_JC120_CLEAN_nam, AmpDataB::Amp_RolandJC120_02_Roland_JC120_CLEAN_namSize },
        { 14, "WARM", AmpDataB::Amp_RolandJC120_03_Roland_JC120_WARM_nam, AmpDataB::Amp_RolandJC120_03_Roland_JC120_WARM_namSize },
        { 15, "Twin Custom1", AmpDataB::Amp_FenderTwin_01_AMP_Twin_Custom1_nam, AmpDataB::Amp_FenderTwin_01_AMP_Twin_Custom1_namSize },
        { 15, "Twin Custom2", AmpDataB::Amp_FenderTwin_02_AMP_Twin_Custom2_nam, AmpDataB::Amp_FenderTwin_02_AMP_Twin_Custom2_namSize },
        { 15, "Twin Vintage1", AmpDataB::Amp_FenderTwin_03_AMP_Twin_Vintage1_nam, AmpDataB::Amp_FenderTwin_03_AMP_Twin_Vintage1_namSize },
        { 15, "Twin Vintage2", AmpDataB::Amp_FenderTwin_04_AMP_Twin_Vintage2_nam, AmpDataB::Amp_FenderTwin_04_AMP_Twin_Vintage2_namSize },
        { 16, "Vox30 V2", AmpDataB::Amp_VoxAC30_01_Vox30_V2_nam, AmpDataB::Amp_VoxAC30_01_Vox30_V2_namSize },
    };
    return entries;
}

inline std::vector<NamEntry> getNamVariationsForAmp (int ampIndex)
{
    std::vector<NamEntry> out;
    for (const auto& e : getAllNamEntries())
        if (e.ampIndex == ampIndex)
            out.push_back (e);
    return out;
}

inline const std::vector<PedalEntry>& getAllPedalEntries()
{
    static const std::vector<PedalEntry> entries = {
        { "DemonFX TS808", PedalData::Pedal_01_TS_DemonFX_TS_Red_II_Pedal_TS80_nam, PedalData::Pedal_01_TS_DemonFX_TS_Red_II_Pedal_TS80_namSize },
        { "DemonFX TS9", PedalData::Pedal_02_TS_DemonFX_TS_Red_II_Pedal_TS9_nam, PedalData::Pedal_02_TS_DemonFX_TS_Red_II_Pedal_TS9_namSize },
        { "Fortin 33 @ 1:30", PedalData::Pedal_03_Fortin33_Fortin_33_1_30_nam, PedalData::Pedal_03_Fortin33_Fortin_33_1_30_namSize },
        { "Fortin Grind Boost @ 5", PedalData::Pedal_04_FortinGrind_Fortin_Grind_Boost_Knob_at_5_nam, PedalData::Pedal_04_FortinGrind_Fortin_Grind_Boost_Knob_at_5_namSize },
        { "Fortin Grind Boost @ 6", PedalData::Pedal_05_FortinGrind_Fortin_Grind_Boost_Knob_at_6_nam, PedalData::Pedal_05_FortinGrind_Fortin_Grind_Boost_Knob_at_6_namSize },
        { "Fortin Grind Boost @ 8", PedalData::Pedal_06_FortinGrind_Fortin_Grind_Boost_Knob_at_8_nam, PedalData::Pedal_06_FortinGrind_Fortin_Grind_Boost_Knob_at_8_namSize },
        { "Fortin Grind Boost @ 9.5", PedalData::Pedal_07_FortinGrind_Fortin_Grind_Boost_Knob_at_9_nam, PedalData::Pedal_07_FortinGrind_Fortin_Grind_Boost_Knob_at_9_namSize },
        { "Fortin Grind Boost @ 9", PedalData::Pedal_08_FortinGrind_Fortin_Grind_Boost_Knob_at_9_nam, PedalData::Pedal_08_FortinGrind_Fortin_Grind_Boost_Knob_at_9_namSize },
        { "SD-1 APP Boost-I", PedalData::Pedal_09_SD1_APP_APP_SD1_Boost_I_nam, PedalData::Pedal_09_SD1_APP_APP_SD1_Boost_I_namSize },
        { "SD-1 APP Boost-II", PedalData::Pedal_10_SD1_APP_APP_SD1_Boost_II_nam, PedalData::Pedal_10_SD1_APP_APP_SD1_Boost_II_namSize },
        { "SD-1 APP Boost-III", PedalData::Pedal_11_SD1_APP_APP_SD1_Boost_III_nam, PedalData::Pedal_11_SD1_APP_APP_SD1_Boost_III_namSize },
        { "SD-1 APP Drive-I", PedalData::Pedal_12_SD1_APP_APP_SD1_Drive_I_nam, PedalData::Pedal_12_SD1_APP_APP_SD1_Drive_I_namSize },
        { "SD-1 APP Drive-II", PedalData::Pedal_13_SD1_APP_APP_SD1_Drive_II_nam, PedalData::Pedal_13_SD1_APP_APP_SD1_Drive_II_namSize },
        { "SD-1 APP Drive-III", PedalData::Pedal_14_SD1_APP_APP_SD1_Drive_III_nam, PedalData::Pedal_14_SD1_APP_APP_SD1_Drive_III_namSize },
        { "SD-1 APP Drive-IV", PedalData::Pedal_15_SD1_APP_APP_SD1_Drive_IV_nam, PedalData::Pedal_15_SD1_APP_APP_SD1_Drive_IV_namSize },
        { "SD-1 APP Drive-V", PedalData::Pedal_16_SD1_APP_APP_SD1_Drive_V_nam, PedalData::Pedal_16_SD1_APP_APP_SD1_Drive_V_namSize },
        { "SD-1 APP Drive-VI", PedalData::Pedal_17_SD1_APP_APP_SD1_Drive_VI_nam, PedalData::Pedal_17_SD1_APP_APP_SD1_Drive_VI_namSize },
        { "SD-1 Classic 12 0 Clock", PedalData::Pedal_18_SD1_Cls_BOSS_Super_Overdrive_SD_1_12_nam, PedalData::Pedal_18_SD1_Cls_BOSS_Super_Overdrive_SD_1_12_namSize },
        { "SD-1 Classic L10 T10 D10", PedalData::Pedal_19_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_nam, PedalData::Pedal_19_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_namSize },
        { "SD-1 Classic L10 T5 D3", PedalData::Pedal_20_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_nam, PedalData::Pedal_20_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_namSize },
        { "SD-1 Classic L6 T6 D6", PedalData::Pedal_21_SD1_Cls_BOSS_Super_Overdrive_SD_1_L6_nam, PedalData::Pedal_21_SD1_Cls_BOSS_Super_Overdrive_SD_1_L6_namSize },
        { "SD-1 Classic L7 T6 D8.5", PedalData::Pedal_22_SD1_Cls_BOSS_Super_Overdrive_SD_1_L7_nam, PedalData::Pedal_22_SD1_Cls_BOSS_Super_Overdrive_SD_1_L7_namSize },
        { "SD-1 Classic L9 T9 D9", PedalData::Pedal_23_SD1_Cls_BOSS_Super_Overdrive_SD_1_L9_nam, PedalData::Pedal_23_SD1_Cls_BOSS_Super_Overdrive_SD_1_L9_namSize },
        { "SD-1 Drive 3, Tone 0, Vol 5", PedalData::Pedal_24_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_nam, PedalData::Pedal_24_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_namSize },
        { "SD-1 Drive 3, Tone 5, Vol 5", PedalData::Pedal_25_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_nam, PedalData::Pedal_25_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_namSize },
        { "Boss HM-2 (JPN) Lo=6, Hi=6, Gain=10", PedalData::Pedal_26_HM2_Boss_HM_2_Lo_6_Hi_6_Gain_10_nam, PedalData::Pedal_26_HM2_Boss_HM_2_Lo_6_Hi_6_Gain_10_namSize },
    };
    return entries;
}

inline const std::vector<IrEntry>& getAllIrEntries()
{
    static const std::vector<IrEntry> entries = {
        { "Mesa 4x12 OS - SM57", IrData::IR_01_MesaOS_SM57_wav, IrData::IR_01_MesaOS_SM57_wavSize },
        { "Mesa 4x12 OS - SM58", IrData::IR_02_MesaOS_SM58_wav, IrData::IR_02_MesaOS_SM58_wavSize },
        { "Mesa 4x12 OS - KSM313 Ribbon", IrData::IR_03_MesaOS_KSM313_wav, IrData::IR_03_MesaOS_KSM313_wavSize },
        { "Mesa Trad V30 - SM57 Cap (UL)", IrData::IR_04_MesaTrad_UL_00_wav, IrData::IR_04_MesaTrad_UL_00_wavSize },
        { "Mesa Trad V30 - SM57 Edge (UL)", IrData::IR_05_MesaTrad_UL_05_wav, IrData::IR_05_MesaTrad_UL_05_wavSize },
        { "Mesa Trad V30 - SM57 OA30 (LL)", IrData::IR_06_MesaTrad_LL_OA30_wav, IrData::IR_06_MesaTrad_LL_OA30_wavSize },
        { "Mesa Trad V30 - SM57 Cone (UR)", IrData::IR_07_MesaTrad_UR_10_wav, IrData::IR_07_MesaTrad_UR_10_wavSize },
        { "EVH 5150III - SM57 1.0in (UL)", IrData::IR_08_EVH_UL_10_wav, IrData::IR_08_EVH_UL_10_wavSize },
        { "EVH 5150III - SM57 1.0in (LL)", IrData::IR_09_EVH_LL_10_wav, IrData::IR_09_EVH_LL_10_wavSize },
        { "EVH 5150III - SM57 1.5in (UR)", IrData::IR_10_EVH_UR_15_wav, IrData::IR_10_EVH_UR_15_wavSize },
        { "EVH 5150III - SM57 OA30 (UL)", IrData::IR_11_EVH_UL_OA30_wav, IrData::IR_11_EVH_UL_OA30_wavSize },
        { "ENGL 4x12 - SM7+SM57 Bright", IrData::IR_12_ENGL_SM7_SM57_wav, IrData::IR_12_ENGL_SM7_SM57_wavSize },
        { "ENGL 4x12 - SM7+MD421 Smooth", IrData::IR_13_ENGL_SM7_MD421_wav, IrData::IR_13_ENGL_SM7_MD421_wavSize },
        { "ENGL 4x12 - MD421 Vintage", IrData::IR_14_ENGL_MD421_wav, IrData::IR_14_ENGL_MD421_wavSize },
        { "ENGL 4x12 - Dark", IrData::IR_15_ENGL_Dark_wav, IrData::IR_15_ENGL_Dark_wavSize },
        { "ENGL 4x12 - Telefunken Dyn", IrData::IR_16_ENGL_Telefunken_wav, IrData::IR_16_ENGL_Telefunken_wavSize },
        { "Marshall 1960 G12M - SM57 A", IrData::IR_17_M1960_G12M_57A_wav, IrData::IR_17_M1960_G12M_57A_wavSize },
        { "Marshall 1960 G12M - SM57 C", IrData::IR_18_M1960_G12M_57C_wav, IrData::IR_18_M1960_G12M_57C_wavSize },
        { "Marshall 1960 G12M - e906 A", IrData::IR_19_M1960_G12M_906A_wav, IrData::IR_19_M1960_G12M_906A_wavSize },
        { "Marshall 1960 G12M - e906 C", IrData::IR_20_M1960_G12M_906C_wav, IrData::IR_20_M1960_G12M_906C_wavSize },
        { "Marshall 1960 G12-65 (1981)", IrData::IR_21_M1960_G1265_wav, IrData::IR_21_M1960_G1265_wavSize },
        { "JC-120 Cab - C414 Cap Close", IrData::IR_22_JC120_C414_Cap_wav, IrData::IR_22_JC120_C414_Cap_wavSize },
        { "JC-120 Cab - C414 Mid Close", IrData::IR_23_JC120_C414_Mid_wav, IrData::IR_23_JC120_C414_Mid_wavSize },
        { "JC-120 Cab - C636 Cap Close", IrData::IR_24_JC120_C636_Cap_wav, IrData::IR_24_JC120_C636_Cap_wavSize },
        { "JC-120 Cab - C636 Cone Far", IrData::IR_25_JC120_C636_Far_wav, IrData::IR_25_JC120_C636_Far_wavSize },
        { "Fender Twin - Balanced", IrData::IR_26_Twin_Balanced_wav, IrData::IR_26_Twin_Balanced_wavSize },
        { "Fender Twin - Clean", IrData::IR_27_Twin_Clean_wav, IrData::IR_27_Twin_Clean_wavSize },
        { "Fender Twin - Mids", IrData::IR_28_Twin_Mids_wav, IrData::IR_28_Twin_Mids_wavSize },
    };
    return entries;
}
