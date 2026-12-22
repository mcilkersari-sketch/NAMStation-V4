cmake_minimum_required(VERSION 3.22)
project(NAMStation VERSION 4.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# ---- NeuralAmpModelerCore (cloned by GitHub Actions into Dependencies/NeuralAmpModelerCore) ----
set(NAM_CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/NeuralAmpModelerCore")
file(GLOB_RECURSE NAM_CORE_SOURCES
    "${NAM_CORE_DIR}/NAM/*.cpp"
)

add_library(NAMCoreStatic STATIC ${NAM_CORE_SOURCES})
target_include_directories(NAMCoreStatic PUBLIC
    "${NAM_CORE_DIR}"
    "${NAM_CORE_DIR}/NAM"
    "${NAM_CORE_DIR}/Dependencies/eigen"
    "${NAM_CORE_DIR}/Dependencies/nlohmann"
)
target_compile_definitions(NAMCoreStatic PUBLIC
    NAM_SAMPLE_FLOAT
)
if (MSVC)
    target_compile_options(NAMCoreStatic PRIVATE /O2 /W0 /EHsc)
endif()

# ---- Split embedded assets into 4 small targets to stay well under Windows juceaide / cmd.exe limits ----
juce_add_binary_data(NAMStationAmpsA
    NAMESPACE AmpDataA
    HEADER_NAME AmpDataA.h
    SOURCES
        NAMs/MesaMarkIIC/Amp_MesaMarkIIC_01_Mesa_Boogie_Mark_IIC_Head.nam
        NAMs/MesaMarkIV/Amp_MesaMarkIV_01_Mark_IV_Morton_Live.nam
        NAMs/MesaMarkIV/Amp_MesaMarkIV_02_Mark_IV_Morton_Studio.nam
        NAMs/MesaMarkIV/Amp_MesaMarkIV_03_Mark_IV_ch2_Mudkiller.nam
        NAMs/MesaMarkIV/Amp_MesaMarkIV_04_Mark_IV_ch2.nam
        NAMs/MesaMarkIV/Amp_MesaMarkIV_05_Mark_IV_ch3_triode_harmonics.nam
        NAMs/MesaMarkIV/Amp_MesaMarkIV_06_Mark_IV_ch4_pentode_midgain.nam
        NAMs/MesaDualRect/Amp_MesaDualRect_01_Mesa_Boogie_Dual_Rectifier_Orange_No.nam
        NAMs/MesaDualRect/Amp_MesaDualRect_02_Mesa_Boogie_Dual_Rectifier_Orange_No.nam
        NAMs/Peavey5150/Amp_Peavey5150_01_5150BL_G_CRUNCH_1.nam
        NAMs/Peavey5150/Amp_Peavey5150_02_5150BL_G_CRUNCH_2.nam
        NAMs/Peavey5150/Amp_Peavey5150_03_5150BL_R_GAIN_1.nam
        NAMs/Peavey5150/Amp_Peavey5150_04_5150BL_R_GAIN_2.nam
        NAMs/Peavey5150/Amp_Peavey5150_05_5150BL_R_GAIN_3.nam
        NAMs/Peavey6505/Amp_Peavey6505_01_6505_02_crunch_no_boost.nam
        NAMs/Peavey6505/Amp_Peavey6505_02_6505_04_crunch_no_boost.nam
        NAMs/Peavey6505/Amp_Peavey6505_03_6505_06_lead_no_boost.nam
        NAMs/Peavey6505/Amp_Peavey6505_04_6505_08_crunch_no_boost.nam
        NAMs/Peavey6505/Amp_Peavey6505_05_6505_10_lead_no_boost.nam
        NAMs/MarshallJCM800/Amp_MarshallJCM800_01_JCM800_2203X.nam
        NAMs/SoldanoSLO100/Amp_SoldanoSLO100_01_VA_S100_OD_G5_B6_M3_T6_P6_D5.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_01_ENGL_FIREBALL_100_LEAD_GAIN_1.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_02_ENGL_FIREBALL_100_LEAD_GAIN_10.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_03_ENGL_FIREBALL_100_LEAD_GAIN_2.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_04_ENGL_FIREBALL_100_LEAD_GAIN_3.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_05_ENGL_FIREBALL_100_LEAD_GAIN_4.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_06_ENGL_FIREBALL_100_LEAD_GAIN_5.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_07_ENGL_FIREBALL_100_LEAD_GAIN_6.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_08_ENGL_FIREBALL_100_LEAD_GAIN_7.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_09_ENGL_FIREBALL_100_LEAD_GAIN_8.nam
        NAMs/ENGLFireball100/Amp_ENGLFireball100_10_ENGL_FIREBALL_100_LEAD_GAIN_9.nam
        NAMs/DiezelCH4/Amp_DiezelCH4_01_Diezel_CH_2_Crunch_1.nam
        NAMs/DiezelCH4/Amp_DiezelCH4_02_Diezel_CH_2_Crunch_2.nam
        NAMs/DiezelCH4/Amp_DiezelCH4_03_Diezel_CH_2_Crunch_3.nam
        NAMs/DiezelCH4/Amp_DiezelCH4_04_Diezel_CH_4_Rhythm_1.nam
        NAMs/DiezelCH4/Amp_DiezelCH4_05_Diezel_CH_4_Rhythm_2.nam
)

juce_add_binary_data(NAMStationAmpsB
    NAMESPACE AmpDataB
    HEADER_NAME AmpDataB.h
    SOURCES
        NAMs/DiezelCH4/Amp_DiezelCH4_06_Diezel_CH_4_Rhythm_3.nam
        NAMs/BognerUber/Amp_BognerUber_01_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g2_5.nam
        NAMs/BognerUber/Amp_BognerUber_02_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g5.nam
        NAMs/BognerUber/Amp_BognerUber_03_MS_NAM_Bgnr_Uber_p5_t5_m5_b5_g8.nam
        NAMs/BognerUber/Amp_BognerUber_04_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g2_5.nam
        NAMs/BognerUber/Amp_BognerUber_05_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g5.nam
        NAMs/BognerUber/Amp_BognerUber_06_MS_NAM_Bgnr_Uber_p6_t6_m4_b6_g8.nam
        NAMs/BognerUber/Amp_BognerUber_07_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g2_5.nam
        NAMs/BognerUber/Amp_BognerUber_08_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g5.nam
        NAMs/BognerUber/Amp_BognerUber_09_MS_NAM_Bgnr_Uber_p7_t7_m7_b7_g8.nam
        NAMs/BognerXTC/Amp_BognerXTC_01_Bogner_XTC_Pandora_Blue_Classic.nam
        NAMs/BognerXTC/Amp_BognerXTC_02_Bogner_XTC_Pandora_Green_Clean_PreEQ.nam
        NAMs/BognerXTC/Amp_BognerXTC_03_Bogner_XTC_Pandora_Green_Clean_PreEQ.nam
        NAMs/BognerXTC/Amp_BognerXTC_04_Bogner_XTC_Pandora_Red_101.nam
        NAMs/BognerXTC/Amp_BognerXTC_05_Bogner_XTC_Pandora_Red_Modern_Higain.nam
        NAMs/FortinCali50/Amp_FortinCali50_01_Fortin_Cali_DI_10.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_01_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Homec.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_02_AMP_FRTN_EVL_PMPKN_Mar4x12_CLN_Jason.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_03_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_04_AMP_FRTN_EVL_PMPKN_Mar4x12_EP_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_05_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_06_AMP_FRTN_EVL_PMPKN_Mar4x12_KK_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_07_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Homec.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_08_AMP_FRTN_EVL_PMPKN_Mes4x12_CLN_Jason.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_09_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_10_AMP_FRTN_EVL_PMPKN_Mes4x12_EP_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_11_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason_.nam
        NAMs/FortinEvilPmpkn/Amp_FortinEvilPmpkn_12_AMP_FRTN_EVL_PMPKN_Mes4x12_KK_Jason_.nam
        NAMs/YerasovMesh/Amp_YerasovMesh_01_YERASOV_MESHUGGAH.nam
        NAMs/RolandJC120/Amp_RolandJC120_01_Roland_JC120_BRIGHT.nam
        NAMs/RolandJC120/Amp_RolandJC120_02_Roland_JC120_CLEAN.nam
        NAMs/RolandJC120/Amp_RolandJC120_03_Roland_JC120_WARM.nam
        NAMs/FenderTwin/Amp_FenderTwin_01_AMP_Twin_Custom1.nam
        NAMs/FenderTwin/Amp_FenderTwin_02_AMP_Twin_Custom2.nam
        NAMs/FenderTwin/Amp_FenderTwin_03_AMP_Twin_Vintage1.nam
        NAMs/FenderTwin/Amp_FenderTwin_04_AMP_Twin_Vintage2.nam
        NAMs/VoxAC30/Amp_VoxAC30_01_Vox30_V2.nam
)

juce_add_binary_data(NAMStationPedals
    NAMESPACE PedalData
    HEADER_NAME PedalData.h
    SOURCES
        Pedals/Pedal_01_TS_DemonFX_TS_Red_II_Pedal_TS80.nam
        Pedals/Pedal_02_TS_DemonFX_TS_Red_II_Pedal_TS9.nam
        Pedals/Pedal_03_Fortin33_Fortin_33_1_30.nam
        Pedals/Pedal_04_FortinGrind_Fortin_Grind_Boost_Knob_at_5.nam
        Pedals/Pedal_05_FortinGrind_Fortin_Grind_Boost_Knob_at_6.nam
        Pedals/Pedal_06_FortinGrind_Fortin_Grind_Boost_Knob_at_8.nam
        Pedals/Pedal_07_FortinGrind_Fortin_Grind_Boost_Knob_at_9.nam
        Pedals/Pedal_08_FortinGrind_Fortin_Grind_Boost_Knob_at_9.nam
        Pedals/Pedal_09_SD1_APP_APP_SD1_Boost_I.nam
        Pedals/Pedal_10_SD1_APP_APP_SD1_Boost_II.nam
        Pedals/Pedal_11_SD1_APP_APP_SD1_Boost_III.nam
        Pedals/Pedal_12_SD1_APP_APP_SD1_Drive_I.nam
        Pedals/Pedal_13_SD1_APP_APP_SD1_Drive_II.nam
        Pedals/Pedal_14_SD1_APP_APP_SD1_Drive_III.nam
        Pedals/Pedal_15_SD1_APP_APP_SD1_Drive_IV.nam
        Pedals/Pedal_16_SD1_APP_APP_SD1_Drive_V.nam
        Pedals/Pedal_17_SD1_APP_APP_SD1_Drive_VI.nam
        Pedals/Pedal_18_SD1_Cls_BOSS_Super_Overdrive_SD_1_12.nam
        Pedals/Pedal_19_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1.nam
        Pedals/Pedal_20_SD1_Cls_BOSS_Super_Overdrive_SD_1_L1.nam
        Pedals/Pedal_21_SD1_Cls_BOSS_Super_Overdrive_SD_1_L6.nam
        Pedals/Pedal_22_SD1_Cls_BOSS_Super_Overdrive_SD_1_L7.nam
        Pedals/Pedal_23_SD1_Cls_BOSS_Super_Overdrive_SD_1_L9.nam
        Pedals/Pedal_24_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S.nam
        Pedals/Pedal_25_SD1_Cls_DRPS_BOSS_Super_Over_Drive_S.nam
        Pedals/Pedal_26_HM2_Boss_HM_2_Lo_6_Hi_6_Gain_10.nam
)

juce_add_binary_data(NAMStationIRs
    NAMESPACE IrData
    HEADER_NAME IrData.h
    SOURCES
        IRs/IR_01_MesaOS_SM57.wav
        IRs/IR_02_MesaOS_SM58.wav
        IRs/IR_03_MesaOS_KSM313.wav
        IRs/IR_04_MesaTrad_UL_00.wav
        IRs/IR_05_MesaTrad_UL_05.wav
        IRs/IR_06_MesaTrad_LL_OA30.wav
        IRs/IR_07_MesaTrad_UR_10.wav
        IRs/IR_08_EVH_UL_10.wav
        IRs/IR_09_EVH_LL_10.wav
        IRs/IR_10_EVH_UR_15.wav
        IRs/IR_11_EVH_UL_OA30.wav
        IRs/IR_12_ENGL_SM7_SM57.wav
        IRs/IR_13_ENGL_SM7_MD421.wav
        IRs/IR_14_ENGL_MD421.wav
        IRs/IR_15_ENGL_Dark.wav
        IRs/IR_16_ENGL_Telefunken.wav
        IRs/IR_17_M1960_G12M_57A.wav
        IRs/IR_18_M1960_G12M_57C.wav
        IRs/IR_19_M1960_G12M_906A.wav
        IRs/IR_20_M1960_G12M_906C.wav
        IRs/IR_21_M1960_G1265.wav
        IRs/IR_22_JC120_C414_Cap.wav
        IRs/IR_23_JC120_C414_Mid.wav
        IRs/IR_24_JC120_C636_Cap.wav
        IRs/IR_25_JC120_C636_Far.wav
        IRs/IR_26_Twin_Balanced.wav
        IRs/IR_27_Twin_Clean.wav
        IRs/IR_28_Twin_Mids.wav
)

juce_add_plugin(NAMStation
    COMPANY_NAME "NAMStation"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE NmSt
    PLUGIN_CODE NmS4
    FORMATS VST3
    PRODUCT_NAME "NAMStation"
)

juce_generate_juce_header(NAMStation)

target_sources(NAMStation PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
    Source/NamCatalog.h
)

target_compile_definitions(NAMStation PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    NAM_SAMPLE_FLOAT
)

target_link_libraries(NAMStation PRIVATE
    NAMStationAmpsA
    NAMStationAmpsB
    NAMStationPedals
    NAMStationIRs
    NAMCoreStatic
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
)

# Keep all NeuralAmpModelerCore static self-registering architecture parsers
# (WaveNet, SlimmableContainer/A2, LSTM, ConvNet, Sequential, Linear)
if (MSVC)
    target_link_options(NAMStation_VST3 PRIVATE "/WHOLEARCHIVE:$<TARGET_FILE:NAMCoreStatic>")
endif()
