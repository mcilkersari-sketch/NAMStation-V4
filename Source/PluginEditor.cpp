#include "PluginEditor.h"

static void styleArrowBtn (juce::TextButton& b)
{
    b.setColour (juce::TextButton::buttonColourId,  juce::Colour (0xff262c38));
    b.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffffb84d));
}

static void styleValueLabel (juce::Label& l, juce::Colour c = juce::Colours::white)
{
    l.setJustificationType (juce::Justification::centredLeft);
    l.setFont (juce::Font (13.0f, juce::Font::bold));
    l.setColour (juce::Label::backgroundColourId, juce::Colour (0xff0e1218));
    l.setColour (juce::Label::outlineColourId,    juce::Colour (0xff31394a));
    l.setColour (juce::Label::textColourId,       c);
}

static void populateIrCombo (juce::ComboBox& box)
{
    box.clear (juce::dontSendNotification);
    box.addItem ("Off (Bypass)", 1);
    const auto& irs = getAllIrEntries();
    for (int i = 0; i < static_cast<int> (irs.size()); ++i)
        box.addItem (irs[static_cast<size_t> (i)].label, i + 2);
}

NAMStationAudioProcessorEditor::NAMStationAudioProcessorEditor (NAMStationAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (1060, 740);

    // ---- Amp / Variation / Preset / Pedal arrow selectors ----
    for (auto* b : { &ampPrevBtn, &ampNextBtn, &varPrevBtn, &varNextBtn,
                     &presetPrevBtn, &presetNextBtn, &pedalPrevBtn, &pedalNextBtn })
    {
        styleArrowBtn (*b);
        addAndMakeVisible (*b);
    }

    styleValueLabel (ampNameLbl,    juce::Colour (0xffffb84d));
    styleValueLabel (varNameLbl,    juce::Colour (0xffe6edf3));
    styleValueLabel (presetNameLbl, juce::Colour (0xff7ee787));
    styleValueLabel (pedalNameLbl,  juce::Colour (0xffff8b66));
    addAndMakeVisible (ampNameLbl);
    addAndMakeVisible (varNameLbl);
    addAndMakeVisible (presetNameLbl);
    addAndMakeVisible (pedalNameLbl);

    ampPrevBtn.onClick    = [this] { processor.stepAmp (-1);       updateSelectionLabels(); };
    ampNextBtn.onClick    = [this] { processor.stepAmp (+1);       updateSelectionLabels(); };
    varPrevBtn.onClick    = [this] { processor.stepVariation (-1); updateSelectionLabels(); };
    varNextBtn.onClick    = [this] { processor.stepVariation (+1); updateSelectionLabels(); };
    presetPrevBtn.onClick = [this] { processor.stepPreset (-1);    updateSelectionLabels(); };
    presetNextBtn.onClick = [this] { processor.stepPreset (+1);    updateSelectionLabels(); };
    pedalPrevBtn.onClick  = [this] { processor.stepPedal (-1);     updateSelectionLabels(); };
    pedalNextBtn.onClick  = [this] { processor.stepPedal (+1);     updateSelectionLabels(); };

    modelStatusLbl.setFont (juce::Font (11.5f));
    modelStatusLbl.setColour (juce::Label::textColourId, juce::Colour (0xff9aa6b2));
    modelStatusLbl.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (modelStatusLbl);

    // External .nam Head Loader
    addAndMakeVisible (loadNamBtn);
    addAndMakeVisible (clearNamBtn);
    extNamStatus.setFont (juce::Font (11.5f));
    extNamStatus.setColour (juce::Label::textColourId, juce::Colour (0xff9ad1ff));
    addAndMakeVisible (extNamStatus);

    loadNamBtn.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser> ("Select External NAM Amp Head", juce::File{}, "*.nam");
        fileChooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                                  [this] (const juce::FileChooser& fc)
                                  {
                                      auto f = fc.getResult();
                                      if (f.existsAsFile())
                                      {
                                          processor.loadExternalNam (f);
                                          updateSelectionLabels();
                                      }
                                  });
    };
    clearNamBtn.onClick = [this] { processor.clearExternalNam(); updateSelectionLabels(); };

    // ---- ALL HORIZONTAL SLIDERS (Zero rotary knobs) ----
    setupHSlider (pedalLvlSlider, pedalLvlLbl, "PEDAL LEVEL", " dB");
    setupHSlider (inputSlider,    inputLbl,    "INPUT",       " dB");
    setupHSlider (ngSlider,       ngLbl,       "GATE (0=Off)");
    setupHSlider (gainSlider,     gainLbl,     "PRE-GAIN",    " dB");
    setupHSlider (outputSlider,   outputLbl,   "OUTPUT",      " dB");
    setupHSlider (panSlider,      panLbl,      "PAN",         " %");
    setupHSlider (dblDelaySlider, dblDelayLbl, "DBL DELAY",   " ms");

    setupHSlider (irVolLSlider,   irVolLLbl,   "IR L VOL",    " %");
    setupHSlider (irVolRSlider,   irVolRLbl,   "IR R VOL",    " %");
    setupHSlider (irMixSlider,    irMixLbl,    "IR L/R MIX",  " %");
    setupHSlider (irDelayRSlider, irDelayRLbl, "IR R DELAY",  " ms");

    irMixSlider.onValueChange = [this] { updateIrUi(); };

    // ---- 5-Band Mesa Mark Graphic EQ ----
    addAndMakeVisible (eqOnBtn);
    eqOnBtn.setColour (juce::ToggleButton::textColourId, juce::Colours::white);
    setupVSlider (eq80,   eq80L,   "80");
    setupVSlider (eq240,  eq240L,  "240");
    setupVSlider (eq750,  eq750L,  "750");
    setupVSlider (eq2200, eq2200L, "2.2k");
    setupVSlider (eq6600, eq6600L, "6.6k");

    // ---- Simple Post-Cab EQ (HPF + LPF + 2x Parametric Bell) ----
    addAndMakeVisible (postEqOnBtn);
    postEqOnBtn.setColour (juce::ToggleButton::textColourId, juce::Colours::white);
    setupHSlider (hpfSlider,    hpfLbl,    "HPF",      " Hz");
    setupHSlider (lpfSlider,    lpfLbl,    "LPF",      " Hz");
    setupHSlider (b1FreqSlider, b1FreqLbl, "B1 FREQ",  " Hz");
    setupHSlider (b1GainSlider, b1GainLbl, "B1 GAIN",  " dB");
    setupHSlider (b1QSlider,    b1QLbl,    "B1 Q");
    setupHSlider (b2FreqSlider, b2FreqLbl, "B2 FREQ",  " Hz");
    setupHSlider (b2GainSlider, b2GainLbl, "B2 GAIN",  " dB");
    setupHSlider (b2QSlider,    b2QLbl,    "B2 Q");

    // ---- Stereo / Doubler ----
    stereoBox.addItem ("MONO", 1);
    stereoBox.addItem ("STEREO", 2);
    addAndMakeVisible (stereoBox);
    addAndMakeVisible (doublerBtn);
    doublerBtn.setColour (juce::ToggleButton::textColourId, juce::Colours::white);

    // ---- Built-in IR Dropdowns (ComboBox) + External .wav Loaders ----
    populateIrCombo (irBoxL);
    populateIrCombo (irBoxR);
    addAndMakeVisible (irBoxL);
    addAndMakeVisible (irBoxR);

    irBoxL.onChange = [this]
    {
        const int idx = irBoxL.getSelectedId() - 1; // 0 = Off, 1..N = embedded IR
        if (idx >= 0)
        {
            processor.selectEmbeddedIrLeft (idx);
            updateIrUi();
        }
    };
    irBoxR.onChange = [this]
    {
        const int idx = irBoxR.getSelectedId() - 1;
        if (idx >= 0)
        {
            processor.selectEmbeddedIrRight (idx);
            updateIrUi();
        }
    };

    addAndMakeVisible (loadIrLBtn);
    addAndMakeVisible (clearIrLBtn);
    addAndMakeVisible (loadIrRBtn);
    addAndMakeVisible (clearIrRBtn);
    addAndMakeVisible (irLStatus);
    addAndMakeVisible (irRStatus);
    addAndMakeVisible (irPhaseRBtn);
    irPhaseRBtn.setColour (juce::ToggleButton::textColourId, juce::Colours::white);

    irLStatus.setFont (juce::Font (11.5f));
    irRStatus.setFont (juce::Font (11.5f));
    irLStatus.setColour (juce::Label::textColourId, juce::Colour (0xff9ad1ff));
    irRStatus.setColour (juce::Label::textColourId, juce::Colour (0xff9ad1ff));

    loadIrLBtn.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser> ("Select IR L (.wav)", juce::File{}, "*.wav");
        fileChooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                                  [this] (const juce::FileChooser& fc)
                                  {
                                      auto f = fc.getResult();
                                      if (f.existsAsFile()) { processor.loadIrLeft (f); updateIrUi(); }
                                  });
    };
    clearIrLBtn.onClick = [this] { processor.clearIrLeft(); updateIrUi(); };

    loadIrRBtn.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser> ("Select IR R (.wav)", juce::File{}, "*.wav");
        fileChooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                                  [this] (const juce::FileChooser& fc)
                                  {
                                      auto f = fc.getResult();
                                      if (f.existsAsFile()) { processor.loadIrRight (f); updateIrUi(); }
                                  });
    };
    clearIrRBtn.onClick = [this] { processor.clearIrRight(); updateIrUi(); };

    // ---- APVTS Attachments (29 parameters, exact 1:1 with PluginProcessor.cpp) ----
    auto& a = processor.apvts;
    inputAtt    = std::make_unique<SliderAtt> (a, "input",    inputSlider);
    ngAtt       = std::make_unique<SliderAtt> (a, "ng",       ngSlider);
    pedalLvlAtt = std::make_unique<SliderAtt> (a, "pedalLvl", pedalLvlSlider);
    gainAtt     = std::make_unique<SliderAtt> (a, "gain",     gainSlider);
    outputAtt   = std::make_unique<SliderAtt> (a, "output",   outputSlider);
    panAtt      = std::make_unique<SliderAtt> (a, "pan",      panSlider);

    eqOnAtt     = std::make_unique<ButtonAtt> (a, "eqOn",     eqOnBtn);
    eq80Att     = std::make_unique<SliderAtt> (a, "eq80",     eq80);
    eq240Att    = std::make_unique<SliderAtt> (a, "eq240",    eq240);
    eq750Att    = std::make_unique<SliderAtt> (a, "eq750",    eq750);
    eq2200Att   = std::make_unique<SliderAtt> (a, "eq2200",   eq2200);
    eq6600Att   = std::make_unique<SliderAtt> (a, "eq6600",   eq6600);

    postEqOnAtt = std::make_unique<ButtonAtt> (a, "postEqOn", postEqOnBtn);
    hpfAtt      = std::make_unique<SliderAtt> (a, "hpfFreq",  hpfSlider);
    lpfAtt      = std::make_unique<SliderAtt> (a, "lpfFreq",  lpfSlider);
    b1FreqAtt   = std::make_unique<SliderAtt> (a, "b1Freq",   b1FreqSlider);
    b1GainAtt   = std::make_unique<SliderAtt> (a, "b1Gain",   b1GainSlider);
    b1QAtt      = std::make_unique<SliderAtt> (a, "b1Q",      b1QSlider);
    b2FreqAtt   = std::make_unique<SliderAtt> (a, "b2Freq",   b2FreqSlider);
    b2GainAtt   = std::make_unique<SliderAtt> (a, "b2Gain",   b2GainSlider);
    b2QAtt      = std::make_unique<SliderAtt> (a, "b2Q",      b2QSlider);

    stereoAtt   = std::make_unique<ComboAtt>  (a, "stereo",   stereoBox);
    doublerAtt  = std::make_unique<ButtonAtt> (a, "doubler",  doublerBtn);
    dblDelayAtt = std::make_unique<SliderAtt> (a, "dblDelay", dblDelaySlider);

    irVolLAtt   = std::make_unique<SliderAtt> (a, "irVolL",   irVolLSlider);
    irVolRAtt   = std::make_unique<SliderAtt> (a, "irVolR",   irVolRSlider);
    irMixAtt    = std::make_unique<SliderAtt> (a, "irMix",    irMixSlider);
    irPhaseRAtt = std::make_unique<ButtonAtt> (a, "irPhaseR", irPhaseRBtn);
    irDelayRAtt = std::make_unique<SliderAtt> (a, "irDelayR", irDelayRSlider);

    updateSelectionLabels();
    updateIrUi();
    startTimerHz (24);
}

