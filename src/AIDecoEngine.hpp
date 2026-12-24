#pragma once

#include <random>
#include <string>
#include <vector>
#include <Geode/Geode.hpp>
#include "DecoStyles.hpp"

struct DecoGenerationOptions {
    std::string styleId = "neon";
    std::string prompt = "";       // Optional imagination text prompt
    int density = 5;               // 1 - 10
    float creativity = 0.6f;       // 0.0 - 1.0 (jitter / variation)
    uint32_t seed = 0;             // 0 = random each run
    int maxObjects = 120;          // Safety budget per generation
    bool includeGlow = true;
    bool includeParticles = true;
    bool includeFrameDetails = true;
};

struct GeneratedDecoResult {
    int createdCount = 0;
    uint32_t usedSeed = 0;
    std::string summary;
};

namespace AIDecoEngine {
    GeneratedDecoResult decorateSelectedObjects(
        EditorUI* editorUI,
        const DecoGenerationOptions& options
    );

    GeneratedDecoResult decorateObject(
        LevelEditorLayer* editorLayer,
        GameObject* target,
        const DecoStylePreset& preset,
        const DecoGenerationOptions& options,
        std::mt19937& rng,
        cocos2d::CCArray* outCreated
    );
}
