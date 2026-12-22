#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>
#include "core/Deco.hpp"

struct GeneratedDeco {
    geode::Ref<cocos2d::CCArray> objects;
    geode::Ref<UndoObject> undo;
    int count = 0;
    std::string summary;
};

namespace AIDecoEngine {
    // Cac object dang chon co the trang tri (bo qua trigger, portal, orb, deco khong va cham).
    geode::Ref<cocos2d::CCArray> collectTargets(EditorUI* editorUI);

    GeneratedDeco generate(
        LevelEditorLayer* layer,
        cocos2d::CCArray* targets,
        deco::Options const& options
    );

    // Xoa lan sinh deco nay (dung cho nut "Bo" khi xem truoc).
    void discard(EditorUI* editorUI, GeneratedDeco const& result);

    deco::Options optionsFromSettings();
    uint32_t randomSeed();
}
