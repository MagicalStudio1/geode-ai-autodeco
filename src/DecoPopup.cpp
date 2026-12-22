#include "DecoPopup.hpp"
#include "AIDecoEngine.hpp"
#include "PreviewBar.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace {
    enum Option { Glow, Background, Effects, Frame, Optimize, AutoSelect };
}

DecoPopup* DecoPopup::create(EditorUI* editorUI) {
    auto ret = new DecoPopup();
    if (ret->init(editorUI)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool DecoPopup::init(EditorUI* editorUI) {
    if (!Popup::init(440.f, 300.f)) return false;

    m_editorUI = editorUI;
    this->setTitle("AI Auto Deco");

    auto* mod = Mod::get();
    m_options = AIDecoEngine::optionsFromSettings();
    m_options.glow = mod->getSavedValue<bool>("glow", true);
    m_options.background = mod->getSavedValue<bool>("background", true);
    m_options.effects = mod->getSavedValue<bool>("effects", true);
    m_options.frame = mod->getSavedValue<bool>("frame", true);
    m_options.optimize = mod->getSavedValue<bool>("optimize", true);
    m_options.mixPercent = std::clamp<int>(mod->getSavedValue<int64_t>("mix-percent", 30), 10, 50);
    m_styleIndex = deco::styleIndex(m_options.styleId);

    float const cx = m_mainLayer->getContentSize().width / 2.f;

    auto label = [&](char const* text, float scale, float x, float y, char const* font = "bigFont.fnt") {
        auto* l = CCLabelBMFont::create(text, font);
        l->setScale(scale);
        l->setPosition({ x, y });
        m_mainLayer->addChild(l);
        return l;
    };

    auto* menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    m_mainLayer->addChild(menu);

    auto arrow = [&](char const* frame, float x, float y, float scale, int delta, SEL_MenuHandler sel) {
        auto* spr = CCSprite::createWithSpriteFrameName(frame);
        spr->setScale(scale);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, sel);
        btn->setPosition({ x, y });
        btn->setTag(delta);
        menu->addChild(btn);
    };

    auto button = [&](char const* text, char const* bg, float x, float y, float scale, SEL_MenuHandler sel) {
        auto* spr = ButtonSprite::create(text, "goldFont.fnt", bg, .8f);
        spr->setScale(scale);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, sel);
        btn->setPosition({ x, y });
        menu->addChild(btn);
    };

    // Phong cach chinh
    arrow("edit_leftBtn_001.png", cx - 140.f, 250.f, 1.f, -1, menu_selector(DecoPopup::onStyle));
    arrow("edit_rightBtn_001.png", cx + 140.f, 250.f, 1.f, 1, menu_selector(DecoPopup::onStyle));
    m_styleNameLabel = label("", .7f, cx, 254.f, "goldFont.fnt");
    m_styleDescLabel = label("", .28f, cx, 236.f);

    // Tron phong cach
    arrow("edit_leftBtn_001.png", cx - 160.f, 212.f, .65f, -1, menu_selector(DecoPopup::onMix));
    arrow("edit_rightBtn_001.png", cx + 80.f, 212.f, .65f, 1, menu_selector(DecoPopup::onMix));
    m_mixLabel = label("", .35f, cx - 40.f, 212.f);
    button("Ti le", "GJ_button_04.png", cx + 140.f, 212.f, .55f, menu_selector(DecoPopup::onMixPercent));

    m_promptInput = TextInput::create(330.f, "Y tuong, VD: ocean xanh lam, glow nhe");
    m_promptInput->setPosition({ cx, 182.f });
    m_mainLayer->addChild(m_promptInput);

    // Muc do chi tiet
    m_intensityLabel = label("", .32f, cx, 158.f);
    auto* slider = Slider::create(this, menu_selector(DecoPopup::onIntensity), .7f);
    slider->setValue(m_options.intensity / 100.f);
    slider->setPosition({ cx, 140.f });
    m_mainLayer->addChild(slider);

    auto toggle = [&](char const* text, int tag, bool initial, float x, float y) {
        auto* tog = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(DecoPopup::onOption), .55f);
        tog->toggle(initial);
        tog->setPosition({ x, y });
        tog->setTag(tag);
        menu->addChild(tog);
        auto* l = label(text, .3f, x + 16.f, y);
        l->setAnchorPoint({ 0.f, .5f });
    };

    toggle("Glow", Glow, m_options.glow, cx - 165.f, 114.f);
    toggle("Background", Background, m_options.background, cx - 40.f, 114.f);
    toggle("Hieu ung", Effects, m_options.effects, cx + 85.f, 114.f);
    toggle("Vien", Frame, m_options.frame, cx - 165.f, 90.f);
    toggle("Toi uu", Optimize, m_options.optimize, cx - 40.f, 90.f);
    toggle("Auto khi chon", AutoSelect, mod->getSettingValue<bool>("auto-deco-on-select"), cx + 85.f, 90.f);

    label("Seed (trong = ngau nhien)", .3f, cx - 85.f, 62.f);
    m_seedInput = TextInput::create(140.f, "Seed");
    m_seedInput->setCommonFilter(CommonFilter::Uint);
    m_seedInput->setMaxCharCount(9);
    m_seedInput->setPosition({ cx + 75.f, 62.f });
    m_mainLayer->addChild(m_seedInput);

    button("Xem truoc", "GJ_button_01.png", cx - 80.f, 26.f, .8f, menu_selector(DecoPopup::onPreview));
    button("Ngau nhien", "GJ_button_02.png", cx + 80.f, 26.f, .8f, menu_selector(DecoPopup::onRandom));

    this->refresh();
    return true;
}

