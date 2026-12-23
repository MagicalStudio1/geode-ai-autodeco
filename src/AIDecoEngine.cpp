#include "AIDecoEngine.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <random>
#include <tuple>
#include <unordered_set>

using namespace geode::prelude;

namespace {

// Chi cap phat kenh mau trong khoang nay de it dung cham kenh cua nguoi dung.
constexpr int FIRST_CHANNEL = 999;
constexpr int LAST_CHANNEL = 800;

// Mau cua GameObject khong duoc luu bang setColor(): phai gan kenh mau (color channel)
// va khai bao mau / blending / opacity cua kenh trong level settings.
class ChannelAllocator {
    GJEffectManager* m_effects;
    std::unordered_set<int> m_used;
    std::map<std::tuple<int, int, int, float, bool>, int> m_cache;
    int m_next = FIRST_CHANNEL;

public:
    int failed = 0;

    explicit ChannelAllocator(LevelEditorLayer* layer)
      : m_effects(layer->m_levelSettings->m_effectManager) {
        for (auto* obj : CCArrayExt<GameObject*>(layer->m_objects)) {
            if (obj->m_baseColor) m_used.insert(obj->m_baseColor->m_colorID);
            if (obj->m_detailColor) m_used.insert(obj->m_detailColor->m_colorID);
        }
    }

    int get(deco::Placement const& p) {
        auto key = std::make_tuple((int)p.color.r, (int)p.color.g, (int)p.color.b, p.opacity, p.blending);
        if (auto it = m_cache.find(key); it != m_cache.end()) return it->second;

        ccColor3B color { p.color.r, p.color.g, p.color.b };

        // Dung lai kenh giong het tu lan deco truoc.
        for (int id = FIRST_CHANNEL; id >= LAST_CHANNEL; --id) {
            if (!m_effects->colorExists(id)) continue;
            auto* a = m_effects->getColorAction(id);
            if (a && a->m_fromColor.r == color.r && a->m_fromColor.g == color.g
                && a->m_fromColor.b == color.b && a->m_blending == p.blending
                && std::abs(a->m_fromOpacity - p.opacity) < .01f) {
                return m_cache[key] = id;
            }
        }

        while (m_next >= LAST_CHANNEL && (m_used.contains(m_next) || m_effects->colorExists(m_next))) {
            --m_next;
        }
        if (m_next < LAST_CHANNEL) {
            ++failed;
            return 0;
        }
        int id = m_next--;

        auto* action = ColorAction::create(color, color, 0.f, 0.0, p.blending, 0, p.opacity, p.opacity);
        action->m_colorID = id;
        action->m_color = color;
        action->m_currentOpacity = p.opacity;
        m_effects->setColorAction(action, id);
        return m_cache[key] = id;
    }
};

} // namespace

