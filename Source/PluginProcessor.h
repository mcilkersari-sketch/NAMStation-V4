#pragma once

#include <JuceHeader.h>
#include "NamCatalog.h"
#include "NAM/get_dsp.h"

#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <vector>

struct AmpPreset
{
    const char* name;
    int varIndex;
    int pedalIndex;   // 0 = Off (Bypass), 1..N = getAllPedalEntries()[idx-1]
    float pedalLvlDb;
    float gainDb;
    float ng;
    float eq80;
    float eq240;
    float eq750;
    float eq2200;
    float eq6600;
    bool eqOn;
};

struct FastBiquad
{
    double b0 = 1.0, b1 = 0.0, b2 = 0.0;
    double a1 = 0.0, a2 = 0.0;
    double z1 = 0.0, z2 = 0.0;

    void reset() noexcept { z1 = 0.0; z2 = 0.0; }

    void setPeak (double fc, double q, double db, double sr) noexcept
    {
        fc = juce::jlimit (20.0, sr * 0.45, fc);
        q  = juce::jlimit (0.1, 12.0, q);
        const double A = std::pow (10.0, db * 0.025);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * fc / sr;
        const double cw = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * q);
        const double a0 = 1.0 + alpha / A;
        b0 = (1.0 + alpha * A) / a0;
        b1 = (-2.0 * cw) / a0;
        b2 = (1.0 - alpha * A) / a0;
        a1 = (-2.0 * cw) / a0;
        a2 = (1.0 - alpha / A) / a0;
    }

    void setHighShelf (double fc, double q, double db, double sr) noexcept
    {
        fc = juce::jlimit (20.0, sr * 0.45, fc);
        const double A = std::pow (10.0, db * 0.025);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * fc / sr;
        const double cw = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * q);
        const double sqA = 2.0 * std::sqrt (A) * alpha;
        const double a0 = (A + 1.0) - (A - 1.0) * cw + sqA;
        b0 = (A * ((A + 1.0) + (A - 1.0) * cw + sqA)) / a0;
        b1 = (-2.0 * A * ((A - 1.0) + (A + 1.0) * cw)) / a0;
        b2 = (A * ((A + 1.0) + (A - 1.0) * cw - sqA)) / a0;
        a1 = (2.0 * ((A - 1.0) - (A + 1.0) * cw)) / a0;
        a2 = ((A + 1.0) - (A - 1.0) * cw - sqA) / a0;
    }

    void setHighPass (double fc, double q, double sr) noexcept
    {
        fc = juce::jlimit (20.0, sr * 0.45, fc);
        q  = juce::jlimit (0.3, 4.0, q);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * fc / sr;
        const double cw = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * q);
        const double a0 = 1.0 + alpha;
        b0 = ((1.0 + cw) * 0.5) / a0;
        b1 = (-(1.0 + cw)) / a0;
        b2 = ((1.0 + cw) * 0.5) / a0;
        a1 = (-2.0 * cw) / a0;
        a2 = (1.0 - alpha) / a0;
    }

    void setLowPass (double fc, double q, double sr) noexcept
    {
        fc = juce::jlimit (200.0, sr * 0.47, fc);
        q  = juce::jlimit (0.3, 4.0, q);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * fc / sr;
        const double cw = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * q);
        const double a0 = 1.0 + alpha;
        b0 = ((1.0 - cw) * 0.5) / a0;
        b1 = (1.0 - cw) / a0;
        b2 = ((1.0 - cw) * 0.5) / a0;
        a1 = (-2.0 * cw) / a0;
        a2 = (1.0 - alpha) / a0;
    }

    inline float process (float x) noexcept
    {
        const double y = b0 * static_cast<double> (x) + z1;
        z1 = b1 * static_cast<double> (x) - a1 * y + z2;
        z2 = b2 * static_cast<double> (x) - a2 * y;
        return static_cast<float> (y);
    }
};

class NAMStationAudioProcessor : public juce::AudioProcessor
{
public:
    NAMStationAudioProcessor();
    ~NAMStationAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "NAMStation"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Embedded NAM Amp Head selection
    void selectEmbeddedModel (int ampIndex, int varIndex);
    void stepAmp (int delta);
    void stepVariation (int delta);

    // Pre-Amp Boost / OD / Distortion Pedal slot (0 = Off/Bypass, 1..N = embedded pedals)
    void selectPedal (int newPedalIndex);
    void stepPedal (int delta);
    int getPedalIndex() const noexcept { return pedalIndex; }
    int getPedalCount() const;
    juce::String getCurrentPedalName() const;

    // External .nam head loader (overrides embedded head while loaded)
    void loadExternalNam (const juce::File& file);
    void clearExternalNam();
    bool isUsingExternalNam() const noexcept { return usingExternalNam.load(); }
    juce::String getExternalNamName() const { return externalNamName; }

