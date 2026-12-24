#include "AIDecoEngine.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <random>
#include <sstream>
#include <utility>

using namespace geode::prelude;

namespace {

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

float randRange(std::mt19937& rng, float minVal, float maxVal) {
    if (minVal >= maxVal) return minVal;
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(rng);
}

bool rollChance(std::mt19937& rng, float chance) {
    std::uniform_real_distribution<float> dist(0.f, 1.f);
    return dist(rng) <= chance;
}

std::string foldVietnamese(std::string value) {
    value = toLower(std::move(value));
    const std::pair<const char*, const char*> replacements[] = {
        {"á", "a"}, {"à", "a"}, {"ả", "a"}, {"ã", "a"}, {"ạ", "a"},
        {"ă", "a"}, {"ắ", "a"}, {"ằ", "a"}, {"ẳ", "a"}, {"ẵ", "a"}, {"ặ", "a"},
        {"â", "a"}, {"ấ", "a"}, {"ầ", "a"}, {"ẩ", "a"}, {"ẫ", "a"}, {"ậ", "a"},
        {"é", "e"}, {"è", "e"}, {"ẻ", "e"}, {"ẽ", "e"}, {"ẹ", "e"},
        {"ê", "e"}, {"ế", "e"}, {"ề", "e"}, {"ể", "e"}, {"ễ", "e"}, {"ệ", "e"},
        {"í", "i"}, {"ì", "i"}, {"ỉ", "i"}, {"ĩ", "i"}, {"ị", "i"},
        {"ó", "o"}, {"ò", "o"}, {"ỏ", "o"}, {"õ", "o"}, {"ọ", "o"},
        {"ô", "o"}, {"ố", "o"}, {"ồ", "o"}, {"ổ", "o"}, {"ỗ", "o"}, {"ộ", "o"},
        {"ơ", "o"}, {"ớ", "o"}, {"ờ", "o"}, {"ở", "o"}, {"ỡ", "o"}, {"ợ", "o"},
        {"ú", "u"}, {"ù", "u"}, {"ủ", "u"}, {"ũ", "u"}, {"ụ", "u"},
        {"ư", "u"}, {"ứ", "u"}, {"ừ", "u"}, {"ử", "u"}, {"ữ", "u"}, {"ự", "u"},
        {"ý", "y"}, {"ỳ", "y"}, {"ỷ", "y"}, {"ỹ", "y"}, {"ỵ", "y"}, {"đ", "d"}
    };
    for (auto const& [from, to] : replacements) {
        std::string needle = from;
        std::string replacement = to;
        size_t pos = 0;
        while ((pos = value.find(needle, pos)) != std::string::npos) {
            value.replace(pos, needle.size(), replacement);
            pos += replacement.size();
        }
    }
    for (char& ch : value) {
        unsigned char c = static_cast<unsigned char>(ch);
        if (!std::isalnum(c)) ch = ' ';
    }
    return value;
}

// Parse Vietnamese/English imagination prompt keywords to creatively shift palette & mood
struct PromptModifiers {
    bool hasColorOverride = false;
    ColorRGB colorOverride { 255, 255, 255 };
    float scaleBoost = 1.0f;
    float densityBoost = 1.0f;
    float glowBoost = 1.0f;
    std::string note;
};

PromptModifiers parsePrompt(const std::string& rawPrompt) {
    PromptModifiers mod;
    if (rawPrompt.empty()) return mod;

    const std::string p = foldVietnamese(rawPrompt);

    auto contains = [&](std::initializer_list<const char*> words) {
        for (auto word : words) {
            const std::string term = foldVietnamese(word);
            size_t pos = p.find(term);
            while (pos != std::string::npos) {
                const bool leftBoundary = pos == 0 || p[pos - 1] == ' ';
                const size_t end = pos + term.size();
                const bool rightBoundary = end == p.size() || p[end] == ' ';
                if (leftBoundary && rightBoundary) return true;
                pos = p.find(term, pos + 1);
            }
        }
        return false;
    };

    if (contains({"lua", "lửa", "fire", "lava", "do", "đỏ", "red"})) {
        mod.hasColorOverride = true;
        mod.colorOverride = { 255, 70, 35 };
        mod.note += "tone lua/do ";
    } else if (contains({"bang", "băng", "ice", "xanh duong", "blue", "cyan", "ngoc", "ngọc"})) {
        mod.hasColorOverride = true;
        mod.colorOverride = { 70, 235, 255 };
        mod.note += "tone bang/cyan ";
    } else if (contains({"vang", "vàng", "gold", "nang", "nắng", "sun", "yellow"})) {
        mod.hasColorOverride = true;
        mod.colorOverride = { 255, 210, 65 };
        mod.note += "tone vang/gold ";
    } else if (contains({"tim", "tím", "purple", "galaxy", "violet"})) {
        mod.hasColorOverride = true;
        mod.colorOverride = { 185, 95, 255 };
        mod.note += "tone tim/galaxy ";
    } else if (contains({"xanh la", "xanh lá", "green", "rung", "rừng", "cay", "cây", "la", "lá"})) {
        mod.hasColorOverride = true;
        mod.colorOverride = { 85, 235, 115 };
        mod.note += "tone rung/xanh la ";
    } else if (contains({"hong", "hồng", "pink", "pastel"})) {
        mod.hasColorOverride = true;
        mod.colorOverride = { 255, 120, 205 };
        mod.note += "tone hong/pastel ";
    }

    if (contains({"sang", "sáng", "glow", "ruc", "rực", "phat sang", "phát sáng", "bright"})) {
        mod.glowBoost = 1.45f;
        mod.note += "+glow ";
    }
    if (contains({"nhieu", "nhiều", "day", "dày", "dense", "phuc tap", "phức tạp"})) {
        mod.densityBoost = 1.5f;
        mod.note += "+mat do ";
    } else if (contains({"nhe", "nhẹ", "toi gian", "tối giản", "minimal", "clean", "don gian", "đơn giản"})) {
        mod.densityBoost = 0.65f;
        mod.note += "+toi gian ";
    }
    if (contains({"to", "lon", "lớn", "big", "giant"})) {
        mod.scaleBoost = 1.3f;
        mod.note += "+kich thuoc ";
    }

    return mod;
}

GameObject* spawnRuleObject(
    LevelEditorLayer* editorLayer,
    GameObject* target,
    const DecoPieceRule& rule,
    const DecoGenerationOptions& options,
    const PromptModifiers& promptMod,
    std::mt19937& rng,
    bool isGlowLayer
) {
    if (!editorLayer || !target) return nullptr;

    float spreadMul = 0.5f + options.creativity * 1.1f;
    float ox = randRange(rng, -rule.spreadX * spreadMul, rule.spreadX * spreadMul);
    float oy = randRange(rng, -rule.spreadY * spreadMul, rule.spreadY * spreadMul);

    auto targetPos = target->getPosition();
    auto pos = ccp(targetPos.x + ox, targetPos.y + oy);

    auto* obj = editorLayer->createObject(rule.objectID, pos, true);
    if (!obj) return nullptr;

    float targetScale = std::max(0.25f, target->getScale());
    float s = randRange(rng, rule.minScale, rule.maxScale) * targetScale * promptMod.scaleBoost;
    if (isGlowLayer) {
        s *= (0.85f + 0.3f * promptMod.glowBoost);
    }
    obj->setScale(s);

    float rot = rule.baseRotOffset;
    if (rule.alignToAngle) {
        rot += target->getRotation();
    }
    rot += randRange(rng, -rule.rotJitter * options.creativity, rule.rotJitter * options.creativity);
    obj->setRotation(rot);

    // Layering relative to target object
    obj->m_zLayer = static_cast<ZLayer>(std::clamp(rule.zLayer, -3, 9));
    obj->m_zOrder = target->m_zOrder + rule.zOrderOffset;

    // Color & opacity
    ColorRGB c = promptMod.hasColorOverride ? promptMod.colorOverride : rule.tint;
    obj->setColor({ c.r, c.g, c.b });
    float op = std::clamp(rule.opacity * (isGlowLayer ? promptMod.glowBoost : 1.0f), 0.1f, 1.0f);
    obj->setOpacity(static_cast<GLubyte>(op * 255.f));

    if (rule.useBlending && obj->m_baseColor) {
        obj->m_baseColor->m_defaultColorID = 1004; // fallback additive-like slot
    }

    return obj;
}

} // namespace

