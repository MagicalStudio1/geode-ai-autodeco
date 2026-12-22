#include "PreviewBar.hpp"

using namespace geode::prelude;

void PreviewBar::open(EditorUI* editorUI, CCArray* targets, deco::Options const& options) {
    if (!editorUI) return;
    if (auto* old = editorUI->getChildByID("preview-bar"_spr)) {
        old->removeFromParent();
    }
    auto* bar = new PreviewBar();
    if (!bar->init(editorUI, targets, options)) {
        delete bar;
        return;
    }
    bar->autorelease();
    bar->setID("preview-bar"_spr);
    editorUI->addChild(bar, 100);
    bar->run();
}

bool PreviewBar::init(EditorUI* editorUI, CCArray* targets, deco::Options const& options) {
    if (!CCNode::init()) return false;
    m_editorUI = editorUI;
    m_targets = targets;
    m_options = options;

    auto win = CCDirector::get()->getWinSize();
    this->setPosition({ win.width / 2.f, win.height - 62.f });

    m_label = CCLabelBMFont::create("", "bigFont.fnt");
    m_label->setPosition({ 0.f, 20.f });
    this->addChild(m_label);

    auto* menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    this->addChild(menu);

    auto add = [&](char const* text, char const* bg, SEL_MenuHandler sel, float x) {
        auto* spr = ButtonSprite::create(text, "goldFont.fnt", bg, .8f);
        spr->setScale(.6f);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, sel);
        btn->setPosition({ x, 0.f });
        menu->addChild(btn);
    };
    add("Giu", "GJ_button_01.png", menu_selector(PreviewBar::onKeep), -75.f);
    add("Thu lai", "GJ_button_02.png", menu_selector(PreviewBar::onReroll), 0.f);
    add("Bo", "GJ_button_06.png", menu_selector(PreviewBar::onDiscard), 75.f);
    return true;
}

void PreviewBar::run() {
    m_result = AIDecoEngine::generate(m_editorUI->m_editorLayer, m_targets, m_options);
    m_label->setString(m_result.summary.c_str());
    m_label->limitLabelWidth(300.f, .4f, .1f);
}

void PreviewBar::onKeep(CCObject*) {
    this->removeFromParent();
}

void PreviewBar::onReroll(CCObject*) {
    AIDecoEngine::discard(m_editorUI, m_result);
    m_options.seed = AIDecoEngine::randomSeed();
    this->run();
}

void PreviewBar::onDiscard(CCObject*) {
    AIDecoEngine::discard(m_editorUI, m_result);
    this->removeFromParent();
}
