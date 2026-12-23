#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include <unordered_set>

#include "AIDecoEngine.hpp"
#include "DecoPopup.hpp"

using namespace geode::prelude;

class $modify(AIDecoEditorUI, EditorUI) {
    struct Fields {
        bool isAutoDecorating = false;
        std::unordered_set<int> decorated;  // uniqueID, tranh deco chong khi chon lai
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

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
        if (m_fields->decorated.contains(obj->m_uniqueID)) return;

        m_fields->isAutoDecorating = true;

        auto targets = AIDecoEngine::collectTargets(this);
        if (targets->count() > 0) {
            auto res = AIDecoEngine::generate(m_editorLayer, targets, AIDecoEngine::optionsFromSettings());
            if (res.count > 0) {
                m_fields->decorated.insert(obj->m_uniqueID);
                Notification::create(res.summary, NotificationIcon::Info)->show();
            }
        }

        m_fields->isAutoDecorating = false;
    }
};
