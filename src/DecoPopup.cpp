#include "DecoPopup.hpp"
#include "AIDecoEngine.hpp"
#include "PreviewBar.hpp"
#include "ai/Brain.hpp"
#include "ai/Taste.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace {
    enum Option { Glow, Background, Effects, Frame, Optimize, AutoSelect, Structure };

    constexpr float CANVAS_W = 210.f, CANVAS_H = 88.f;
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
    if (!Popup::init(470.f, 300.f)) return false;

    m_editorUI = editorUI;
    this->setTitle("AI Auto Deco");

    auto* mod = Mod::get();
    m_options = AIDecoEngine::optionsFromSettings();
    m_options.glow = mod->getSavedValue<bool>("glow", true);
    m_options.background = mod->getSavedValue<bool>("background", true);
    m_options.effects = mod->getSavedValue<bool>("effects", true);
    m_options.frame = mod->getSavedValue<bool>("frame", true);
    m_options.optimize = mod->getSavedValue<bool>("optimize", true);
    m_options.structure = mod->getSavedValue<bool>("structure", true);
    m_options.mixPercent = std::clamp<int>(mod->getSavedValue<int64_t>("mix-percent", 30), 10, 50);
    m_styleIndex = deco::styleIndex(m_options.styleId);

    auto label = [&](char const* text, float scale, float x, float y) {
        auto* l = CCLabelBMFont::create(text, "bigFont.fnt");
        l->setScale(scale);
        l->setPosition({ x, y });
        m_mainLayer->addChild(l);
        return l;
    };

    auto* menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    m_mainLayer->addChild(menu);

    auto button = [&](char const* text, char const* bg, float x, float y, float scale, SEL_MenuHandler sel) {
        auto* spr = ButtonSprite::create(text, "goldFont.fnt", bg, .8f);
        spr->setScale(scale);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, sel);
        btn->setPosition({ x, y });
        menu->addChild(btn);
    };

    // Trai: luoi 20 phong cach
    auto const& all = deco::styles();
    for (size_t i = 0; i < all.size(); ++i) {
        auto* spr = ButtonSprite::create(all[i].name.c_str(), 70, true, "bigFont.fnt", "GJ_button_04.png", 30.f, .5f);
        spr->setScale(.62f);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(DecoPopup::onStyle));
        btn->setPosition({ 40.f + (i % 4) * 55.f, 254.f - (i / 4) * 23.f });
        btn->setTag(static_cast<int>(i));
        menu->addChild(btn);
        m_styleButtons.push_back(spr);
    }

    // Phai: khung xem truoc va tron phong cach
    float const rx = 348.f;
    m_styleDescLabel = label("", .26f, rx, 265.f);
    m_canvas = CCDrawNode::create();
    m_canvas->setPosition({ rx, 213.f });
    m_mainLayer->addChild(m_canvas);

    auto arrow = [&](char const* frame, float x, int delta) {
        auto* spr = CCSprite::createWithSpriteFrameName(frame);
        spr->setScale(.55f);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(DecoPopup::onMix));
        btn->setPosition({ x, 154.f });
        btn->setTag(delta);
        menu->addChild(btn);
    };
    arrow("edit_leftBtn_001.png", 248.f, -1);
    arrow("edit_rightBtn_001.png", 414.f, 1);
    m_mixLabel = label("", .3f, 331.f, 154.f);
    button("Ti le", "GJ_button_04.png", 446.f, 154.f, .45f, menu_selector(DecoPopup::onMixPercent));

    m_intensityLabel = label("", .3f, rx, 133.f);
    auto* slider = Slider::create(this, menu_selector(DecoPopup::onIntensity), .65f);
    slider->setValue(m_options.intensity / 100.f);
    slider->setPosition({ rx, 117.f });
    m_mainLayer->addChild(slider);

    m_promptInput = TextInput::create(215.f, "Mo ta: canh duoi day bien");
    m_promptInput->setCommonFilter(CommonFilter::Any);
    m_promptInput->setCallback([this](std::string const&) { this->refresh(); });
    m_promptInput->setPosition({ 122.f, 124.f });
    m_mainLayer->addChild(m_promptInput);

    auto toggle = [&](char const* text, int tag, bool initial, float x, float y) {
        auto* tog = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(DecoPopup::onOption), .5f);
        tog->toggle(initial);
        tog->setPosition({ x, y });
        tog->setTag(tag);
        menu->addChild(tog);
        auto* l = label(text, .28f, x + 14.f, y);
        l->setAnchorPoint({ 0.f, .5f });
    };

    toggle("Cau truc", Structure, m_options.structure, 30.f, 90.f);
    toggle("Vach sang", Frame, m_options.frame, 145.f, 90.f);
    toggle("Glow", Glow, m_options.glow, 260.f, 90.f);
    toggle("Background", Background, m_options.background, 360.f, 90.f);
    toggle("Hieu ung", Effects, m_options.effects, 30.f, 63.f);
    toggle("Toi uu", Optimize, m_options.optimize, 145.f, 63.f);
    toggle("Auto khi chon", AutoSelect, mod->getSettingValue<bool>("auto-deco-on-select"), 260.f, 63.f);

    m_seedInput = TextInput::create(80.f, "Seed");
    m_seedInput->setCommonFilter(CommonFilter::Uint);
    m_seedInput->setMaxCharCount(9);
    m_seedInput->setScale(.8f);
    m_seedInput->setPosition({ 418.f, 63.f });
    m_mainLayer->addChild(m_seedInput);

    button("Xoa deco", "GJ_button_06.png", 85.f, 27.f, .7f, menu_selector(DecoPopup::onClear));
    button("AI chon", "GJ_button_02.png", 235.f, 27.f, .7f, menu_selector(DecoPopup::onAIPick));
    button("Xem truoc", "GJ_button_01.png", 385.f, 27.f, .7f, menu_selector(DecoPopup::onPreview));

    this->refresh();
    return true;
}

