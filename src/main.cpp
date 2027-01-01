#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {

    struct Fields {
        bool m_placedObject = false;
    };


    bool init(LevelEditorLayer* editorLayer) {

        if (!EditorUI::init(editorLayer))
            return false;

        return true;
    }

    void deselectAll() {
        EditorUI::deselectAll();
    }

    GameObject* createObject(int objectID, CCPoint position) {
        auto obj = EditorUI::createObject(objectID, position);
        if (obj) m_fields->m_placedObject = true;
        return obj;
    }

    bool isInPlaytestMode() {
        auto editor = LevelEditorLayer::get();
        return editor && editor->m_playbackMode == PlaybackMode::Playing;
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) {

        int id = touch->getID();
        bool onControl =
            id == m_scaleTouchID ||
            id == m_rotationTouchID ||
            id == m_transformTouchID;

        bool inToolbar = touch->getStartLocation().y <= m_toolbarHeight;

        bool isClick = !inToolbar && !onControl && ccpDistance(
            touch->getStartLocation(), touch->getLocation()) < 5.f;

        bool hitNothing = false;
        if (isClick) {
            auto pos = m_editorLayer->m_objectLayer->convertTouchToNodeSpace(touch);
            hitNothing = m_editorLayer->objectAtPosition(pos) == nullptr;
        }

        m_fields->m_placedObject = false;
        EditorUI::ccTouchEnded(touch, event);

        if (isInPlaytestMode()) return;

        if (hitNothing && !m_fields->m_placedObject) {
            deselectAll();
        }
    }
};