void NAMStationAudioProcessorEditor::setupHSlider (juce::Slider& s, juce::Label& l,
                                                   const juce::String& text, const juce::String& suffix)
{
    s.setSliderStyle (juce::Slider::LinearHorizontal);
    s.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    s.setTextValueSuffix (suffix);
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xffffb84d));
    s.setColour (juce::Slider::trackColourId, juce::Colour (0xff3a4252));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (s);

    l.setText (text, juce::dontSendNotification);
    l.setFont (juce::Font (10.5f, juce::Font::bold));
    l.setJustificationType (juce::Justification::centredLeft);
    l.setColour (juce::Label::textColourId, juce::Colour (0xffcfd6e0));
    addAndMakeVisible (l);
}

void NAMStationAudioProcessorEditor::setupVSlider (juce::Slider& s, juce::Label& l, const juce::String& text)
{
    s.setSliderStyle (juce::Slider::LinearVertical);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 48, 18);
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xffffb84d));
    s.setColour (juce::Slider::trackColourId, juce::Colour (0xff3a4252));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (s);

    l.setText (text, juce::dontSendNotification);
    l.setFont (juce::Font (11.0f, juce::Font::bold));
    l.setJustificationType (juce::Justification::centred);
    l.setColour (juce::Label::textColourId, juce::Colour (0xffcfd6e0));
    addAndMakeVisible (l);
}