// So do mau va bo cuc (khong phai sprite that cua game).
void DecoPopup::drawPreview() {
    m_canvas->clear();

    auto quad = [&](float x, float y, float w, float h, float degrees, ccColor4F color) {
        float r = CC_DEGREES_TO_RADIANS(degrees);
        float c = std::cos(r), s = std::sin(r);
        CCPoint v[4] = { { -w/2, -h/2 }, { w/2, -h/2 }, { w/2, h/2 }, { -w/2, h/2 } };
        for (auto& p : v) p = ccp(x + p.x * c + p.y * s, y - p.x * s + p.y * c);
        m_canvas->drawPolygon(v, 4, color, 0.f, color);
    };
    quad(0.f, 0.f, CANVAS_W, CANVAS_H, 0.f, { .07f, .07f, .1f, 1.f });

    // Mau: be 4x1, mot cot, hai gai.
    std::vector<deco::Target> sample;
    for (int i = 0; i < 4; ++i) sample.push_back({ i * 30.f - 45.f, -15.f });
    sample.push_back({ -45.f, 15.f });
    for (float x : { 15.f, 45.f }) sample.push_back({ x, 15.f, 1.f, 0.f, deco::Kind::Spike });

    auto options = m_options;
    options.styleId = deco::styles()[m_styleIndex].id;
    options.mixStyleId = m_mixIndex < 0 ? "" : deco::styles()[m_mixIndex].id;
    options.background = false;    // qua lon so voi khung
    options.seed = 7;

    auto plan = deco::makePlan(sample, options);
    std::stable_sort(plan.items.begin(), plan.items.end(), [](auto const& a, auto const& b) {
        return a.zLayer != b.zLayer ? a.zLayer < b.zLayer : a.zOrder < b.zOrder;
    });
    for (auto const& p : plan.items) {
        float x = std::clamp(p.x, -CANVAS_W / 2 + 6, CANVAS_W / 2 - 6);
        float y = std::clamp(p.y, -CANVAS_H / 2 + 6, CANVAS_H / 2 - 6);
        ccColor4F color { p.color.r / 255.f, p.color.g / 255.f, p.color.b / 255.f, p.opacity };
        if (p.role == deco::Role::Glow) {
            color.a *= .35f;
            m_canvas->drawDot({ x, y }, std::min(p.scale * 14.f, 24.f), color);
        } else if (p.role == deco::Role::Accent) {
            m_canvas->drawDot({ x, y }, std::max(1.f, p.scale * 5.f), color);
        } else {
            quad(x, y, p.scale * 30.f, p.sy() * 30.f, p.rotation, color);
        }
    }
}

