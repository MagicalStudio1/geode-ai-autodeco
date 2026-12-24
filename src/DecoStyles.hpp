#pragma once

#include <string>
#include <vector>
#include <Geode/Geode.hpp>

struct ColorRGB {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

struct DecoPieceRule {
    int objectID;
    int zLayer;         // GD zLayer (-3 to 9)
    int zOrderOffset;   // relative offset
    float minScale;
    float maxScale;
    float spreadX;      // relative spread around base object
    float spreadY;
    float baseRotOffset;
    float rotJitter;    // random rotation variance (degrees)
    bool useBlending;
    bool alignToAngle;  // follow target object rotation
    float spawnChance;  // 0.0 - 1.0
    ColorRGB tint;
    float opacity;      // 0.0 - 1.0
};

struct DecoStylePreset {
    std::string id;
    std::string displayName;
    std::string description;
    ColorRGB primaryColor;
    ColorRGB secondaryColor;
    ColorRGB glowColor;
    std::vector<DecoPieceRule> baseOverlays;     // outlines / fills / textures on object
    std::vector<DecoPieceRule> glowLayers;       // ambient glow & halos
    std::vector<DecoPieceRule> accentParticles;  // floating dots, sparks, leaves, tech bits
    std::vector<DecoPieceRule> frameDetails;     // corners, connectors, spikes-deco
};

namespace DecoStyles {
    const std::vector<DecoStylePreset>& getAll();
    const DecoStylePreset& getById(const std::string& id);
    int getIndexById(const std::string& id);
    std::string inferStyleId(const std::string& prompt, const std::string& fallbackId);
}