namespace AIDecoEngine {

GeneratedDecoResult decorateObject(
    LevelEditorLayer* editorLayer,
    GameObject* target,
    const DecoStylePreset& preset,
    const DecoGenerationOptions& options,
    std::mt19937& rng,
    CCArray* outCreated
) {
    GeneratedDecoResult res;
    if (!editorLayer || !target) return res;

    auto promptMod = parsePrompt(options.prompt);
    float densityFactor = (std::clamp(options.density, 1, 10) / 5.0f) * promptMod.densityBoost;

    const int objectBudget = std::clamp(options.maxObjects, 0, 1000);
    auto emitGroup = [&](const std::vector<DecoPieceRule>& rules, int baseRepeats, bool isGlow) {
        int repeats = std::max(1, static_cast<int>(std::round(baseRepeats * densityFactor)));
        for (int r = 0; r < repeats && res.createdCount < objectBudget; ++r) {
            for (auto const& rule : rules) {
                if (res.createdCount >= objectBudget) break;
                if (!rollChance(rng, std::clamp(rule.spawnChance * (0.7f + 0.3f * options.creativity), 0.1f, 1.0f))) {
                    continue;
                }
                if (auto* created = spawnRuleObject(editorLayer, target, rule, options, promptMod, rng, isGlow)) {
                    if (outCreated) outCreated->addObject(created);
                    res.createdCount++;
                }
            }
        }
    };

    // Always place base overlays (1x pass for clean structure)
    for (auto const& rule : preset.baseOverlays) {
        if (res.createdCount >= objectBudget) break;
        if (rollChance(rng, rule.spawnChance)) {
            if (auto* created = spawnRuleObject(editorLayer, target, rule, options, promptMod, rng, false)) {
                if (outCreated) outCreated->addObject(created);
                res.createdCount++;
            }
        }
    }

    if (options.includeGlow) {
        emitGroup(preset.glowLayers, 1, true);
    }
    if (options.includeFrameDetails) {
        emitGroup(preset.frameDetails, 1, false);
    }
    if (options.includeParticles) {
        emitGroup(preset.accentParticles, 2, false);
    }

    return res;
}

GeneratedDecoResult decorateSelectedObjects(
    EditorUI* editorUI,
    const DecoGenerationOptions& options
) {
    GeneratedDecoResult total;
    if (!editorUI || !editorUI->m_editorLayer) {
        total.summary = "Khong tim thay EditorLayer.";
        return total;
    }

    auto* targets = editorUI->getSelectedObjects();
    if (!targets || targets->count() == 0) {
        total.summary = "Hay chon it nhat 1 object truoc khi Auto Deco!";
        return total;
    }

    std::random_device rd;
    uint32_t seed = (options.seed == 0) ? rd() : options.seed;
    total.usedSeed = seed;
    std::mt19937 rng(seed);

    auto const& preset = DecoStyles::getById(options.styleId);
    auto* createdAll = CCArray::create();

    const int totalBudget = std::clamp(options.maxObjects, 0, 1000);
    for (auto* obj : CCArrayExt<GameObject*>(targets)) {
        const int remaining = totalBudget - total.createdCount;
        if (remaining <= 0) break;
        auto objectOptions = options;
        objectOptions.maxObjects = remaining;
        auto r = decorateObject(editorUI->m_editorLayer, obj, preset, objectOptions, rng, createdAll);
        total.createdCount += r.createdCount;
    }

    if (options.previewOnly) {
        for (auto* obj : CCArrayExt<GameObject*>(createdAll)) {
            const GLubyte finalOpacity = obj->getOpacity();
            total.previewObjects.push_back({ obj, finalOpacity });
            obj->setOpacity(static_cast<GLubyte>(std::max(36, static_cast<int>(finalOpacity * 0.42f))));
        }
    } else if (createdAll->count() > 0 && editorUI->m_editorLayer->m_undoObjects) {
        // Register one undo action for all objects in this generation.
        auto* undoObj = UndoObject::createWithArray(createdAll, UndoCommand::Paste);
        if (undoObj) {
            editorUI->m_editorLayer->m_undoObjects->addObject(undoObj);
        }
    }

    std::ostringstream oss;
    if (options.previewOnly) {
        oss << "Preview: " << total.createdCount << " deco (" << preset.displayName
            << ") | Seed: " << seed;
    } else {
        oss << "Da tao " << total.createdCount << " deco (" << preset.displayName
            << ") | Seed: " << seed;
    }
    total.summary = oss.str();

    return total;
}

} // namespace AIDecoEngine