void DecoPopup::refresh() {
    auto const& all = deco::styles();
    for (size_t i = 0; i < m_styleButtons.size(); ++i) {
        m_styleButtons[i]->updateBGImage(static_cast<int>(i) == m_styleIndex ? "GJ_button_01.png" : "GJ_button_04.png");
    }
    m_styleDescLabel->setString(all[m_styleIndex].description.c_str());
    // Cho nguoi dung thay AI hieu cau mo ta the nao.
    if (m_promptInput) {
        auto guess = ai::understand(std::string(m_promptInput->getString()));
        if (!guess.styleId.empty()) {
            m_styleDescLabel->setString(
                fmt::format("AI hieu: {}", deco::styleById(guess.styleId).name).c_str());
        }
    }
    m_styleDescLabel->limitLabelWidth(220.f, .26f, .1f);
    m_mixLabel->setString(m_mixIndex < 0
        ? "Tron voi: khong"
        : fmt::format("{} {}%", all[m_mixIndex].name, m_options.mixPercent).c_str());
    m_mixLabel->limitLabelWidth(145.f, .3f, .1f);
    m_intensityLabel->setString(fmt::format("Muc do chi tiet: {}%", m_options.intensity).c_str());
    this->drawPreview();
}

void DecoPopup::onStyle(CCObject* sender) {
    m_styleIndex = static_cast<CCNode*>(sender)->getTag();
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
        case Structure: mod->setSavedValue("structure", m_options.structure = on); break;
        case AutoSelect: mod->setSettingValue<bool>("auto-deco-on-select", on); break;
    }
    this->drawPreview();
}

void DecoPopup::start(bool aiPick) {
    auto targets = AIDecoEngine::collectTargets(m_editorUI);
    if (targets->count() == 0) {
        Notification::create("Hay chon it nhat 1 block truoc!", NotificationIcon::Warning)->show();
        return;
    }

    auto const& all = deco::styles();
    auto options = m_options;
    options.seed = AIDecoEngine::randomSeed();
    if (auto parsed = numFromString<uint32_t>(std::string(m_seedInput->getString()))) {
        if (!aiPick) options.seed = parsed.unwrap();
    }

    options.styleId = all[m_styleIndex].id;
    options.mixStyleId = m_mixIndex < 0 ? "" : all[m_mixIndex].id;
    options.prompt = std::string(m_promptInput->getString());

    auto const base = options;
    bool const keepStyle = !ai::understand(options.prompt).styleId.empty();
    if (aiPick) {
        ai::Taste taste;
        taste.load(Mod::get()->getSavedValue<std::string>("taste", ""));
        options = taste.suggest(base, options.seed, keepStyle);
    }

    // Giu editorUI truoc khi dong popup.
    auto* editorUI = m_editorUI;
    this->onClose(nullptr);
    PreviewBar::open(editorUI, targets, options, aiPick ? &base : nullptr, keepStyle);
}

void DecoPopup::onPreview(CCObject*) {
    this->start(false);
}

void DecoPopup::onAIPick(CCObject*) {
    this->start(true);
}

void DecoPopup::onClear(CCObject*) {
    if (!m_editorUI) return;
    // Ban xem truoc dang mo se khong con hop le sau khi xoa.
    if (auto* bar = m_editorUI->getChildByID("preview-bar"_spr)) bar->removeFromParent();

    auto found = AIDecoEngine::findDeco(m_editorUI->m_editorLayer);
    if (found->count() == 0) {
        Notification::create("Khong co deco nao cua mod.", NotificationIcon::Info)->show();
        return;
    }
    auto* editorUI = m_editorUI;
    createQuickPopup(
        "Xoa deco",
        fmt::format("Xoa {} object deco cua mod trong level? Co the Undo.", found->count()),
        "Huy", "Xoa",
        [editorUI, found](auto, bool confirmed) {
            if (confirmed) AIDecoEngine::removeDeco(editorUI, found);
        }
    );
}
