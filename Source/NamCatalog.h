#pragma once
#include <BinaryData.h>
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
        {  0, "Mark IIC+ Head", BinaryData::Amp_MesaMarkIIC_01_Mesa_Boogie_Mark_IIC_Head_nam, BinaryData::Amp_MesaMarkIIC_01_Mesa_Boogie_Mark_IIC_Head_namSize },
        {  1, "Morton Live", BinaryData::Amp_MesaMarkIV_01_Mark_IV_Morton_Live_nam, BinaryData::Amp_MesaMarkIV_01_Mark_IV_Morton_Live_namSize },
        {  1, "Morton Studio", BinaryData::Amp_MesaMarkIV_02_Mark_IV_Morton_Studio_nam, BinaryData::Amp_MesaMarkIV_02_Mark_IV_Morton_Studio_namSize },
        {  1, "ch2 Mudkiller", BinaryData::Amp_MesaMarkIV_03_Mark_IV_ch2_Mudkiller_nam, BinaryData::Amp_MesaMarkIV_03_Mark_IV_ch2_Mudkiller_namSize },
        {  1, "ch2", BinaryData::Amp_MesaMarkIV_04_Mark_IV_ch2_nam, BinaryData::Amp_MesaMarkIV_04_Mark_IV_ch2_namSize },
        {  1, "ch3 triode harmonics", BinaryData::Amp_MesaMarkIV_05_Mark_IV_ch3_triode_harmonics_nam, BinaryData::Amp_MesaMarkIV_05_Mark_IV_ch3_triode_harmonics_namSize },
        {  1, "ch4 pentode midgain", BinaryData::Amp_MesaMarkIV_06_Mark_IV_ch4_pentode_midgain_nam, BinaryData::Amp_MesaMarkIV_06_Mark_IV_ch4_pentode_midgain_namSize },
        {  2, "Orange Rev 2", BinaryData::Amp_MesaDualRect_01_Mesa_Boogie_Dual_Rectifier_Orange_No_nam, BinaryData::Amp_MesaDualRect_01_Mesa_Boogie_Dual_Rectifier_Orange_No_namSize },
        {  2, "Orange Rev 3", BinaryData::Amp_MesaDualRect_02_Mesa_Boogie_Dual_Rectifier_Orange_No_nam, BinaryData::Amp_MesaDualRect_02_Mesa_Boogie_Dual_Rectifier_Orange_No_namSize },
        {  3, "G CRUNCH #1", BinaryData::Amp_Peavey5150_01_5150BL_G_CRUNCH_1_nam, BinaryData::Amp_Peavey5150_01_5150BL_G_CRUNCH_1_namSize },
        {  3, "G CRUNCH #2", BinaryData::Amp_Peavey5150_02_5150BL_G_CRUNCH_2_nam, BinaryData::Amp_Peavey5150_02_5150BL_G_CRUNCH_2_namSize },
        {  3, "R GAIN #1", BinaryData::Amp_Peavey5150_03_5150BL_R_GAIN_1_nam, BinaryData::Amp_Peavey5150_03_5150BL_R_GAIN_1_namSize },
        {  3, "R GAIN #2", BinaryData::Amp_Peavey5150_04_5150BL_R_GAIN_2_nam, BinaryData::Amp_Peavey5150_04_5150BL_R_GAIN_2_namSize },
        {  3, "R GAIN #3", BinaryData::Amp_Peavey5150_05_5150BL_R_GAIN_3_nam, BinaryData::Amp_Peavey5150_05_5150BL_R_GAIN_3_namSize },
        {  4, "02 crunch no boost", BinaryData::Amp_Peavey6505_01_6505_02_crunch_no_boost_nam, BinaryData::Amp_Peavey6505_01_6505_02_crunch_no_boost_namSize },
        {  4, "04 crunch no boost", BinaryData::Amp_Peavey6505_02_6505_04_crunch_no_boost_nam, BinaryData::Amp_Peavey6505_02_6505_04_crunch_no_boost_namSize },
        {  4, "06 lead no boost", BinaryData::Amp_Peavey6505_03_6505_06_lead_no_boost_nam, BinaryData::Amp_Peavey6505_03_6505_06_lead_no_boost_namSize },
        {  4, "08 crunch no boost", BinaryData::Amp_Peavey6505_04_6505_08_crunch_no_boost_nam, BinaryData::Amp_Peavey6505_04_6505_08_crunch_no_boost_namSize },
        {  4, "10 lead no boost", BinaryData::Amp_Peavey6505_05_6505_10_lead_no_boost_nam, BinaryData::Amp_Peavey6505_05_6505_10_lead_no_boost_namSize },
        {  5, "JCM800 2203X", BinaryData::Amp_MarshallJCM800_01_JCM800_2203X_nam, BinaryData::Amp_MarshallJCM800_01_JCM800_2203X_namSize },
        {  6, "SLO-100 OD G5 (B6 M3 T6 P6 D5)", BinaryData::Amp_SoldanoSLO100_01_VA_S100_OD_G5_B6_M3_T6_P6_D5_nam, BinaryData::Amp_SoldanoSLO100_01_VA_S100_OD_G5_B6_M3_T6_P6_D5_namSize },
        {  7, "LEAD GAIN 1", BinaryData::Amp_ENGLFireball100_01_ENGL_FIREBALL_100_LEAD_GAIN_1_nam, BinaryData::Amp_ENGLFireball100_01_ENGL_FIREBALL_100_LEAD_GAIN_1_namSize },
        {  7, "LEAD GAIN 10", BinaryData::Amp_ENGLFireball100_02_ENGL_FIREBALL_100_LEAD_GAIN_10_nam, BinaryData::Amp_ENGLFireball100_02_ENGL_FIREBALL_100_LEAD_GAIN_10_namSize },
        {  7, "LEAD GAIN 2", BinaryData::Amp_ENGLFireball100_03_ENGL_FIREBALL_100_LEAD_GAIN_2_nam, BinaryData::Amp_ENGLFireball100_03_ENGL_FIREBALL_100_LEAD_GAIN_2_namSize },
        {  7, "LEAD GAIN 3", BinaryData::Amp_ENGLFireball100_04_ENGL_FIREBALL_100_LEAD_GAIN_3_nam, BinaryData::Amp_ENGLFireball100_04_ENGL_FIREBALL_100_LEAD_GAIN_3_namSize },
        {  7, "LEAD GAIN 4", BinaryData::Amp_ENGLFireball100_05_ENGL_FIREBALL_100_LEAD_GAIN_4_nam, BinaryData::Amp_ENGLFireball100_05_ENGL_FIREBALL_100_LEAD_GAIN_4_namSize },
        {  7, "LEAD GAIN 5", BinaryData::Amp_ENGLFireball100_06_ENGL_FIREBALL_100_LEAD_GAIN_5_nam, BinaryData::Amp_ENGLFireball100_06_ENGL_FIREBALL_100_LEAD_GAIN_5_namSize },
        {  7, "LEAD GAIN 6", BinaryData::Amp_ENGLFireball100_07_ENGL_FIREBALL_100_LEAD_GAIN_6_nam, BinaryData::Amp_ENGLFireball100_07_ENGL_FIREBALL_100_LEAD_GAIN_6_namSize },
        {  7, "LEAD GAIN 7", BinaryData::Amp_ENGLFireball100_08_ENGL_FIREBALL_100_LEAD_GAIN_7_nam, BinaryData::Amp_ENGLFireball100_08_ENGL_FIREBALL_100_LEAD_GAIN_7_namSize },
        {  7, "LEAD GAIN 8", BinaryData::Amp_ENGLFireball100_09_ENGL_FIREBALL_100_LEAD_GAIN_8_nam, BinaryData::Amp_ENGLFireball100_09_ENGL_FIREBALL_100_LEAD_GAIN_8_namSize },
        {  7, "LEAD GAIN 9", BinaryData::Amp_ENGLFireball100_10_ENGL_FIREBALL_100_LEAD_GAIN_9_nam, BinaryData::Amp_ENGLFireball100_10_ENGL_FIREBALL_100_LEAD_GAIN_9_namSize },
        {  8, "Diezel CH 2 Crunch 1", BinaryData::Amp_DiezelCH4_01_Diezel_CH_2_Crunch_1_nam, BinaryData::Amp_DiezelCH4_01_Diezel_CH_2_Crunch_1_namSize },
        {  8, "Diezel CH 2 Crunch 2", BinaryData::Amp_DiezelCH4_02_Diezel_CH_2_Crunch_2_nam, BinaryData::Amp_DiezelCH4_02_Diezel_CH_2_Crunch_2_namSize },
        {  8, "Diezel CH 2 Crunch 3", BinaryData::Amp_DiezelCH4_03_Diezel_CH_2_Crunch_3_nam, BinaryData::Amp_DiezelCH4_03_Diezel_CH_2_Crunch_3_namSize },
        {  8, "Diezel CH 4 Rhythm 1", BinaryData::Amp_DiezelCH4_04_Diezel_CH_4_Rhythm_1_nam, BinaryData::Amp_DiezelCH4_04_Diezel_CH_4_Rhythm_1_namSize },
        {  8, "Diezel CH 4 Rhythm 2", BinaryData::Amp_DiezelCH4_05_Diezel_CH_4_Rhythm_2_nam, BinaryData::Amp_DiezelCH4_05_Diezel_CH_4_Rhythm_2_namSize },
        {  8, "Diezel CH 4 Rhythm 3", BinaryData::Amp_DiezelCH4_06_Diezel_CH_4_Rhythm_3_nam, BinaryData::Amp_DiezelCH4_06_Diezel_CH_4_Rhythm_3_namSize },
        {  9, "p5 t5 m5 b5 g2.5", BinaryData::Amp_BognerUber_01_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g2_5_nam, BinaryData::Amp_BognerUber_01_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g2_5_namSize },
        {  9, "p5 t5 m5 b5 g5", BinaryData::Amp_BognerUber_02_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g5_nam, BinaryData::Amp_BognerUber_02_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g5_namSize },
        {  9, "p5 t5 m5 b5 g8", BinaryData::Amp_BognerUber_03_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g8_nam, BinaryData::Amp_BognerUber_03_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g8_namSize },
        {  9, "p6 t6 m4 b6 g2.5", BinaryData::Amp_BognerUber_04_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g2_5_nam, BinaryData::Amp_BognerUber_04_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g2_5_namSize },
        {  9, "p6 t6 m4 b6 g5", BinaryData::Amp_BognerUber_05_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g5_nam, BinaryData::Amp_BognerUber_05_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g5_namSize },
        {  9, "p6 t6 m4 b6 g8", BinaryData::Amp_BognerUber_06_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g8_nam, BinaryData::Amp_BognerUber_06_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g8_namSize },
        {  9, "p7 t7 m7 b7 g2.5", BinaryData::Amp_BognerUber_07_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g2_5_nam, BinaryData::Amp_BognerUber_07_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g2_5_namSize },
        {  9, "p7 t7 m7 b7 g5", BinaryData::Amp_BognerUber_08_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g5_nam, BinaryData::Amp_BognerUber_08_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g5_namSize },
        {  9, "p7 t7 m7 b7 g8", BinaryData::Amp_BognerUber_09_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g8_nam, BinaryData::Amp_BognerUber_09_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g8_namSize },
        { 10, "Blue Classic", BinaryData::Amp_BognerXTC_01_Bogner_XTC_Pandora_Blue_Classic_nam, BinaryData::Amp_BognerXTC_01_Bogner_XTC_Pandora_Blue_Classic_namSize },
        { 10, "Green Clean PreEQ B1", BinaryData::Amp_BognerXTC_02_Bogner_XTC_Pandora_Green_Clean_PreEQ_nam, BinaryData::Amp_BognerXTC_02_Bogner_XTC_Pandora_Green_Clean_PreEQ_namSize },
        { 10, "Green Clean PreEQ N", BinaryData::Amp_BognerXTC_03_Bogner_XTC_Pandora_Green_Clean_PreEQ_nam, BinaryData::Amp_BognerXTC_03_Bogner_XTC_Pandora_Green_Clean_PreEQ_namSize },
        { 10, "Red 101", BinaryData::Amp_BognerXTC_04_Bogner_XTC_Pandora_Red_101_nam, BinaryData::Amp_BognerXTC_04_Bogner_XTC_Pandora_Red_101_namSize },
        { 10, "Red Modern Higain", BinaryData::Amp_BognerXTC_05_Bogner_XTC_Pandora_Red_Modern_Higain_nam, BinaryData::Amp_BognerXTC_05_Bogner_XTC_Pandora_Red_Modern_Higain_namSize },
        { 11, "Fortin Cali DI 10", BinaryData::Amp_FortinCali50_01_Fortin_Cali_DI_10_nam, BinaryData::Amp_FortinCali50_01_Fortin_Cali_DI_10_namSize },
        { 12, "Mar4x12-CLN Homecoming", BinaryData::Amp_FortinEvilPmpkn_01_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Homec_nam, BinaryData::Amp_FortinEvilPmpkn_01_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Homec_namSize },
        { 12, "Mar4x12-CLN Jason's Settings", BinaryData::Amp_FortinEvilPmpkn_02_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Jason_nam, BinaryData::Amp_FortinEvilPmpkn_02_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Jason_namSize },
        { 12, "Mar4x12-EP Jason Chugs", BinaryData::Amp_FortinEvilPmpkn_03_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_03_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__namSize },
        { 12, "Mar4x12-EP Jason's Settings", BinaryData::Amp_FortinEvilPmpkn_04_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_04_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason__namSize },
        { 12, "Mar4x12-KK Jason Leads", BinaryData::Amp_FortinEvilPmpkn_05_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_05_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__namSize },
        { 12, "Mar4x12-KK Jason's Settings", BinaryData::Amp_FortinEvilPmpkn_06_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_06_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason__namSize },
        { 12, "Mes4x12-CLN Homecoming", BinaryData::Amp_FortinEvilPmpkn_07_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Homec_nam, BinaryData::Amp_FortinEvilPmpkn_07_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Homec_namSize },
        { 12, "Mes4x12-CLN Jason's Settings", BinaryData::Amp_FortinEvilPmpkn_08_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Jason_nam, BinaryData::Amp_FortinEvilPmpkn_08_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Jason_namSize },
        { 12, "Mes4x12-EP Jason Chugs", BinaryData::Amp_FortinEvilPmpkn_09_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_09_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__namSize },
        { 12, "Mes4x12-EP Jason's Settings", BinaryData::Amp_FortinEvilPmpkn_10_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_10_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason__namSize },
        { 12, "Mes4x12-KK Jason Leads", BinaryData::Amp_FortinEvilPmpkn_11_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_11_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__namSize },
        { 12, "Mes4x12-KK Jason's Settings", BinaryData::Amp_FortinEvilPmpkn_12_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__nam, BinaryData::Amp_FortinEvilPmpkn_12_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason__namSize },
        { 13, "YERASOV_MESHUGGAH", BinaryData::Amp_YerasovMesh_01_YERASOV_MESHUGGAH_nam, BinaryData::Amp_YerasovMesh_01_YERASOV_MESHUGGAH_namSize },
        { 14, "BRIGHT", BinaryData::Amp_RolandJC120_01_Roland_JC120_BRIGHT_nam, BinaryData::Amp_RolandJC120_01_Roland_JC120_BRIGHT_namSize },
        { 14, "CLEAN", BinaryData::Amp_RolandJC120_02_Roland_JC120_CLEAN_nam, BinaryData::Amp_RolandJC120_02_Roland_JC120_CLEAN_namSize },
        { 14, "WARM", BinaryData::Amp_RolandJC120_03_Roland_JC120_WARM_nam, BinaryData::Amp_RolandJC120_03_Roland_JC120_WARM_namSize },
        { 15, "Twin Custom1", BinaryData::Amp_FenderTwin_01_AMP_Twin_Custom1_nam, BinaryData::Amp_FenderTwin_01_AMP_Twin_Custom1_namSize },
        { 15, "Twin Custom2", BinaryData::Amp_FenderTwin_02_AMP_Twin_Custom2_nam, BinaryData::Amp_FenderTwin_02_AMP_Twin_Custom2_namSize },
        { 15, "Twin Vintage1", BinaryData::Amp_FenderTwin_03_AMP_Twin_Vintage1_nam, BinaryData::Amp_FenderTwin_03_AMP_Twin_Vintage1_namSize },
        { 15, "Twin Vintage2", BinaryData::Amp_FenderTwin_04_AMP_Twin_Vintage2_nam, BinaryData::Amp_FenderTwin_04_AMP_Twin_Vintage2_namSize },
        { 16, "Vox30 V2", BinaryData::Amp_VoxAC30_01_Vox30_V2_nam, BinaryData::Amp_VoxAC30_01_Vox30_V2_namSize },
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
        { "DemonFX TS808", BinaryData::Pedal_01_TS_DemonFX_TS_Red_II_Pedal_TS80_nam, BinaryData::Pedal_01_TS_DemonFX_TS_Red_II_Pedal_TS80_namSize },
        { "DemonFX TS9", BinaryData::Pedal_02_TS_DemonFX_TS_Red_II_Pedal_TS9_nam, BinaryData::Pedal_02_TS_DemonFX_TS_Red_II_Pedal_TS9_namSize },
        { "Fortin 33 @ 1:30", BinaryData::Pedal_03_Fortin33_Fortin_33_1_30_nam, BinaryData::Pedal_03_Fortin33_Fortin_33_1_30_namSize },
        { "Fortin Grind Boost @ 5", BinaryData::Pedal_04_FortinGrind_Fortin_Grind_Boost_Knob_at_5_nam, BinaryData::Pedal_04_FortinGrind_Fortin_Grind_Boost_Knob_at_5_namSize },
        { "Fortin Grind Boost @ 6", BinaryData::Pedal_05_FortinGrind_Fortin_Grind_Boost_Knob_at_6_nam, BinaryData::Pedal_05_FortinGrind_Fortin_Grind_Boost_Knob_at_6_namSize },
        { "Fortin Grind Boost @ 8", BinaryData::Pedal_06_FortinGrind_Fortin_Grind_Boost_Knob_at_8_nam, BinaryData::Pedal_06_FortinGrind_Fortin_Grind_Boost_Knob_at_8_namSize },
        { "Fortin Grind Boost @ 9.5", BinaryData::Pedal_07_FortinGrind_Fortin_Grind_Boost_Knob_at_9_nam, BinaryData::Pedal_07_FortinGrind_Fortin_Grind_Boost_Knob_at_9_namSize },
        { "Fortin Grind Boost @ 9", BinaryData::Pedal_08_FortinGrind_Fortin_Grind_Boost_Knob_at_9_nam, BinaryData::Pedal_08_FortinGrind_Fortin_Grind_Boost_Knob_at_9_namSize },
        { "SD-1 APP Boost-I", BinaryData::Pedal_09_SD1_APP_APP_SD1_Boost_I_nam, BinaryData::Pedal_09_SD1_APP_APP_SD1_Boost_I_namSize },
        { "SD-1 APP Boost-II", BinaryData::Pedal_10_SD1_APP_APP_SD1_Boost_II_nam, BinaryData::Pedal_10_SD1_APP_APP_SD1_Boost_II_namSize },
        { "SD-1 APP Boost-III", BinaryData::Pedal_11_SD1_APP_APP_SD1_Boost_III_nam, BinaryData::Pedal_11_SD1_APP_APP_SD1_Boost_III_namSize },
        { "SD-1 APP Drive-I", BinaryData::Pedal_12_SD1_APP_APP_SD1_Drive_I_nam, BinaryData::Pedal_12_SD1_APP_APP_SD1_Drive_I_namSize },
        { "SD-1 APP Drive-II", BinaryData::Pedal_13_SD1_APP_APP_SD1_Drive_II_nam, BinaryData::Pedal_13_SD1_APP_APP_SD1_Drive_II_namSize },
        { "SD-1 APP Drive-III", BinaryData::Pedal_14_SD1_APP_APP_SD1_Drive_III_nam, BinaryData::Pedal_14_SD1_APP_APP_SD1_Drive_III_namSize },
        { "SD-1 APP Drive-IV", BinaryData::Pedal_15_SD1_APP_APP_SD1_Drive_IV_nam, BinaryData::Pedal_15_SD1_APP_APP_SD1_Drive_IV_namSize },
        { "SD-1 APP Drive-V", BinaryData::Pedal_16_SD1_APP_APP_SD1_Drive_V_nam, BinaryData::Pedal_16_SD1_APP_APP_SD1_Drive_V_namSize },
        { "SD-1 APP Drive-VI", BinaryData::Pedal_17_SD1_APP_APP_SD1_Drive_VI_nam, BinaryData::Pedal_17_SD1_APP_APP_SD1_Drive_VI_namSize },
        { "SD-1 Classic 12 0 Clock", BinaryData::Pedal_18_SD1_Cls_BOSS_Super_Overdrive_SD_1_12_nam, BinaryData::Pedal_18_SD1_Cls_BOSS_Super_Overdrive_SD_1_12_namSize },
        { "SD-1 Classic L10 T10 D10", BinaryData::Pedal_19_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_nam, BinaryData::Pedal_19_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_namSize },
        { "SD-1 Classic L10 T5 D3", BinaryData::Pedal_20_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_nam, BinaryData::Pedal_20_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1_namSize },
        { "SD-1 Classic L6 T6 D6", BinaryData::Pedal_21_SD1_Cls_BOSS_Super_Overdrive_SD_1_L6_nam, BinaryData::Pedal_21_SD1_Cls_BOSS_Super_Overdrive_SD_1_L6_namSize },
        { "SD-1 Classic L7 T6 D8.5", BinaryData::Pedal_22_SD1_Cls_BOSS_Super_Overdrive_SD_1_L7_nam, BinaryData::Pedal_22_SD1_Cls_BOSS_Super_Overdrive_SD_1_L7_namSize },
        { "SD-1 Classic L9 T9 D9", BinaryData::Pedal_23_SD1_Cls_BOSS_Super_Overdrive_SD_1_L9_nam, BinaryData::Pedal_23_SD1_Cls_BOSS_Super_Overdrive_SD_1_L9_namSize },
        { "SD-1 Drive 3, Tone 0, Vol 5", BinaryData::Pedal_24_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_nam, BinaryData::Pedal_24_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_namSize },
        { "SD-1 Drive 3, Tone 5, Vol 5", BinaryData::Pedal_25_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_nam, BinaryData::Pedal_25_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S_namSize },
        { "Boss HM-2 (JPN) Lo=6, Hi=6, Gain=10", BinaryData::Pedal_26_HM2_Boss_HM_2_Lo_6_Hi_6_Gain_10_nam, BinaryData::Pedal_26_HM2_Boss_HM_2_Lo_6_Hi_6_Gain_10_namSize },
    };
    return entries;
}

