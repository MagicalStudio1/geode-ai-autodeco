#pragma once

#include <Geode/Geode.hpp>
#include "AIDecoEngine.hpp"
#include "ai/Taste.hpp"

// Thanh Giu / Thu lai / Bo hien tren Editor sau khi sinh deco.
class PreviewBar : public cocos2d::CCNode {
protected:
    EditorUI* m_editorUI = nullptr;
    geode::Ref<cocos2d::CCArray> m_targets;
    deco::Options m_options;
    deco::Options m_base;       // lua chon goc truoc khi AI de xuat
    bool m_aiPick = false;      // Thu lai se de xuat lai ca phong cach
    bool m_keepStyle = false;
    GeneratedDeco m_result;
    cocos2d::CCLabelBMFont* m_label = nullptr;

    bool init(EditorUI* editorUI, cocos2d::CCArray* targets, deco::Options const& options);
    void run();
    void learn(bool kept);

    void onKeep(cocos2d::CCObject*);
    void onReroll(cocos2d::CCObject*);
    void onDiscard(cocos2d::CCObject*);

public:
    // Ban xem truoc cu (neu con) duoc coi la da giu.
    static void open(EditorUI* editorUI, cocos2d::CCArray* targets, deco::Options const& options,
        deco::Options const* base = nullptr, bool keepStyle = false);
};