void NAMStationAudioProcessorEditor::updateSelectionLabels()
{
    const auto& amps = getNamAmpNames();
    ampNameLbl.setText ("  " + juce::String (processor.getAmpIndex() + 1) + "/" + juce::String (static_cast<int> (amps.size()))
                        + "  " + processor.getCurrentAmpName(), juce::dontSendNotification);
    varNameLbl.setText ("  " + juce::String (processor.getVarIndex() + 1) + "/" + juce::String (processor.getVariationCount())
                        + "  " + processor.getCurrentVarLabel(), juce::dontSendNotification);
    presetNameLbl.setText ("  " + juce::String (processor.getPresetIndex() + 1) + "/" + juce::String (processor.getPresetCount())
                           + "  " + processor.getCurrentPresetName(), juce::dontSendNotification);
    pedalNameLbl.setText ("  " + juce::String (processor.getPedalIndex()) + "/" + juce::String (processor.getPedalCount())
                          + "  " + processor.getCurrentPedalName(), juce::dontSendNotification);

    extNamStatus.setText (processor.isUsingExternalNam()
                              ? ("EXT: " + processor.getExternalNamName())
                              : "Embedded Head Active",
                          juce::dontSendNotification);
    modelStatusLbl.setText (processor.getStatusText(), juce::dontSendNotification);
}

