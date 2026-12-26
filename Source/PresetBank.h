#pragma once
#include <juce_core/juce_core.h>
#include <array>
#include <vector>

struct AutoTunePreset {
    juce::String id, name, scaleName;
    int rootPitchClass { 0 };
    std::vector<int> allowedPitchClasses;
    float retuneSpeed { 0.8f }, humanize { 0.2f }, lowCutHz { 110.0f };
    float airDb { 3.0f }, drive { 0.2f }, comp { 0.55f };
    float delaySend { 0.15f }, reverbSend { 0.22f }, mix { 0.95f };
};

class PresetBank {
public:
    static std::vector<AutoTunePreset> buildAllScalePresets() {
        static const std::array<const char*, 12> roots { "C","C#","D","D#","E","F","F#","G","G#","A","A#","B" };
        struct ScaleDef { const char* name; std::initializer_list<int> iv; };
        static const std::vector<ScaleDef> scales {
            { "major", {0,2,4,5,7,9,11} }, { "natural_minor", {0,2,3,5,7,8,10} },
            { "harmonic_minor", {0,2,3,5,7,8,11} }, { "melodic_minor", {0,2,3,5,7,9,11} },
            { "dorian", {0,2,3,5,7,9,10} }, { "phrygian", {0,1,3,5,7,8,10} },
            { "mixolydian", {0,2,4,5,7,9,10} }, { "pentatonic_major", {0,2,4,7,9} },
            { "pentatonic_minor", {0,3,5,7,10} }, { "blues", {0,3,5,6,7,10} },
            { "chromatic", {0,1,2,3,4,5,6,7,8,9,10,11} }
        };
        std::vector<AutoTunePreset> out;
        for (int r = 0; r < 12; ++r) {
            for (const auto& sc : scales) {
                AutoTunePreset p;
                p.rootPitchClass = r;
                p.scaleName = sc.name;
                p.id = juce::String(roots[r]).toLowerCase() + "_" + sc.name;
                p.name = juce::String(roots[r]) + " " + juce::String(sc.name).replaceCharacter('_', ' ');
                for (int i : sc.iv) p.allowedPitchClasses.push_back((r + i) % 12);
                const bool minorish = p.scaleName.contains("minor") || p.scaleName == "phrygian" || p.scaleName == "blues";
                p.retuneSpeed = minorish ? 0.85f : 0.62f;
                p.humanize = minorish ? 0.16f : 0.36f;
                p.drive = minorish ? 0.24f : 0.14f;
                p.reverbSend = minorish ? 0.25f : 0.18f;
                out.push_back(std::move(p));
            }
        }
        return out;
    }
};