namespace AIDecoEngine {

uint32_t randomSeed() {
    std::random_device rd;
    return rd() % 1000000000u + 1u;
}

deco::Options optionsFromSettings() {
    auto* mod = Mod::get();
    deco::Options o;
    o.styleId = mod->getSettingValue<std::string>("default-style");
    o.intensity = static_cast<int>(mod->getSettingValue<int64_t>("intensity"));
    o.maxObjects = static_cast<int>(mod->getSettingValue<int64_t>("max-objects"));
    o.seed = randomSeed();
    return o;
}

Ref<CCArray> collectTargets(EditorUI* editorUI) {
    Ref<CCArray> out = CCArray::create();
    if (!editorUI) return out;
    auto* selected = editorUI->getSelectedObjects();
    if (!selected) return out;

    for (auto* obj : CCArrayExt<GameObject*>(selected)) {
        if (!obj || obj->m_isTrigger || obj->m_isNoTouch) continue;
        auto type = obj->m_objectType;
        if (type == GameObjectType::Solid || type == GameObjectType::Slope
            || type == GameObjectType::Hazard || type == GameObjectType::Decoration) {
            out->addObject(obj);
        }
    }
    return out;
}

GeneratedDeco generate(LevelEditorLayer* layer, CCArray* targets, deco::Options const& options) {
    GeneratedDeco result;
    result.objects = CCArray::create();

    if (!layer || !targets || targets->count() == 0) {
        result.summary = "Hay chon it nhat 1 block truoc khi Auto Deco!";
        return result;
    }

    std::vector<deco::Target> input;
    for (auto* obj : CCArrayExt<GameObject*>(targets)) {
        auto pos = obj->getPosition();
        float sx = std::abs(obj->m_scaleX), sy = std::abs(obj->m_scaleY);
        auto size = obj->getContentSize();
        auto kind = obj->m_objectType == GameObjectType::Solid ? deco::Kind::Block
            : obj->m_objectType == GameObjectType::Hazard ? deco::Kind::Spike
            : deco::Kind::Other;
        float rotation = obj->getRotation() + (obj->m_isFlipY ? 180.f : 0.f);
        // Hazard khong phai gai 1 o (cua cua, ho gai) thi khong ve canh tam giac.
        if (kind == deco::Kind::Spike && std::abs(size.width - size.height) > 8.f) kind = deco::Kind::Other;
        input.push_back({ pos.x, pos.y, sx, rotation, kind, size.width * sx, size.height * sy });
    }

    auto plan = deco::makePlan(input, options);
    ChannelAllocator channels(layer);

    for (auto const& p : plan.items) {
        auto* obj = layer->createObject(p.objectId, ccp(p.x, p.y), true);
        if (!obj) continue;

        obj->updateCustomScaleX(p.scale);
        obj->updateCustomScaleY(p.sy());
        obj->setRotation(p.rotation);
        obj->m_zLayer = static_cast<ZLayer>(p.zLayer);
        obj->m_zOrder = p.zOrder;
        obj->m_isNoTouch = true;   // khong anh huong loi choi

        if (int id = channels.get(p)) {
            if (obj->m_baseColor) obj->m_baseColor->m_colorID = id;
            if (obj->m_detailColor) obj->m_detailColor->m_colorID = id;
        }
        result.objects->addObject(obj);
    }

    result.count = result.objects->count();
    if (result.count > 0) {
        layer->updateObjectColors(result.objects);
        result.undo = UndoObject::createWithArray(result.objects, UndoCommand::Paste);
        if (result.undo && layer->m_undoObjects) {
            layer->m_undoObjects->addObject(result.undo);
            if (layer->m_redoObjects) layer->m_redoObjects->removeAllObjects();
        }
    }

    result.summary = fmt::format("{} deco ({}) | Seed {}", result.count, plan.styleName, options.seed);
    if (plan.trimmed > 0) result.summary += fmt::format(" | cat {}", plan.trimmed);
    if (channels.failed > 0) result.summary += " | het kenh mau";
    return result;
}

Ref<CCArray> findDeco(LevelEditorLayer* layer) {
    Ref<CCArray> out = CCArray::create();
    if (!layer) return out;
    for (auto* obj : CCArrayExt<GameObject*>(layer->m_objects)) {
        if (obj->m_isNoTouch && obj->m_baseColor
            && obj->m_baseColor->m_colorID >= LAST_CHANNEL
            && obj->m_baseColor->m_colorID <= FIRST_CHANNEL) {
            out->addObject(obj);
        }
    }
    return out;
}

void removeDeco(EditorUI* editorUI, CCArray* objects) {
    if (!editorUI || !editorUI->m_editorLayer || !objects || objects->count() == 0) return;
    auto* layer = editorUI->m_editorLayer;
    editorUI->deselectAll();

    auto* undo = UndoObject::createWithArray(objects, UndoCommand::DeleteMulti);
    for (auto* obj : CCArrayExt<GameObject*>(objects)) layer->removeObject(obj, true);
    if (undo && layer->m_undoObjects) {
        layer->m_undoObjects->addObject(undo);
        if (layer->m_redoObjects) layer->m_redoObjects->removeAllObjects();
    }
    editorUI->updateButtons();
}

void discard(EditorUI* editorUI, GeneratedDeco const& result) {
    if (!editorUI || !editorUI->m_editorLayer || !result.objects) return;
    auto* layer = editorUI->m_editorLayer;

    editorUI->deselectAll();

    // Nguoi dung co the da xoa hoac Undo mot phan: chi xoa nhung gi con trong level.
    std::unordered_set<GameObject*> alive;
    for (auto* obj : CCArrayExt<GameObject*>(layer->m_objects)) alive.insert(obj);
    for (auto* obj : CCArrayExt<GameObject*>(result.objects.data())) {
        if (alive.contains(obj)) layer->removeObject(obj, true);
    }

    if (result.undo && layer->m_undoObjects) {
        layer->m_undoObjects->removeObject(result.undo);
    }
    editorUI->updateButtons();
}

} // namespace AIDecoEngine
