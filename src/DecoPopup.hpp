#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

#include "AIDecoEngine.hpp"

class DecoPopup : public geode::Popup {
protected:
    EditorUI* m_editorUI = nullptr;
    int m_styleIndex = 0;
    int m_density = 5;
    float m_creativity = 0.6f;
    bool m_includeGlow = true;
    bool m_includeParticles = true;
    bool m_includeFrame = true;
    bool m_previewOnOpen = false;
    bool m_previewActive = false;
    std::vector<PreviewDecoObject> m_previewObjects;
    cocos2d::CCMenuItemSpriteExtra* m_applyPreviewButton = nullptr;
    cocos2d::CCMenuItemSpriteExtra* m_cancelPreviewButton = nullptr;

    cocos2d::CCLabelBMFont* m_styleNameLabel = nullptr;
    cocos2d::CCLabelBMFont* m_styleDescLabel = nullptr;
    cocos2d::CCLabelBMFont* m_densityLabel = nullptr;
    cocos2d::CCLabelBMFont* m_statusLabel = nullptr;
    geode::TextInput* m_promptInput = nullptr;

    bool init(EditorUI* editorUI, bool previewOnOpen);
    void refreshStyleUI();
    void discardPreview();
    void onEnter() override;
    void onExit() override;

    void onPrevStyle(cocos2d::CCObject*);
    void onNextStyle(cocos2d::CCObject*);
    void onDensityChanged(cocos2d::CCObject* sender);
    void onToggleGlow(cocos2d::CCObject* sender);
    void onToggleParticles(cocos2d::CCObject* sender);
    void onToggleFrame(cocos2d::CCObject* sender);
    void onToggleAutoSelect(cocos2d::CCObject* sender);
    void onGenerate(cocos2d::CCObject*);
    void onApplyPreview(cocos2d::CCObject*);
    void onCancelPreview(cocos2d::CCObject*);

public:
    static DecoPopup* create(EditorUI* editorUI, bool previewOnOpen = false);
};