    int getAmpIndex() const noexcept { return ampIndex; }
    int getVarIndex() const noexcept { return varIndex; }

    // Per-amp iconic Thrash presets
    void applyPreset (int newPresetIndex);
    void stepPreset (int delta);
    int getPresetIndex() const noexcept { return presetIndex; }
    int getPresetCount() const;
    juce::String getCurrentPresetName() const;
    static std::vector<AmpPreset> getPresetsForAmp (int ampIdx);

    int getVariationCount() const;
    juce::String getCurrentAmpName() const;
    juce::String getCurrentVarLabel() const;
    juce::String getStatusText() const { return statusText; }

    // Built-in (0 = Off, 1..N = curated embedded IRs) + External WAV IR Loaders
    void selectEmbeddedIrLeft (int irIdx);
    void selectEmbeddedIrRight (int irIdx);
    void loadIrLeft (const juce::File& file);
    void clearIrLeft();
    void loadIrRight (const juce::File& file);
    void clearIrRight();
    int getEmbeddedIrIndexL() const noexcept { return irIndexL; }
    int getEmbeddedIrIndexR() const noexcept { return irIndexR; }
    bool isUsingExternalIrL() const noexcept { return usingExtIrL; }
    bool isUsingExternalIrR() const noexcept { return usingExtIrR; }
    juce::String getIrNameLeft() const  { return irNameL; }
    juce::String getIrNameRight() const { return irNameR; }

    // Live meters
    std::atomic<float> meterIn { 0.0f };
    std::atomic<float> meterOutL { 0.0f };
    std::atomic<float> meterOutR { 0.0f };
    std::atomic<bool>  meterGateOpen { true };

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    static float computeLoudnessMakeupLin (const juce::String& jsonText) noexcept;
    std::unique_ptr<nam::DSP> loadNamFromFile (const juce::File& file, float& outMakeupLin);
    std::unique_ptr<nam::DSP> loadEmbeddedBytes (const char* data, int size, const juce::String& cacheName, float& outMakeupLin);

    double currentSR = 48000.0;
    int currentBlockSize = 512;

    // Active NAM head
    std::mutex modelMutex;
    std::unique_ptr<nam::DSP> activeModel;
    std::vector<NAM_SAMPLE> scratchIn, scratchOut;
    float modelMakeupLin = 1.0f;

    // Active Pre-Amp Pedal NAM
    std::mutex pedalMutex;
    std::unique_ptr<nam::DSP> activePedal;
    std::vector<NAM_SAMPLE> pedalOut;
    int pedalIndex = 0; // 0 = Bypass

    int ampIndex = 0;   // Default: Mesa Boogie Mark IIC+
    int varIndex = 0;
    int presetIndex = 0;
    std::atomic<bool> usingExternalNam { false };
    juce::String externalNamPath;
    juce::String externalNamName { "None (Using Embedded)" };
    juce::String statusText { "Loading..." };

    // L / R WAV IR convolution (embedded or external)
    juce::dsp::Convolution cabConvL;
    juce::dsp::Convolution cabConvR;
    std::atomic<bool> irLoadedL { false };
    std::atomic<bool> irLoadedR { false };
    int irIndexL = 0; // 0 = Off (Bypass), 1..N = embedded IR
    int irIndexR = 0;
    bool usingExtIrL = false;
    bool usingExtIrR = false;
    juce::String irPathL, irPathR;
    juce::String irNameL { "Off (Bypass)" };
    juce::String irNameR { "Off (Bypass)" };

    // IR R fine phase-alignment delay buffer (0..5 ms)
    std::vector<float> irPhaseBuf;
    size_t irPhasePos = 0;

    // 5-Band Mesa Mark EQ & Doubler tilt
    FastBiquad eq80, eq240, eq750, eq2200, eq6600;
    FastBiquad dblTilt;

    // Post-Cab EQ (HPF + LPF + 2x Parametric Bell per stereo channel)
    FastBiquad hpfL, hpfR, lpfL, lpfR;
    FastBiquad bell1L, bell1R, bell2L, bell2R;

    // Noise Gate
    float ngEnv = 0.0f, ngGain = 1.0f;
    int ngHoldCnt = 0;

    // DC Blocker
    float dcX1L = 0.0f, dcY1L = 0.0f;
    float dcX1R = 0.0f, dcY1R = 0.0f;
    float dcR = 0.998f;

    // Smoothing
    float smMaster = 1.0f;

    // Stereo Doubler buffer
    std::vector<float> dblBuf;
    size_t dblPos = 0;
    double dblLfoPhase = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NAMStationAudioProcessor)
};