void NAMStationAudioProcessorEditor::updateIrUi()
{
    if (! processor.isUsingExternalIrL())
        irBoxL.setSelectedId (processor.getEmbeddedIrIndexL() + 1, juce::dontSendNotification);
    else
        irBoxL.setSelectedId (0, juce::dontSendNotification);

    if (! processor.isUsingExternalIrR())
        irBoxR.setSelectedId (processor.getEmbeddedIrIndexR() + 1, juce::dontSendNotification);
    else
        irBoxR.setSelectedId (0, juce::dontSendNotification);

    irLStatus.setText ("L: " + processor.getIrNameLeft(), juce::dontSendNotification);
    irRStatus.setText ("R: " + processor.getIrNameRight(), juce::dontSendNotification);

    const int mixR = static_cast<int> (std::round (irMixSlider.getValue()));
    const int mixL = 100 - mixR;
    irMixLbl.setText ("IR MIX  L " + juce::String (mixL) + "% / R " + juce::String (mixR) + "%",
                      juce::dontSendNotification);
}

void NAMStationAudioProcessorEditor::timerCallback()
{
    const float i = processor.meterIn.load();
    const float l = processor.meterOutL.load();
    const float r = processor.meterOutR.load();
    dispIn   = std::max (i, dispIn   * 0.80f);
    dispOutL = std::max (l, dispOutL * 0.80f);
    dispOutR = std::max (r, dispOutR * 0.80f);

    modelStatusLbl.setText (processor.getStatusText(), juce::dontSendNotification);
    repaint (560, 0, 500, 54);
}

void NAMStationAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff12151a));

    // Top bar
    g.setColour (juce::Colour (0xff1a1f28));
    g.fillRect (0, 0, getWidth(), 54);
    g.setColour (juce::Colour (0xffffb84d));
    g.setFont (juce::Font (22.0f, juce::Font::bold));
    g.drawText ("NAMStation v4", 18, 6, 200, 26, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xff8c96a6));
    g.setFont (juce::Font (11.0f));
    g.drawText ("17 Pure Heads  |  26 Pedals  |  28 Cabinet IRs  |  5-Band + Post-Cab EQ", 18, 30, 520, 18, juce::Justification::centredLeft);

    // Live meters
    auto drawMeter = [&] (int x, const char* lbl, float val)
    {
        g.setColour (juce::Colour (0xffcfd6e0));
        g.setFont (juce::Font (9.5f, juce::Font::bold));
        g.drawText (lbl, x, 8, 90, 12, juce::Justification::centredLeft);
        g.setColour (juce::Colour (0xff0b0d11));
        g.fillRoundedRectangle (static_cast<float> (x), 22.0f, 110.0f, 12.0f, 3.0f);
        const float w = juce::jlimit (0.0f, 1.0f, val) * 110.0f;
        g.setColour (val > 0.92f ? juce::Colours::red : (val > 0.6f ? juce::Colours::orange : juce::Colour (0xff3fb950)));
        g.fillRoundedRectangle (static_cast<float> (x), 22.0f, w, 12.0f, 3.0f);
    };
    drawMeter (620, "IN",    dispIn);
    drawMeter (748, "OUT L", dispOutL);
    drawMeter (876, "OUT R", dispOutR);

    const bool gateOpen = processor.meterGateOpen.load();
    g.setColour (gateOpen ? juce::Colour (0xff3fb950) : juce::Colour (0xff555c68));
    g.fillEllipse (1010.0f, 21.0f, 14.0f, 14.0f);
    g.setColour (juce::Colour (0xffcfd6e0));
    g.setFont (juce::Font (9.0f, juce::Font::bold));
    g.drawText ("GATE", 998, 36, 38, 12, juce::Justification::centred);

    // Section panels
    auto panel = [&] (int x, int y, int w, int h, const char* title)
    {
        g.setColour (juce::Colour (0xff191e27));
        g.fillRoundedRectangle (static_cast<float> (x), static_cast<float> (y),
                                static_cast<float> (w), static_cast<float> (h), 8.0f);
        g.setColour (juce::Colour (0xff2b3342));
        g.drawRoundedRectangle (static_cast<float> (x), static_cast<float> (y),
                                static_cast<float> (w), static_cast<float> (h), 8.0f, 1.0f);
        g.setColour (juce::Colour (0xffffb84d));
        g.setFont (juce::Font (11.5f, juce::Font::bold));
        g.drawText (title, x + 12, y + 6, w - 24, 16, juce::Justification::centredLeft);
    };

    panel (14,  62,  1032, 132, "AMP HEAD & PRE-AMP PEDAL SLOT (ARROWS < / >)");
    panel (14,  202, 1032, 108, "SIGNAL CHAIN CONTROLS (ALL SLIDERS)");
    panel (14,  318, 430,  214, "5-BAND MESA MARK GRAPHIC EQ");
    panel (456, 318, 590,  214, "POST-CAB EQ (HPF / LPF / 2-BAND PARAMETRIC)");
    panel (14,  540, 1032, 186, "DUAL CABINET IR LOADER (BUILT-IN DROPDOWN + EXTERNAL .WAV) & PHASE / MIX");
}

