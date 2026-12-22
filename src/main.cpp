#include <algorithm>
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "AIDecoEngine.hpp"
#include "DecoPopup.hpp"
#include "DecoStyles.hpp"

using namespace geode::prelude;

class $modify(AIDecoEditorUI, EditorUI) {
    struct Fields {
        bool isAutoDecorating = false;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        // Add "AI Deco" button to the right-side editor buttons menu
        if (auto* menu = this->getChildByID("editor-buttons-menu")) {
            auto spr = ButtonSprite::create("AI\nDeco", "goldFont.fnt", "GJ_button_04.png", 0.5f);
            spr->setScale(0.62f);

            auto btn = CCMenuItemSpriteExtra::create(
                spr,
                this,
                menu_selector(AIDecoEditorUI::onOpenAIDecoPopup)
            );
            btn->setID("ai-auto-deco-btn"_spr);
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onOpenAIDecoPopup(CCObject*) {
        if (auto* popup = DecoPopup::create(this)) {
            popup->show();
        }
    }

    void selectObject(GameObject* obj, bool ignoreFilter) {
        EditorUI::selectObject(obj, ignoreFilter);

        if (!obj || m_fields->isAutoDecorating) return;
        if (!Mod::get()->getSettingValue<bool>("auto-deco-on-select")) return;

        m_fields->isAutoDecorating = true;

        DecoGenerationOptions opts;
        opts.styleId = Mod::get()->getSettingValue<std::string>("default-style");
        opts.density = std::clamp(static_cast<int>(Mod::get()->getSettingValue<int64_t>("imagination-density")), 1, 10);

        auto res = AIDecoEngine::decorateSelectedObjects(this, opts);
        if (res.createdCount > 0) {
            Notification::create(res.summary, NotificationIcon::Info)->show();
        }

        m_fields->isAutoDecorating = false;
    }
};
