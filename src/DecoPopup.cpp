#include "DecoPopup.hpp"
#include "DecoStyles.hpp"
#include "AIDecoEngine.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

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
    if (!Popup::init(410.f, 270.f)) return false;

    m_editorUI = editorUI;
    this->setTitle("AI Auto Deco - Offline AI");

    auto defaultStyle = Mod::get()->getSettingValue<std::string>("default-style");
    m_styleIndex = DecoStyles::getIndexById(defaultStyle);
    m_density = std::clamp(static_cast<int>(Mod::get()->getSettingValue<int64_t>("imagination-density")), 1, 10);

    auto winSize = m_mainLayer->getContentSize();
    float cx = winSize.width / 2.f;

    // Style selector row
    auto styleMenu = CCMenu::create();
    styleMenu->setPosition({ cx, winSize.height - 62.f });
    m_mainLayer->addChild(styleMenu);

    auto prevBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png"),
        this, menu_selector(DecoPopup::onPrevStyle)
    );
    prevBtn->setPosition({ -130.f, 0.f });
    styleMenu->addChild(prevBtn);

    auto nextBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png"),
        this, menu_selector(DecoPopup::onNextStyle)
    );
    nextBtn->setPosition({ 130.f, 0.f });
    styleMenu->addChild(nextBtn);

    m_styleNameLabel = CCLabelBMFont::create("", "goldFont.fnt");
    m_styleNameLabel->setScale(0.7f);
    m_styleNameLabel->setPosition({ cx, winSize.height - 60.f });
    m_mainLayer->addChild(m_styleNameLabel);

    m_styleDescLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_styleDescLabel->setScale(0.28f);
    m_styleDescLabel->setPosition({ cx, winSize.height - 82.f });
    m_mainLayer->addChild(m_styleDescLabel);

    // Imagination prompt input
    auto promptTitle = CCLabelBMFont::create("AI offline: y tuong, mau sac, mat do (khong can API):", "bigFont.fnt");
    promptTitle->setScale(0.28f);
    promptTitle->setPosition({ cx, winSize.height - 106.f });
    m_mainLayer->addChild(promptTitle);

    m_promptInput = TextInput::create(310.f, "Nhap y tuong trang tri...");
    m_promptInput->setPosition({ cx, winSize.height - 128.f });
    m_mainLayer->addChild(m_promptInput);

    // Density slider
    m_densityLabel = CCLabelBMFont::create(
        fmt::format("Mat do: {}/10", m_density).c_str(),
        "bigFont.fnt"
    );
    m_densityLabel->setScale(0.32f);
    m_densityLabel->setPosition({ cx, winSize.height - 154.f });
    m_mainLayer->addChild(m_densityLabel);

    auto slider = Slider::create(this, menu_selector(DecoPopup::onDensityChanged), 0.7f);
    slider->setValue((m_density - 1) / 9.f);
    slider->setPosition({ cx, winSize.height - 170.f });
    m_mainLayer->addChild(slider);

    // Toggles row
    auto toggleMenu = CCMenu::create();
    toggleMenu->setPosition({ cx, winSize.height - 196.f });
    m_mainLayer->addChild(toggleMenu);

    auto makeToggle = [&](const char* label, bool initial, SEL_MenuHandler sel, float x) {
        auto tog = CCMenuItemToggler::createWithStandardSprites(this, sel, 0.55f);
        tog->toggle(initial);
        tog->setPosition({ x, 0.f });
        toggleMenu->addChild(tog);

        auto lbl = CCLabelBMFont::create(label, "bigFont.fnt");
        lbl->setScale(0.26f);
        lbl->setAnchorPoint({ 0.f, 0.5f });
        lbl->setPosition({ x + 16.f, 0.f });
        toggleMenu->addChild(lbl);
    };

    makeToggle("Glow", m_includeGlow, menu_selector(DecoPopup::onToggleGlow), -168.f);
    makeToggle("Hat sang", m_includeParticles, menu_selector(DecoPopup::onToggleParticles), -82.f);
    makeToggle("Chi tiet vien", m_includeFrame, menu_selector(DecoPopup::onToggleFrame), 5.f);

    bool autoSelect = Mod::get()->getSettingValue<bool>("auto-deco-on-select");
    makeToggle("Auto khi chon", autoSelect, menu_selector(DecoPopup::onToggleAutoSelect), 105.f);

    // Generate button
    auto actionMenu = CCMenu::create();
    actionMenu->setPosition({ cx, 42.f });
    m_mainLayer->addChild(actionMenu);

    auto genSpr = ButtonSprite::create("Tu Dong Deco", "goldFont.fnt", "GJ_button_01.png", 0.85f);
    genSpr->setScale(0.85f);
    auto genBtn = CCMenuItemSpriteExtra::create(genSpr, this, menu_selector(DecoPopup::onGenerate));
    actionMenu->addChild(genBtn);

    // Status label
    m_statusLabel = CCLabelBMFont::create("Chon object trong editor roi nhan Tu Dong Deco.", "bigFont.fnt");
    m_statusLabel->setScale(0.26f);
    m_statusLabel->setPosition({ cx, 16.f });
    m_mainLayer->addChild(m_statusLabel);

    this->refreshStyleUI();
    return true;
}