void NAMStationAudioProcessorEditor::resized()
{
    // ---- Panel 1: Amp / Variation / Preset / External .nam / Pedal ----
    ampPrevBtn.setBounds (28, 88, 30, 26);
    ampNameLbl.setBounds (62, 88, 260, 26);
    ampNextBtn.setBounds (326, 88, 30, 26);

    varPrevBtn.setBounds (370, 88, 30, 26);
    varNameLbl.setBounds (404, 88, 290, 26);
    varNextBtn.setBounds (698, 88, 30, 26);

    loadNamBtn.setBounds (744, 88, 136, 26);
    clearNamBtn.setBounds (886, 88, 58, 26);
    extNamStatus.setBounds (950, 88, 88, 26);

    presetPrevBtn.setBounds (28, 122, 30, 26);
    presetNameLbl.setBounds (62, 122, 356, 26);
    presetNextBtn.setBounds (422, 122, 30, 26);

    pedalPrevBtn.setBounds (470, 122, 30, 26);
    pedalNameLbl.setBounds (504, 122, 268, 26);
    pedalNextBtn.setBounds (776, 122, 30, 26);
    pedalLvlLbl.setBounds (820, 114, 120, 14);
    pedalLvlSlider.setBounds (820, 128, 214, 22);

    modelStatusLbl.setBounds (28, 158, 1004, 22);

    // ---- Panel 2: Core Signal Chain Sliders ----
    auto row2 = [] (juce::Slider& s, juce::Label& l, int x, int y, int w)
    {
        l.setBounds (x, y, w, 14);
        s.setBounds (x, y + 14, w, 24);
    };
    row2 (inputSlider,  inputLbl,  28,  228, 310);
    row2 (ngSlider,     ngLbl,     362, 228, 310);
    row2 (gainSlider,   gainLbl,   696, 228, 336);

    row2 (outputSlider, outputLbl, 28,  266, 290);
    row2 (panSlider,    panLbl,    342, 266, 260);

    stereoBox.setBounds      (622, 276, 104, 24);
    doublerBtn.setBounds     (738, 276, 86,  24);
    row2 (dblDelaySlider, dblDelayLbl, 830, 266, 202);

    // ---- Panel 3: 5-Band Mesa Mark Graphic EQ ----
    eqOnBtn.setBounds (346, 323, 86, 20);
    const int eqXs[5] = { 34, 114, 194, 274, 354 };
    juce::Slider* eqs[5] = { &eq80, &eq240, &eq750, &eq2200, &eq6600 };
    juce::Label*  eql[5] = { &eq80L, &eq240L, &eq750L, &eq2200L, &eq6600L };
    for (int i = 0; i < 5; ++i)
    {
        eql[i]->setBounds (eqXs[i], 350, 56, 16);
        eqs[i]->setBounds (eqXs[i], 368, 56, 152);
    }

    // ---- Panel 4: Simple Post-Cab EQ ----
    postEqOnBtn.setBounds (922, 323, 112, 20);
    row2 (hpfSlider,    hpfLbl,    472, 348, 266);
    row2 (lpfSlider,    lpfLbl,    760, 348, 270);

    row2 (b1FreqSlider, b1FreqLbl, 472, 398, 180);
    row2 (b1GainSlider, b1GainLbl, 666, 398, 180);
    row2 (b1QSlider,    b1QLbl,    860, 398, 170);

    row2 (b2FreqSlider, b2FreqLbl, 472, 448, 180);
    row2 (b2GainSlider, b2GainLbl, 666, 448, 180);
    row2 (b2QSlider,    b2QLbl,    860, 448, 170);

    // ---- Panel 5: Built-in IR Dropdowns + External .wav + Mix / Phase ----
    irBoxL.setBounds      (28,  568, 300, 26);
    loadIrLBtn.setBounds  (334, 568, 120, 26);
    clearIrLBtn.setBounds (460, 568, 52,  26);
    irLStatus.setBounds   (28,  596, 484, 16);

    irBoxR.setBounds      (540, 568, 300, 26);
    loadIrRBtn.setBounds  (846, 568, 120, 26);
    clearIrRBtn.setBounds (972, 568, 58,  26);
    irRStatus.setBounds   (540, 596, 490, 16);

    row2 (irVolLSlider,   irVolLLbl,   28,  624, 300);
    row2 (irVolRSlider,   irVolRLbl,   356, 624, 300);
    row2 (irMixSlider,    irMixLbl,    684, 624, 346);

    irPhaseRBtn.setBounds (28, 678, 190, 24);
    row2 (irDelayRSlider, irDelayRLbl, 232, 668, 320);
}
