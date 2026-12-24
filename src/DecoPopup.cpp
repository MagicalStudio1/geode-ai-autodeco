#include "DecoPopup.hpp"
#include "DecoStyles.hpp"
#include "AIDecoEngine.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

using namespace geode::prelude;

DecoPopup* DecoPopup::create(EditorUI* editorUI, bool previewOnOpen) {
    auto ret = new DecoPopup();
    if (ret->init(editorUI, previewOnOpen)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool DecoPopup::init(EditorUI* editorUI, bool previewOnOpen) {
    if (!Popup::init(410.f, 270.f)) return false;

    m_editorUI = editorUI;
    m_previewOnOpen = previewOnOpen;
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

    // Preview, apply, and cancel controls
    auto actionMenu = CCMenu::create();
    actionMenu->setPosition({ cx, 42.f });
    m_mainLayer->addChild(actionMenu);

    auto genSpr = ButtonSprite::create("Preview", "goldFont.fnt", "GJ_button_01.png", 0.85f);
    genSpr->setScale(0.72f);
    auto genBtn = CCMenuItemSpriteExtra::create(genSpr, this, menu_selector(DecoPopup::onGenerate));
    genBtn->setPosition({ -118.f, 0.f });
    actionMenu->addChild(genBtn);

    auto applySpr = ButtonSprite::create("Apply", "goldFont.fnt", "GJ_button_01.png", 0.85f);
    applySpr->setScale(0.72f);
    m_applyPreviewButton = CCMenuItemSpriteExtra::create(applySpr, this, menu_selector(DecoPopup::onApplyPreview));
    m_applyPreviewButton->setPosition({ 0.f, 0.f });
    m_applyPreviewButton->setVisible(false);
    actionMenu->addChild(m_applyPreviewButton);

    auto cancelSpr = ButtonSprite::create("Cancel", "goldFont.fnt", "GJ_button_06.png", 0.85f);
    cancelSpr->setScale(0.72f);
    m_cancelPreviewButton = CCMenuItemSpriteExtra::create(cancelSpr, this, menu_selector(DecoPopup::onCancelPreview));
    m_cancelPreviewButton->setPosition({ 118.f, 0.f });
    m_cancelPreviewButton->setVisible(false);
    actionMenu->addChild(m_cancelPreviewButton);

    // Status label
    m_statusLabel = CCLabelBMFont::create("Preview truoc, Apply de xac nhan hoac Cancel de bo.", "bigFont.fnt");
    m_statusLabel->setScale(0.26f);
    m_statusLabel->setPosition({ cx, 16.f });
    m_mainLayer->addChild(m_statusLabel);

    this->refreshStyleUI();
    return true;
}

void DecoPopup::onEnter() {
    Popup::onEnter();
    if (m_previewOnOpen) {
        m_previewOnOpen = false;
        this->onGenerate(nullptr);
    }
}

void DecoPopup::onExit() {
    this->discardPreview();
    Popup::onExit();
}

void DecoPopup::discardPreview() {
    if (m_previewActive && m_editorUI && m_editorUI->m_editorLayer) {
        for (auto const& entry : m_previewObjects) {
            if (entry.object) {
                m_editorUI->m_editorLayer->removeObject(entry.object, true);
            }
        }
    }
    m_previewObjects.clear();
    m_previewActive = false;
    if (m_applyPreviewButton) m_applyPreviewButton->setVisible(false);
    if (m_cancelPreviewButton) m_cancelPreviewButton->setVisible(false);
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
    if (m_previewActive) this->discardPreview();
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
    opts.previewOnly = true;

    auto result = AIDecoEngine::decorateSelectedObjects(m_editorUI, opts);
    m_previewObjects = std::move(result.previewObjects);
    m_previewActive = !m_previewObjects.empty();
    if (m_previewActive) {
        m_applyPreviewButton->setVisible(true);
        m_cancelPreviewButton->setVisible(true);
    }
    m_statusLabel->setString(result.summary.c_str());

    if (m_previewActive) {
        Notification::create("Preview ready. Apply to keep it or Cancel to discard.", NotificationIcon::Info)->show();
    } else {
        Notification::create(result.summary, NotificationIcon::Warning)->show();
    }
}

void DecoPopup::onApplyPreview(CCObject*) {
    if (!m_previewActive || !m_editorUI || !m_editorUI->m_editorLayer) return;

    auto* created = CCArray::create();
    for (auto const& entry : m_previewObjects) {
        if (!entry.object) continue;
        entry.object->setOpacity(entry.finalOpacity);
        created->addObject(entry.object);
    }

    auto* undoObjects = m_editorUI->m_editorLayer->m_undoObjects;
    auto* undoAction = undoObjects ? UndoObject::createWithArray(created, UndoCommand::Paste) : nullptr;
    if (!undoAction) {
        for (auto const& entry : m_previewObjects) {
            if (entry.object) {
                entry.object->setOpacity(static_cast<GLubyte>(std::max(36, static_cast<int>(entry.finalOpacity * 0.42f))));
            }
        }
        m_statusLabel->setString("Apply failed; preview is still staged. Cancel to discard.");
        Notification::create("Could not register the edit. Preview is still safe to cancel.", NotificationIcon::Warning)->show();
        return;
    }

    undoObjects->addObject(undoAction);
    const auto count = m_previewObjects.size();
    m_previewObjects.clear();
    m_previewActive = false;
    m_applyPreviewButton->setVisible(false);
    m_cancelPreviewButton->setVisible(false);
    m_statusLabel->setString(fmt::format("Applied {} deco. Ctrl+Z to undo.", count).c_str());
    Notification::create("Decoration applied. Ctrl+Z to undo.", NotificationIcon::Success)->show();
}

void DecoPopup::onCancelPreview(CCObject*) {
    if (!m_previewActive) return;
    this->discardPreview();
    m_statusLabel->setString("Preview discarded; the level was not changed.");
    Notification::create("Preview discarded.", NotificationIcon::Info)->show();
}