void DecoPopup::refreshStyleUI() {
    auto const& all = DecoStyles::getAll();
    if (all.empty()) return;
    auto const& preset = all[m_styleIndex % all.size()];
    m_styleNameLabel->setString(preset.displayName.c_str());
    m_styleDescLabel->setString(preset.description.c_str());
}

void DecoPopup::onPrevStyle(CCObject*) {
    auto const& all = DecoStyles::getAll();
    m_styleIndex = (m_styleIndex - 1 + static_cast<int>(all.size())) % static_cast<int>(all.size());
    this->refreshStyleUI();
}

void DecoPopup::onNextStyle(CCObject*) {
    auto const& all = DecoStyles::getAll();
    m_styleIndex = (m_styleIndex + 1) % static_cast<int>(all.size());
    this->refreshStyleUI();
}

void DecoPopup::onDensityChanged(CCObject* sender) {
    if (auto* slider = static_cast<SliderThumb*>(sender)) {
        m_density = std::clamp(1 + static_cast<int>(std::round(slider->getValue() * 9.f)), 1, 10);
        m_densityLabel->setString(fmt::format("Mat do: {}/10", m_density).c_str());
    }
}

void DecoPopup::onToggleGlow(CCObject* sender) {
    m_includeGlow = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
}

void DecoPopup::onToggleParticles(CCObject* sender) {
    m_includeParticles = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
}

void DecoPopup::onToggleFrame(CCObject* sender) {
    m_includeFrame = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
}

void DecoPopup::onToggleAutoSelect(CCObject* sender) {
    bool enabled = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
    Mod::get()->setSettingValue<bool>("auto-deco-on-select", enabled);
}

void DecoPopup::onGenerate(CCObject*) {
    auto const& all = DecoStyles::getAll();
    if (all.empty()) return;
    const std::string prompt = m_promptInput ? m_promptInput->getString() : "";
    if (!prompt.empty()) {
        const std::string inferred = DecoStyles::inferStyleId(prompt, all[m_styleIndex % all.size()].id);
        m_styleIndex = DecoStyles::getIndexById(inferred);
        this->refreshStyleUI();
    }
    auto const& preset = all[m_styleIndex % all.size()];
    DecoGenerationOptions opts;
    opts.styleId = preset.id;
    opts.prompt = prompt;
    opts.density = m_density;
    opts.creativity = m_creativity;
    opts.includeGlow = m_includeGlow;
    opts.includeParticles = m_includeParticles;
    opts.includeFrameDetails = m_includeFrame;

    auto result = AIDecoEngine::decorateSelectedObjects(m_editorUI, opts);
    m_statusLabel->setString(result.summary.c_str());

    if (result.createdCount > 0) {
        Notification::create(result.summary, NotificationIcon::Success)->show();
    } else {
        Notification::create(result.summary, NotificationIcon::Warning)->show();
    }
}
