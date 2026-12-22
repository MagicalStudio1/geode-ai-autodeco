#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <vector>
#include "core/Deco.hpp"

class DecoPopup : public geode::Popup {
protected:
    EditorUI* m_editorUI = nullptr;
    deco::Options m_options;
    int m_styleIndex = 0;
    int m_mixIndex = -1;    // -1 = khong tron

    std::vector<ButtonSprite*> m_styleButtons;
    cocos2d::CCDrawNode* m_canvas = nullptr;
    cocos2d::CCLabelBMFont* m_styleDescLabel = nullptr;
    cocos2d::CCLabelBMFont* m_mixLabel = nullptr;
    cocos2d::CCLabelBMFont* m_intensityLabel = nullptr;
    geode::TextInput* m_promptInput = nullptr;
    geode::TextInput* m_seedInput = nullptr;

    bool init(EditorUI* editorUI);
    void refresh();
    void drawPreview();
    void start(bool randomStyle);

    void onStyle(cocos2d::CCObject* sender);
    void onMix(cocos2d::CCObject* sender);
    void onMixPercent(cocos2d::CCObject*);
    void onIntensity(cocos2d::CCObject* sender);
    void onOption(cocos2d::CCObject* sender);
    void onPreview(cocos2d::CCObject*);
    void onRandom(cocos2d::CCObject*);
    void onClear(cocos2d::CCObject*);

public:
    static DecoPopup* create(EditorUI* editorUI);
};
