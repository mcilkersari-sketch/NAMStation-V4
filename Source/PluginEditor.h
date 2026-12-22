#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class NAMStationAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    explicit NAMStationAudioProcessorEditor (NAMStationAudioProcessor&);
    ~NAMStationAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void setupHSlider (juce::Slider& s, juce::Label& l, const juce::String& text, const juce::String& suffix = "");
    void setupVSlider (juce::Slider& s, juce::Label& l, const juce::String& text);
    void updateSelectionLabels();
    void updateIrUi();

    NAMStationAudioProcessor& processor;

    // Amp & Variation arrow selectors (< / >) + External .nam Head Loader
    juce::TextButton ampPrevBtn { "<" }, ampNextBtn { ">" };
    juce::Label ampNameLbl;
    juce::TextButton varPrevBtn { "<" }, varNextBtn { ">" };
    juce::Label varNameLbl;
    juce::Label modelStatusLbl;

    juce::TextButton loadNamBtn { "Load External .nam" };
    juce::TextButton clearNamBtn { "Clear" };
    juce::Label extNamStatus;

    // Pre-Amp Boost / OD / Distortion Pedal slot (Pedal On toggle + < / > + Pedal Level slider)
    juce::ToggleButton pedalOnBtn { "Pedal On" };
    juce::TextButton pedalPrevBtn { "<" }, pedalNextBtn { ">" };
    juce::Label pedalNameLbl;
    juce::Slider pedalLvlSlider;
    juce::Label  pedalLvlLbl;

    // Horizontal core sliders (ZERO rotary knobs!)
    juce::Slider inputSlider, ngSlider, gainSlider, outputSlider, panSlider;
    juce::Label  inputLbl,    ngLbl,    gainLbl,    outputLbl,    panLbl;

    // 5-Band Mesa Mark Graphic EQ (vertical sliders)
    juce::ToggleButton eqOnBtn { "EQ On" };
    juce::Slider eq80, eq240, eq750, eq2200, eq6600;
    juce::Label  eq80L, eq240L, eq750L, eq2200L, eq6600L;

    // Simple Post-Cab EQ (HPF / LPF / 2x Parametric Bell)
    juce::ToggleButton postEqOnBtn { "Post-EQ On" };
    juce::Slider hpfSlider, lpfSlider;
    juce::Label  hpfLbl,    lpfLbl;
    juce::Slider b1FreqSlider, b1GainSlider, b1QSlider;
    juce::Label  b1FreqLbl,    b1GainLbl,    b1QLbl;
    juce::Slider b2FreqSlider, b2GainSlider, b2QSlider;
    juce::Label  b2FreqLbl,    b2GainLbl,    b2QLbl;

    // Stereo / Doubler
    juce::ComboBox stereoBox;
    juce::ToggleButton doublerBtn { "Doubler" };
    juce::Slider dblDelaySlider;
    juce::Label  dblDelayLbl;

    // Built-in IR dropdowns (ComboBox) + External .wav Loaders
    juce::ComboBox irBoxL, irBoxR;
    juce::TextButton loadIrLBtn { "Load IR L (.wav)" }, clearIrLBtn { "Clear" };
    juce::TextButton loadIrRBtn { "Load IR R (.wav)" }, clearIrRBtn { "Clear" };
    juce::Label irLStatus, irRStatus;
    juce::Slider irVolLSlider, irVolRSlider, irMixSlider;
    juce::Label  irVolLLbl,    irVolRLbl,    irMixLbl;
    juce::ToggleButton irPhaseRBtn { "IR R Phase Flip (180)" };
    juce::Slider irDelayRSlider;
    juce::Label  irDelayRLbl;

    // APVTS attachments
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ButtonAtt> pedalOnAtt;
    std::unique_ptr<SliderAtt> inputAtt, ngAtt, pedalLvlAtt, gainAtt, outputAtt, panAtt;
    std::unique_ptr<ButtonAtt> eqOnAtt;
    std::unique_ptr<SliderAtt> eq80Att, eq240Att, eq750Att, eq2200Att, eq6600Att;
    std::unique_ptr<ButtonAtt> postEqOnAtt;
    std::unique_ptr<SliderAtt> hpfAtt, lpfAtt;
    std::unique_ptr<SliderAtt> b1FreqAtt, b1GainAtt, b1QAtt;
    std::unique_ptr<SliderAtt> b2FreqAtt, b2GainAtt, b2QAtt;
    std::unique_ptr<ComboAtt>  stereoAtt;
    std::unique_ptr<ButtonAtt> doublerAtt;
    std::unique_ptr<SliderAtt> dblDelayAtt;
    std::unique_ptr<SliderAtt> irVolLAtt, irVolRAtt, irMixAtt;
    std::unique_ptr<ButtonAtt> irPhaseRAtt;
    std::unique_ptr<SliderAtt> irDelayRAtt;

    std::unique_ptr<juce::FileChooser> fileChooser;

    float dispIn = 0.0f, dispOutL = 0.0f, dispOutR = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NAMStationAudioProcessorEditor)
};
