#include "PluginProcessor.h"
#include "PluginEditor.h"

NAMStationAudioProcessor::NAMStationAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    selectEmbeddedModel (ampIndex, varIndex);
    // Start with Mesa 4x12 OS - SM57 on L and R Off (now routes 100% IR L with ZERO raw DI bleed!)
    selectEmbeddedIrLeft (1);
    selectEmbeddedIrRight (0);
}

juce::AudioProcessorValueTreeState::ParameterLayout NAMStationAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    // Core signal chain (NG defaults to 0.0 = completely OFF!)
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("input",    "Input (dB)",       juce::NormalisableRange<float> (-18.0f, 24.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("ng",       "Noise Gate",       juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("pedalOn",  "Pedal On",         false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pedalLvl", "Pedal Level (dB)", juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("gain",     "Pre-Gain (dB)",    juce::NormalisableRange<float> (-12.0f, 24.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("output",   "Output (dB)",      juce::NormalisableRange<float> (-24.0f, 24.0f, 0.5f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pan",      "Output Pan",       juce::NormalisableRange<float> (-100.0f, 100.0f, 1.0f), 0.0f));

    // 5-Band Mesa Mark Graphic EQ
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("eqOn",     "EQ On",            true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eq80",     "EQ 80 Hz",         juce::NormalisableRange<float> (-12.0f, 12.0f, 0.5f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eq240",    "EQ 240 Hz",        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.5f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eq750",    "EQ 750 Hz",        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.5f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eq2200",   "EQ 2.2 kHz",       juce::NormalisableRange<float> (-12.0f, 12.0f, 0.5f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eq6600",   "EQ 6.6 kHz",       juce::NormalisableRange<float> (-12.0f, 12.0f, 0.5f), 0.0f));

    // Stereo / Doubler
    p.push_back (std::make_unique<juce::AudioParameterChoice>("stereo",   "Output Mode",      juce::StringArray { "Mono", "Stereo" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("doubler",  "Doubler",          false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("dblDelay", "Doubler ms",       juce::NormalisableRange<float> (8.0f, 32.0f, 1.0f), 18.0f));

    // IR controls
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("irVolL",   "IR Vol L (%)",     juce::NormalisableRange<float> (0.0f, 150.0f, 1.0f), 100.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("irVolR",   "IR Vol R (%)",     juce::NormalisableRange<float> (0.0f, 150.0f, 1.0f), 100.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("irMix",    "IR L-R Mix (%)",   juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f), 50.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("irPhaseR", "IR R Phase Flip",  false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("irDelayR", "IR R Delay (ms)",  juce::NormalisableRange<float> (0.0f, 5.0f, 0.05f), 0.0f));

    // Simple Post-Cab EQ (HPF + LPF + 2 Parametric Bell Bands)
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("postEqOn", "Post-EQ On",       true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("hpfFreq",  "Post HPF (Hz)",    juce::NormalisableRange<float> (40.0f, 160.0f, 1.0f), 75.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("lpfFreq",  "Post LPF (Hz)",    juce::NormalisableRange<float> (4500.0f, 12000.0f, 50.0f), 10500.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("b1Freq",   "Bell 1 Freq",      juce::NormalisableRange<float> (120.0f, 2000.0f, 5.0f, 0.45f), 350.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("b1Gain",   "Bell 1 Gain",      juce::NormalisableRange<float> (-12.0f, 12.0f, 0.25f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("b1Q",      "Bell 1 Q",         juce::NormalisableRange<float> (0.5f, 8.0f, 0.1f, 0.5f), 1.4f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("b2Freq",   "Bell 2 Freq",      juce::NormalisableRange<float> (1200.0f, 8000.0f, 10.0f, 0.5f), 4000.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("b2Gain",   "Bell 2 Gain",      juce::NormalisableRange<float> (-12.0f, 12.0f, 0.25f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("b2Q",      "Bell 2 Q",         juce::NormalisableRange<float> (0.5f, 8.0f, 0.1f, 0.5f), 2.0f));

    return { p.begin(), p.end() };
}

bool NAMStationAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto outSet = layouts.getMainOutputChannelSet();
    return (outSet == juce::AudioChannelSet::mono() || outSet == juce::AudioChannelSet::stereo());
}

float NAMStationAudioProcessor::computeLoudnessMakeupLin (const juce::String& jsonText,
                                                          double targetDb,
                                                          double minDb,
                                                          double maxDb) noexcept
{
    try
    {
        const auto parsed = juce::JSON::parse (jsonText);
        if (auto* root = parsed.getDynamicObject())
        {
            const auto metaVar = root->getProperty ("metadata");
            if (auto* meta = metaVar.getDynamicObject())
            {
                if (meta->hasProperty ("loudness"))
                {
                    const double loudDb = static_cast<double> (meta->getProperty ("loudness"));
                    const double deltaDb = juce::jlimit (minDb, maxDb, targetDb - loudDb);
                    return static_cast<float> (std::pow (10.0, deltaDb / 20.0));
                }
            }
        }
    }
    catch (...) {}
    return 1.0f;
}

std::unique_ptr<nam::DSP> NAMStationAudioProcessor::loadNamFromFile (const juce::File& file,
                                                                     float& outMakeupLin,
                                                                     double targetDb,
                                                                     double minDb,
                                                                     double maxDb)
{
    outMakeupLin = 1.0f;
    try
    {
        if (! file.existsAsFile())
        {
            statusText = "ERR: NAM file not found";
            return nullptr;
        }

        outMakeupLin = computeLoudnessMakeupLin (file.loadFileAsString(), targetDb, minDb, maxDb);

       #if JUCE_WINDOWS
        const std::filesystem::path namPath (file.getFullPathName().toWideCharPointer());
       #else
        const std::filesystem::path namPath (file.getFullPathName().toRawUTF8());
       #endif

        auto dsp = nam::get_dsp (namPath);
        if (dsp == nullptr)
        {
            statusText = "ERR: get_dsp returned null";
            return nullptr;
        }

        dsp->Reset (currentSR, currentBlockSize);
        dsp->prewarm();
        return dsp;
    }
    catch (const std::exception& e)
    {
        statusText = juce::String ("ERR: ") + e.what();
        return nullptr;
    }
    catch (...)
    {
        statusText = "ERR: Unknown NAM load failure";
        return nullptr;
    }
}

std::unique_ptr<nam::DSP> NAMStationAudioProcessor::loadEmbeddedBytes (const char* data, int size,
                                                                       const juce::String& cacheName,
                                                                       float& outMakeupLin,
                                                                       double targetDb,
                                                                       double minDb,
                                                                       double maxDb)
{
    outMakeupLin = 1.0f;
    try
    {
        auto tempDir = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("NAMStationCacheV4");
        if (! tempDir.exists())
            tempDir.createDirectory();

        auto tempFile = tempDir.getChildFile (cacheName);
        if (! tempFile.replaceWithData (data, static_cast<size_t> (size)))
        {
            statusText = "ERR: Cannot write temp NAM file";
            return nullptr;
        }

        return loadNamFromFile (tempFile, outMakeupLin, targetDb, minDb, maxDb);
    }
    catch (const std::exception& e)
    {
        statusText = juce::String ("ERR: ") + e.what();
        return nullptr;
    }
    catch (...)
    {
        statusText = "ERR: Unknown embedded load error";
        return nullptr;
    }
}

void NAMStationAudioProcessor::selectEmbeddedModel (int newAmpIndex, int newVarIndex)
{
    const auto& amps = getNamAmpNames();
    const int numAmps = static_cast<int> (amps.size());
    if (numAmps <= 0) return;

    ampIndex = ((newAmpIndex % numAmps) + numAmps) % numAmps;
    const auto vars = getNamVariationsForAmp (ampIndex);
    if (vars.empty()) return;

    const int numVars = static_cast<int> (vars.size());
    varIndex = ((newVarIndex % numVars) + numVars) % numVars;

    const auto& entry = vars[static_cast<size_t> (varIndex)];
    float makeup = 1.0f;
    // Target -12 dB for healthy, loud output levels in Reaper
    auto loaded = loadEmbeddedBytes (entry.data, entry.size, "active_head.nam", makeup, -12.0, -12.0, 28.0);

    std::lock_guard<std::mutex> lock (modelMutex);
    activeModel = std::move (loaded);
    modelMakeupLin = makeup;
    usingExternalNam.store (false);
    if (activeModel != nullptr)
        statusText = juce::String (entry.label) + "  (Auto-Norm -12 dB OK)";
}

void NAMStationAudioProcessor::selectPedal (int newPedalIndex)
{
    const auto& pedals = getAllPedalEntries();
    const int numPedals = static_cast<int> (pedals.size());
    if (numPedals <= 0) return;

    pedalIndex = ((newPedalIndex % numPedals) + numPedals) % numPedals;
    const auto& entry = pedals[static_cast<size_t> (pedalIndex)];

    float makeup = 1.0f;
    // Gentle capped Auto-Norm (-18 dB target, +/-10 dB cap) stops SD-1 (-3.3 dB) from clipping the amp head
    // while keeping Fortin 33 (-23.4 dB) punchy.
    auto loaded = loadEmbeddedBytes (entry.data, entry.size, "active_pedal.nam", makeup, -18.0, -10.0, 10.0);

    std::lock_guard<std::mutex> lock (pedalMutex);
    activePedal = std::move (loaded);
    pedalMakeupLin = makeup;
}

void NAMStationAudioProcessor::stepPedal (int delta)
{
    selectPedal (pedalIndex + delta);
}

int NAMStationAudioProcessor::getPedalCount() const
{
    return static_cast<int> (getAllPedalEntries().size());
}

juce::String NAMStationAudioProcessor::getCurrentPedalName() const
{
    const auto& pedals = getAllPedalEntries();
    if (pedalIndex >= 0 && pedalIndex < static_cast<int> (pedals.size()))
        return pedals[static_cast<size_t> (pedalIndex)].label;
    return {};
}

void NAMStationAudioProcessor::stepAmp (int delta)
{
    selectEmbeddedModel (ampIndex + delta, 0);
}

void NAMStationAudioProcessor::stepVariation (int delta)
{
    selectEmbeddedModel (ampIndex, varIndex + delta);
}

void NAMStationAudioProcessor::loadExternalNam (const juce::File& file)
{
    float makeup = 1.0f;
    auto loaded = loadNamFromFile (file, makeup, -12.0, -12.0, 28.0);

    std::lock_guard<std::mutex> lock (modelMutex);
    if (loaded != nullptr)
    {
        activeModel = std::move (loaded);
        modelMakeupLin = makeup;
        externalNamPath = file.getFullPathName();
        externalNamName = file.getFileName();
        usingExternalNam.store (true);
        statusText = "EXT: " + externalNamName + "  (Auto-Norm -12 dB OK)";
    }
}

void NAMStationAudioProcessor::clearExternalNam()
{
    externalNamPath.clear();
    externalNamName = "None (Using Embedded)";
    selectEmbeddedModel (ampIndex, varIndex);
}

int NAMStationAudioProcessor::getVariationCount() const
{
    return static_cast<int> (getNamVariationsForAmp (ampIndex).size());
}

juce::String NAMStationAudioProcessor::getCurrentAmpName() const
{
    const auto& amps = getNamAmpNames();
    if (ampIndex >= 0 && ampIndex < static_cast<int> (amps.size()))
        return amps[static_cast<size_t> (ampIndex)];
    return {};
}

juce::String NAMStationAudioProcessor::getCurrentVarLabel() const
{
    const auto vars = getNamVariationsForAmp (ampIndex);
    if (varIndex >= 0 && varIndex < static_cast<int> (vars.size()))
        return vars[static_cast<size_t> (varIndex)].label;
    return {};
}

void NAMStationAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSR = std::max (44100.0, sampleRate);
    currentBlockSize = std::max (64, samplesPerBlock);

    scratchIn.assign  (static_cast<size_t> (currentBlockSize), static_cast<NAM_SAMPLE> (0));
    pedalOut.assign   (static_cast<size_t> (currentBlockSize), static_cast<NAM_SAMPLE> (0));
    scratchOut.assign (static_cast<size_t> (currentBlockSize), static_cast<NAM_SAMPLE> (0));

    {
        std::lock_guard<std::mutex> lock (modelMutex);
        if (activeModel != nullptr)
        {
            activeModel->Reset (currentSR, currentBlockSize);
            activeModel->prewarm();
        }
    }
    bool needPedalLoad = false;
    {
        std::lock_guard<std::mutex> lock (pedalMutex);
        if (activePedal == nullptr)
            needPedalLoad = true;
        else
        {
            activePedal->Reset (currentSR, currentBlockSize);
            activePedal->prewarm();
        }
    }
    if (needPedalLoad)
        selectPedal (pedalIndex);

    juce::dsp::ProcessSpec monoSpec;
    monoSpec.sampleRate = currentSR;
    monoSpec.maximumBlockSize = static_cast<juce::uint32> (currentBlockSize);
    monoSpec.numChannels = 1;
    cabConvL.prepare (monoSpec);
    cabConvR.prepare (monoSpec);

    irPhaseBuf.assign (std::max (512, static_cast<int> (0.012 * currentSR)), 0.0f);
    irPhasePos = 0;

    eq80.reset(); eq240.reset(); eq750.reset(); eq2200.reset(); eq6600.reset();
    hpfL.reset(); hpfR.reset(); lpfL.reset(); lpfR.reset();
    bell1L.reset(); bell1R.reset(); bell2L.reset(); bell2R.reset();

    dblTilt.reset();
    dblTilt.setHighShelf (2600.0, 0.707, 1.6, currentSR);
    dblBuf.assign (std::max (512, static_cast<int> (0.060 * currentSR)), 0.0f);
    dblPos = 0;

    dcR = static_cast<float> (std::exp (-2.0 * juce::MathConstants<double>::pi * 12.0 / currentSR));
    dcX1L = dcY1L = dcX1R = dcY1R = 0.0f;
    ngEnv = 0.0f; ngGain = 1.0f; ngHoldCnt = 0; ngIsOpen = true;
}

void NAMStationAudioProcessor::releaseResources()
{
    cabConvL.reset();
    cabConvR.reset();
}

void NAMStationAudioProcessor::selectEmbeddedIrLeft (int irIdx)
{
    const auto& irs = getAllIrEntries();
    if (irIdx <= 0 || irIdx > static_cast<int> (irs.size()))
    {
        clearIrLeft();
        return;
    }
    const auto& entry = irs[static_cast<size_t> (irIdx - 1)];
    cabConvL.loadImpulseResponse (entry.data,
                                  static_cast<size_t> (entry.size),
                                  juce::dsp::Convolution::Stereo::no,
                                  juce::dsp::Convolution::Trim::yes,
                                  0,
                                  juce::dsp::Convolution::Normalise::yes);
    irIndexL = irIdx;
    usingExtIrL = false;
    irPathL.clear();
    irNameL = entry.label;
    irLoadedL.store (true);
}

void NAMStationAudioProcessor::selectEmbeddedIrRight (int irIdx)
{
    const auto& irs = getAllIrEntries();
    if (irIdx <= 0 || irIdx > static_cast<int> (irs.size()))
    {
        clearIrRight();
        return;
    }
    const auto& entry = irs[static_cast<size_t> (irIdx - 1)];
    cabConvR.loadImpulseResponse (entry.data,
                                  static_cast<size_t> (entry.size),
                                  juce::dsp::Convolution::Stereo::no,
                                  juce::dsp::Convolution::Trim::yes,
                                  0,
                                  juce::dsp::Convolution::Normalise::yes);
    irIndexR = irIdx;
    usingExtIrR = false;
    irPathR.clear();
    irNameR = entry.label;
    irLoadedR.store (true);
}

void NAMStationAudioProcessor::loadIrLeft (const juce::File& file)
{
    if (! file.existsAsFile()) return;
    cabConvL.loadImpulseResponse (file,
                                  juce::dsp::Convolution::Stereo::no,
                                  juce::dsp::Convolution::Trim::yes,
                                  0,
                                  juce::dsp::Convolution::Normalise::yes);
    irPathL = file.getFullPathName();
    irNameL = "EXT: " + file.getFileName();
    usingExtIrL = true;
    irIndexL = 0;
    irLoadedL.store (true);
}

void NAMStationAudioProcessor::clearIrLeft()
{
    irLoadedL.store (false);
    usingExtIrL = false;
    irIndexL = 0;
    irPathL.clear();
    irNameL = "Off (Bypass)";
}

void NAMStationAudioProcessor::loadIrRight (const juce::File& file)
{
    if (! file.existsAsFile()) return;
    cabConvR.loadImpulseResponse (file,
                                  juce::dsp::Convolution::Stereo::no,
                                  juce::dsp::Convolution::Trim::yes,
                                  0,
                                  juce::dsp::Convolution::Normalise::yes);
    irPathR = file.getFullPathName();
    irNameR = "EXT: " + file.getFileName();
    usingExtIrR = true;
    irIndexR = 0;
    irLoadedR.store (true);
}

void NAMStationAudioProcessor::clearIrRight()
{
    irLoadedR.store (false);
    usingExtIrR = false;
    irIndexR = 0;
    irPathR.clear();
    irNameR = "Off (Bypass)";
}

void NAMStationAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    const int numInCh = getTotalNumInputChannels();
    const int numOutCh = getTotalNumOutputChannels();
    if (numSamples <= 0 || numOutCh <= 0) return;

    const float inLin       = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("input")->load());
    const float ngKnob      = apvts.getRawParameterValue ("ng")->load();
    const bool pedalOn      = apvts.getRawParameterValue ("pedalOn")->load() > 0.5f;
    const float pedalLvlLin = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("pedalLvl")->load());
    const float gainLin     = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("gain")->load());
    const float outLin      = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("output")->load());
    const float panNorm     = apvts.getRawParameterValue ("pan")->load() * 0.01f;

    const bool eqOn         = apvts.getRawParameterValue ("eqOn")->load() > 0.5f;
    const float g80         = apvts.getRawParameterValue ("eq80")->load();
    const float g240        = apvts.getRawParameterValue ("eq240")->load();
    const float g750        = apvts.getRawParameterValue ("eq750")->load();
    const float g2200       = apvts.getRawParameterValue ("eq2200")->load();
    const float g6600       = apvts.getRawParameterValue ("eq6600")->load();

    const bool isStereo     = apvts.getRawParameterValue ("stereo")->load() > 0.5f;
    const bool isDoubler    = apvts.getRawParameterValue ("doubler")->load() > 0.5f;
    const float dblMs       = apvts.getRawParameterValue ("dblDelay")->load();

    const float irVolL      = apvts.getRawParameterValue ("irVolL")->load() * 0.01f;
    const float irVolR      = apvts.getRawParameterValue ("irVolR")->load() * 0.01f;
    const float irMixR      = juce::jlimit (0.0f, 1.0f, apvts.getRawParameterValue ("irMix")->load() * 0.01f);
    const float irMixL      = 1.0f - irMixR;
    const bool irPhaseR     = apvts.getRawParameterValue ("irPhaseR")->load() > 0.5f;
    const float irDelayMs   = apvts.getRawParameterValue ("irDelayR")->load();

    const bool postEqOn     = apvts.getRawParameterValue ("postEqOn")->load() > 0.5f;
    const float hpfF        = apvts.getRawParameterValue ("hpfFreq")->load();
    const float lpfF        = apvts.getRawParameterValue ("lpfFreq")->load();
    const float b1F         = apvts.getRawParameterValue ("b1Freq")->load();
    const float b1G         = apvts.getRawParameterValue ("b1Gain")->load();
    const float b1Q         = apvts.getRawParameterValue ("b1Q")->load();
    const float b2F         = apvts.getRawParameterValue ("b2Freq")->load();
    const float b2G         = apvts.getRawParameterValue ("b2Gain")->load();
    const float b2Q         = apvts.getRawParameterValue ("b2Q")->load();

    eq80.setPeak   (80.0,   1.45, g80,   currentSR);
    eq240.setPeak  (240.0,  1.50, g240,  currentSR);
    eq750.setPeak  (750.0,  1.65, g750,  currentSR);
    eq2200.setPeak (2200.0, 1.55, g2200, currentSR);
    eq6600.setPeak (6600.0, 1.45, g6600, currentSR);

    hpfL.setHighPass (hpfF, 0.707, currentSR);
    hpfR.setHighPass (hpfF, 0.707, currentSR);
    lpfL.setLowPass  (lpfF, 0.707, currentSR);
    lpfR.setLowPass  (lpfF, 0.707, currentSR);
    bell1L.setPeak   (b1F, b1Q, b1G, currentSR);
    bell1R.setPeak   (b1F, b1Q, b1G, currentSR);
    bell2L.setPeak   (b2F, b2Q, b2G, currentSR);
    bell2R.setPeak   (b2F, b2Q, b2G, currentSR);

    if (static_cast<int> (scratchIn.size()) < numSamples)
    {
        scratchIn.resize  (static_cast<size_t> (numSamples), static_cast<NAM_SAMPLE> (0));
        pedalOut.resize   (static_cast<size_t> (numSamples), static_cast<NAM_SAMPLE> (0));
        scratchOut.resize (static_cast<size_t> (numSamples), static_cast<NAM_SAMPLE> (0));
    }

    const float* inL = (numInCh >= 1) ? buffer.getReadPointer (0) : nullptr;
    const float* inR = (numInCh >= 2) ? buffer.getReadPointer (1) : nullptr;

    // ---- Smooth Guitar Noise Gate with 6 dB Dual-Threshold Hysteresis ----
    float peakIn = 0.0f;
    const bool ngActive = (ngKnob > 0.5f);
    const float openThreshDb  = -82.0f + ngKnob * 0.58f;      // -82 dB .. -24 dB
    const float closeThreshDb = openThreshDb - 6.0f;          // 6 dB hysteresis stops chattering
    const float openLin  = juce::Decibels::decibelsToGain (openThreshDb);
    const float closeLin = juce::Decibels::decibelsToGain (closeThreshDb);

    const float envAtt    = std::exp (-1.0f / static_cast<float> (0.0010 * currentSR)); // 1.0 ms
    const float envRel    = std::exp (-1.0f / static_cast<float> (0.0800 * currentSR)); // 80 ms
    const float gainAtt   = std::exp (-1.0f / static_cast<float> (0.0015 * currentSR)); // 1.5 ms
    const float gainRel   = std::exp (-1.0f / static_cast<float> (0.1200 * currentSR)); // 120 ms
    const int   ngHoldLen = static_cast<int> (0.055 * currentSR);                       // 55 ms

    for (int n = 0; n < numSamples; ++n)
    {
        const float l = inL ? inL[n] : 0.0f;
        const float r = inR ? inR[n] : 0.0f;
        float x = ((std::abs (l) >= std::abs (r)) ? l : r) * inLin;
        const float absX = std::abs (x);
        if (absX > peakIn) peakIn = absX;

        if (ngActive)
        {
            if (absX > ngEnv) ngEnv = envAtt * ngEnv + (1.0f - envAtt) * absX;
            else              ngEnv = envRel * ngEnv + (1.0f - envRel) * absX;

            if (ngEnv >= openLin)
            {
                ngIsOpen = true;
                ngHoldCnt = ngHoldLen;
            }
            else if (ngIsOpen)
            {
                if (ngEnv >= closeLin)
                    ngHoldCnt = ngHoldLen;
                else if (ngHoldCnt > 0)
                    --ngHoldCnt;
                else
                    ngIsOpen = false;
            }

            const float target = ngIsOpen ? 1.0f : 0.0f;
            if (target > ngGain) ngGain = gainAtt * ngGain + (1.0f - gainAtt) * target;
            else                 ngGain = gainRel * ngGain + (1.0f - gainRel) * target;

            x *= ngGain;
        }
        else
        {
            ngEnv = 0.0f;
            ngGain = 1.0f;
            ngHoldCnt = 0;
            ngIsOpen = true;
        }

        scratchIn[static_cast<size_t> (n)] = static_cast<NAM_SAMPLE> (x);
    }

    meterIn.store (peakIn);
    meterGateOpen.store (ngIsOpen);

    // ---- Pre-Amp Boost / OD / Distortion Pedal NAM Slot (with Pedal On toggle + capped makeup) ----
    bool usedPedal = false;
    float pMakeup = 1.0f;
    if (pedalOn)
    {
        std::unique_lock<std::mutex> pLock (pedalMutex, std::try_to_lock);
        if (pLock.owns_lock() && activePedal != nullptr)
        {
            NAM_SAMPLE* pIn[1]  = { scratchIn.data() };
            NAM_SAMPLE* pOut[1] = { pedalOut.data() };
            activePedal->process (pIn, pOut, numSamples);
            pMakeup = pedalMakeupLin;
            usedPedal = true;
        }
    }

    for (int n = 0; n < numSamples; ++n)
    {
        const size_t i = static_cast<size_t> (n);
        const float pre = usedPedal ? (static_cast<float> (pedalOut[i]) * pMakeup * pedalLvlLin)
                                    : static_cast<float> (scratchIn[i]);
        scratchIn[i] = static_cast<NAM_SAMPLE> (pre * gainLin);
    }

    // ---- Single Active NAM Amp Head Processing (with Auto-Norm -12 dB makeup) ----
    bool hasModel = false;
    float makeup = 1.0f;
    {
        std::unique_lock<std::mutex> lock (modelMutex, std::try_to_lock);
        if (lock.owns_lock() && activeModel != nullptr)
        {
            NAM_SAMPLE* inPtrs[1]  = { scratchIn.data() };
            NAM_SAMPLE* outPtrs[1] = { scratchOut.data() };
            activeModel->process (inPtrs, outPtrs, numSamples);
            makeup = modelMakeupLin;
            hasModel = true;
        }
    }

    // ---- 5-Band Mesa Mark Graphic EQ + Stereo Doubler ----
    juce::AudioBuffer<float> stereoWork (2, numSamples);
    float* wL = stereoWork.getWritePointer (0);
    float* wR = stereoWork.getWritePointer (1);

    const double dblLfoInc = (2.0 * juce::MathConstants<double>::pi * 0.42) / currentSR;
    const float dblBaseSamps = (dblMs * 0.001f) * static_cast<float> (currentSR);
    const size_t dblLen = dblBuf.size();

    for (int n = 0; n < numSamples; ++n)
    {
        float y = hasModel
                ? static_cast<float> (scratchOut[static_cast<size_t> (n)]) * makeup
                : static_cast<float> (scratchIn[static_cast<size_t> (n)]);

        if (eqOn)
        {
            y = eq80.process (y);
            y = eq240.process (y);
            y = eq750.process (y);
            y = eq2200.process (y);
            y = eq6600.process (y);
        }

        dblBuf[dblPos] = y;
        dblLfoPhase += dblLfoInc;
        if (dblLfoPhase >= 2.0 * juce::MathConstants<double>::pi)
            dblLfoPhase -= 2.0 * juce::MathConstants<double>::pi;

        if (isStereo && isDoubler && dblLen > 32)
        {
            const float modS = static_cast<float> (std::sin (dblLfoPhase)) * (0.0005f * static_cast<float> (currentSR));
            const float rd = juce::jlimit (16.0f, static_cast<float> (dblLen - 4), dblBaseSamps + modS);
            float rp = static_cast<float> (dblPos) - rd;
            if (rp < 0.0f) rp += static_cast<float> (dblLen);
            const size_t ri = static_cast<size_t> (rp);
            const float rf = rp - static_cast<float> (ri);
            const size_t ri2 = (ri + 1 >= dblLen) ? 0 : (ri + 1);
            wL[n] = y;
            wR[n] = dblTilt.process (dblBuf[ri] * (1.0f - rf) + dblBuf[ri2] * rf);
        }
        else
        {
            wL[n] = y;
            wR[n] = y;
        }
        if (++dblPos >= dblLen) dblPos = 0;
    }

    // ---- Built-in / External L & R WAV IR Convolution ----
    const bool hasIrL = irLoadedL.load();
    const bool hasIrR = irLoadedR.load();

    if (hasIrL)
    {
        juce::dsp::AudioBlock<float> blkL (&wL, 1, static_cast<size_t> (numSamples));
        juce::dsp::ProcessContextReplacing<float> ctxL (blkL);
        cabConvL.process (ctxL);
    }
    if (hasIrR)
    {
        juce::dsp::AudioBlock<float> blkR (&wR, 1, static_cast<size_t> (numSamples));
        juce::dsp::ProcessContextReplacing<float> ctxR (blkR);
        cabConvR.process (ctxR);
    }

    // ---- IR Phase Alignment, Smart Mix (ZERO raw DI bleed!), Post-Cab EQ, DC Blocker, Pan & Output ----
    float* outL = buffer.getWritePointer (0);
    float* outR = (numOutCh >= 2) ? buffer.getWritePointer (1) : nullptr;
    float peakL = 0.0f, peakR = 0.0f;

    const float panAngle = (panNorm + 1.0f) * 0.25f * juce::MathConstants<float>::pi;
    const float panGainL = std::cos (panAngle) * 1.41421356f;
    const float panGainR = std::sin (panAngle) * 1.41421356f;

    const size_t phLen = irPhaseBuf.size();
    const float phDelaySamps = juce::jlimit (0.0f, static_cast<float> (phLen - 4), (irDelayMs * 0.001f) * static_cast<float> (currentSR));

    for (int n = 0; n < numSamples; ++n)
    {
        smMaster += 0.004f * (outLin - smMaster);

        float sL = wL[n] * irVolL;
        float rIn = wR[n];

        if (hasIrR && phLen > 8)
        {
            irPhaseBuf[irPhasePos] = rIn;
            if (phDelaySamps > 0.01f)
            {
                float rp = static_cast<float> (irPhasePos) - phDelaySamps;
                if (rp < 0.0f) rp += static_cast<float> (phLen);
                const size_t ri = static_cast<size_t> (rp);
                const float rf = rp - static_cast<float> (ri);
                const size_t ri2 = (ri + 1 >= phLen) ? 0 : (ri + 1);
                rIn = irPhaseBuf[ri] * (1.0f - rf) + irPhaseBuf[ri2] * rf;
            }
            if (++irPhasePos >= phLen) irPhasePos = 0;
        }

        float sR = rIn * irVolR * ((hasIrR && irPhaseR) ? -1.0f : 1.0f);

        if (hasIrL && hasIrR)
        {
            // Both IRs active: blend/stereo with IR Mix
            if (! isStereo)
            {
                const float m = sL * irMixL + sR * irMixR;
                sL = m; sR = m;
            }
            else
            {
                sL *= (irMixL * 2.0f);
                sR *= (irMixR * 2.0f);
            }
        }
        else if (hasIrL && ! hasIrR)
        {
            // CRITICAL FIX: Only IR L is loaded -> route 100% IR L (ZERO raw DI bleed!)
            sR = sL;
        }
        else if (! hasIrL && hasIrR)
        {
            // Only IR R is loaded -> route 100% IR R (ZERO raw DI bleed!)
            sL = sR;
        }
        // Else both Off -> pure amp head DI (for external IR loaders in Reaper)

        if (postEqOn)
        {
            sL = hpfL.process (sL);
            sL = lpfL.process (sL);
            sL = bell1L.process (sL);
            sL = bell2L.process (sL);

            sR = hpfR.process (sR);
            sR = lpfR.process (sR);
            sR = bell1R.process (sR);
            sR = bell2R.process (sR);
        }

        const float dL = sL - dcX1L + dcR * dcY1L; dcX1L = sL; dcY1L = dL;
        const float dR = sR - dcX1R + dcR * dcY1R; dcX1R = sR; dcY1R = dR;

        sL = juce::jlimit (-2.0f, 2.0f, dL * smMaster * panGainL);
        sR = juce::jlimit (-2.0f, 2.0f, dR * smMaster * panGainR);

        outL[n] = sL;
        if (outR) outR[n] = sR;

        if (std::abs (sL) > peakL) peakL = std::abs (sL);
        if (std::abs (sR) > peakR) peakR = std::abs (sR);
    }

    meterOutL.store (peakL);
    meterOutR.store (peakR);
}

void NAMStationAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    xml->setAttribute ("ampIndex", ampIndex);
    xml->setAttribute ("varIndex", varIndex);
    xml->setAttribute ("pedalIndex", pedalIndex);
    xml->setAttribute ("usingExternalNam", usingExternalNam.load());
    xml->setAttribute ("externalNamPath", externalNamPath);
    xml->setAttribute ("irIndexL", irIndexL);
    xml->setAttribute ("irIndexR", irIndexR);
    xml->setAttribute ("usingExtIrL", usingExtIrL);
    xml->setAttribute ("usingExtIrR", usingExtIrR);
    xml->setAttribute ("irPathL", irPathL);
    xml->setAttribute ("irPathR", irPathR);
    copyXmlToBinary (*xml, destData);
}

void NAMStationAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
    {
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
        ampIndex = xmlState->getIntAttribute ("ampIndex", 0);
        varIndex = xmlState->getIntAttribute ("varIndex", 0);
        pedalIndex = xmlState->getIntAttribute ("pedalIndex", 0);

        const bool useExt = xmlState->getBoolAttribute ("usingExternalNam", false);
        const juce::String extPath = xmlState->getStringAttribute ("externalNamPath");
        if (useExt && extPath.isNotEmpty() && juce::File (extPath).existsAsFile())
            loadExternalNam (juce::File (extPath));
        else
            selectEmbeddedModel (ampIndex, varIndex);

        selectPedal (pedalIndex);

        const bool extL = xmlState->getBoolAttribute ("usingExtIrL", false);
        const juce::String pL = xmlState->getStringAttribute ("irPathL");
        if (extL && pL.isNotEmpty() && juce::File (pL).existsAsFile())
            loadIrLeft (juce::File (pL));
        else
            selectEmbeddedIrLeft (xmlState->getIntAttribute ("irIndexL", 1));

        const bool extR = xmlState->getBoolAttribute ("usingExtIrR", false);
        const juce::String pR = xmlState->getStringAttribute ("irPathR");
        if (extR && pR.isNotEmpty() && juce::File (pR).existsAsFile())
            loadIrRight (juce::File (pR));
        else
            selectEmbeddedIrRight (xmlState->getIntAttribute ("irIndexR", 0));
    }
}

juce::AudioProcessorEditor* NAMStationAudioProcessor::createEditor()
{
    return new NAMStationAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NAMStationAudioProcessor();
}