void DecoPopup::refresh() {
    auto const& all = deco::styles();
    m_styleNameLabel->setString(all[m_styleIndex].name.c_str());
    m_styleDescLabel->setString(all[m_styleIndex].description.c_str());
    m_mixLabel->setString(m_mixIndex < 0
        ? "Tron voi: khong"
        : fmt::format("Tron: {} {}%", all[m_mixIndex].name, m_options.mixPercent).c_str());
    m_intensityLabel->setString(fmt::format("Muc do chi tiet: {}%", m_options.intensity).c_str());
}

void DecoPopup::onStyle(CCObject* sender) {
    int n = static_cast<int>(deco::styles().size());
    m_styleIndex = (m_styleIndex + static_cast<CCNode*>(sender)->getTag() + n) % n;
    this->refresh();
}

void DecoPopup::onMix(CCObject* sender) {
    int n = static_cast<int>(deco::styles().size()) + 1;   // them muc "khong"
    m_mixIndex = (m_mixIndex + 1 + static_cast<CCNode*>(sender)->getTag() + n) % n - 1;
    this->refresh();
}

void DecoPopup::onMixPercent(CCObject*) {
    m_options.mixPercent = m_options.mixPercent >= 50 ? 10 : m_options.mixPercent + 10;
    Mod::get()->setSavedValue<int64_t>("mix-percent", m_options.mixPercent);
    this->refresh();
}

void DecoPopup::onIntensity(CCObject* sender) {
    float v = static_cast<SliderThumb*>(sender)->getValue();
    m_options.intensity = std::clamp(static_cast<int>(std::round(v * 100.f)), 0, 100);
    Mod::get()->setSettingValue<int64_t>("intensity", m_options.intensity);
    this->refresh();
}

void DecoPopup::onOption(CCObject* sender) {
    auto* tog = static_cast<CCMenuItemToggler*>(sender);
    bool on = !tog->isToggled();    // isToggled() con la trang thai cu trong callback
    auto* mod = Mod::get();
    switch (tog->getTag()) {
        case Glow: mod->setSavedValue("glow", m_options.glow = on); break;
        case Background: mod->setSavedValue("background", m_options.background = on); break;
        case Effects: mod->setSavedValue("effects", m_options.effects = on); break;
        case Frame: mod->setSavedValue("frame", m_options.frame = on); break;
        case Optimize: mod->setSavedValue("optimize", m_options.optimize = on); break;
        case AutoSelect: mod->setSettingValue<bool>("auto-deco-on-select", on); break;
    }
}

void DecoPopup::start(bool randomStyle) {
    auto targets = AIDecoEngine::collectTargets(m_editorUI);
    if (targets->count() == 0) {
        Notification::create("Hay chon it nhat 1 block truoc!", NotificationIcon::Warning)->show();
        return;
    }

    auto const& all = deco::styles();
    auto options = m_options;
    options.seed = AIDecoEngine::randomSeed();
    if (auto parsed = numFromString<uint32_t>(std::string(m_seedInput->getString()))) {
        if (!randomStyle) options.seed = parsed.unwrap();
    }

    if (randomStyle) {
        options.styleId = all[options.seed % all.size()].id;
    } else {
        options.styleId = all[m_styleIndex].id;
        options.mixStyleId = m_mixIndex < 0 ? "" : all[m_mixIndex].id;
        options.prompt = std::string(m_promptInput->getString());
    }

    // Giu editorUI truoc khi dong popup.
    auto* editorUI = m_editorUI;
    this->onClose(nullptr);
    PreviewBar::open(editorUI, targets, options);
}

void DecoPopup::onPreview(CCObject*) {
    this->start(false);
}

void DecoPopup::onRandom(CCObject*) {
    this->start(true);
}
