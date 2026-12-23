#include "PreviewBar.hpp"

using namespace geode::prelude;

void PreviewBar::open(EditorUI* editorUI, CCArray* targets, deco::Options const& options,
    deco::Options const* base, bool keepStyle) {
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
    bar->m_aiPick = base != nullptr;
    if (base) bar->m_base = *base;
    bar->m_keepStyle = keepStyle;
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

void PreviewBar::learn(bool kept) {
    if (!m_result.count) return;
    ai::Taste taste;
    taste.load(Mod::get()->getSavedValue<std::string>("taste", ""));
    taste.learn(m_options, kept);
    Mod::get()->setSavedValue<std::string>("taste", taste.save());
}

void PreviewBar::onKeep(CCObject*) {
    this->learn(true);
    this->removeFromParent();
}

void PreviewBar::onReroll(CCObject*) {
    this->learn(false);
    AIDecoEngine::discard(m_editorUI, m_result);
    m_options.seed = AIDecoEngine::randomSeed();
    if (m_aiPick) {
        ai::Taste taste;
        taste.load(Mod::get()->getSavedValue<std::string>("taste", ""));
        // Giu nguyen cac lua chon goc cua nguoi dung khi de xuat lai.
        m_options = taste.suggest(m_base, m_options.seed, m_keepStyle);
    }
    this->run();
}

void PreviewBar::onDiscard(CCObject*) {
    this->learn(false);
    AIDecoEngine::discard(m_editorUI, m_result);
    this->removeFromParent();
}