inline const std::vector<IrEntry>& getAllIrEntries()
{
    static const std::vector<IrEntry> entries = {
        { "Mesa 4x12 OS - SM57", BinaryData::IR_01_MesaOS_SM57_wav, BinaryData::IR_01_MesaOS_SM57_wavSize },
        { "Mesa 4x12 OS - SM58", BinaryData::IR_02_MesaOS_SM58_wav, BinaryData::IR_02_MesaOS_SM58_wavSize },
        { "Mesa 4x12 OS - KSM313 Ribbon", BinaryData::IR_03_MesaOS_KSM313_wav, BinaryData::IR_03_MesaOS_KSM313_wavSize },
        { "Mesa Trad V30 - SM57 Cap (UL)", BinaryData::IR_04_MesaTrad_UL_00_wav, BinaryData::IR_04_MesaTrad_UL_00_wavSize },
        { "Mesa Trad V30 - SM57 Edge (UL)", BinaryData::IR_05_MesaTrad_UL_05_wav, BinaryData::IR_05_MesaTrad_UL_05_wavSize },
        { "Mesa Trad V30 - SM57 OA30 (LL)", BinaryData::IR_06_MesaTrad_LL_OA30_wav, BinaryData::IR_06_MesaTrad_LL_OA30_wavSize },
        { "Mesa Trad V30 - SM57 Cone (UR)", BinaryData::IR_07_MesaTrad_UR_10_wav, BinaryData::IR_07_MesaTrad_UR_10_wavSize },
        { "EVH 5150III - SM57 1.0in (UL)", BinaryData::IR_08_EVH_UL_10_wav, BinaryData::IR_08_EVH_UL_10_wavSize },
        { "EVH 5150III - SM57 1.0in (LL)", BinaryData::IR_09_EVH_LL_10_wav, BinaryData::IR_09_EVH_LL_10_wavSize },
        { "EVH 5150III - SM57 1.5in (UR)", BinaryData::IR_10_EVH_UR_15_wav, BinaryData::IR_10_EVH_UR_15_wavSize },
        { "EVH 5150III - SM57 OA30 (UL)", BinaryData::IR_11_EVH_UL_OA30_wav, BinaryData::IR_11_EVH_UL_OA30_wavSize },
        { "ENGL 4x12 - SM7+SM57 Bright", BinaryData::IR_12_ENGL_SM7_SM57_wav, BinaryData::IR_12_ENGL_SM7_SM57_wavSize },
        { "ENGL 4x12 - SM7+MD421 Smooth", BinaryData::IR_13_ENGL_SM7_MD421_wav, BinaryData::IR_13_ENGL_SM7_MD421_wavSize },
        { "ENGL 4x12 - MD421 Vintage", BinaryData::IR_14_ENGL_MD421_wav, BinaryData::IR_14_ENGL_MD421_wavSize },
        { "ENGL 4x12 - Dark", BinaryData::IR_15_ENGL_Dark_wav, BinaryData::IR_15_ENGL_Dark_wavSize },
        { "ENGL 4x12 - Telefunken Dyn", BinaryData::IR_16_ENGL_Telefunken_wav, BinaryData::IR_16_ENGL_Telefunken_wavSize },
        { "Marshall 1960 G12M - SM57 A", BinaryData::IR_17_M1960_G12M_57A_wav, BinaryData::IR_17_M1960_G12M_57A_wavSize },
        { "Marshall 1960 G12M - SM57 C", BinaryData::IR_18_M1960_G12M_57C_wav, BinaryData::IR_18_M1960_G12M_57C_wavSize },
        { "Marshall 1960 G12M - e906 A", BinaryData::IR_19_M1960_G12M_906A_wav, BinaryData::IR_19_M1960_G12M_906A_wavSize },
        { "Marshall 1960 G12M - e906 C", BinaryData::IR_20_M1960_G12M_906C_wav, BinaryData::IR_20_M1960_G12M_906C_wavSize },
        { "Marshall 1960 G12-65 (1981)", BinaryData::IR_21_M1960_G1265_wav, BinaryData::IR_21_M1960_G1265_wavSize },
        { "JC-120 Cab - C414 Cap Close", BinaryData::IR_22_JC120_C414_Cap_wav, BinaryData::IR_22_JC120_C414_Cap_wavSize },
        { "JC-120 Cab - C414 Mid Close", BinaryData::IR_23_JC120_C414_Mid_wav, BinaryData::IR_23_JC120_C414_Mid_wavSize },
        { "JC-120 Cab - C636 Cap Close", BinaryData::IR_24_JC120_C636_Cap_wav, BinaryData::IR_24_JC120_C636_Cap_wavSize },
        { "JC-120 Cab - C636 Cone Far", BinaryData::IR_25_JC120_C636_Far_wav, BinaryData::IR_25_JC120_C636_Far_wavSize },
        { "Fender Twin - Balanced", BinaryData::IR_26_Twin_Balanced_wav, BinaryData::IR_26_Twin_Balanced_wavSize },
        { "Fender Twin - Clean", BinaryData::IR_27_Twin_Clean_wav, BinaryData::IR_27_Twin_Clean_wavSize },
        { "Fender Twin - Mids", BinaryData::IR_28_Twin_Mids_wav, BinaryData::IR_28_Twin_Mids_wavSize },
    };
    return entries;
}
