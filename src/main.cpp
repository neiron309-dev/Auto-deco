#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <random>

using namespace geode::prelude;

class $modify(MyAutoDecoUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        btnSprite->setScale(0.65f);
        
        auto decoBtn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyAutoDecoUI::onAutoDeco)
        );

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(decoBtn);
            menu->updateLayout();
        }

        return true;
    }

    void onAutoDeco(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("AutoDeco", "Сначала выделите блоки!", "ОК")->show();
            return;
        }

        // Ровные внутренние детали для блоков (сетки, линии, узоры, без пил и лишних блоков)
        std::vector<int> innerDetails = { 114, 115, 494, 495, 496, 916, 1753 };
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distID(0, innerDetails.size() - 1);
        std::uniform_int_distribution<> distRot(0, 3); // Поворот строго кратно 90 градусам

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();

            // 1. Внутренний узор строго по сетке
            int detailID = innerDetails[distID(gen)];
            if (auto detailObj = m_editorLayer->createObject(detailID, pos, false)) {
                detailObj->setRotation(distRot(gen) * 90.f);
                detailObj->m_zLayer = ZLayer::T1;
                detailObj->m_zOrder = 2;
            }

            // 2. Мягкое свечение (Glow, ID 1011) поверх блока
            if (auto glowObj = m_editorLayer->createObject(1011, pos, false)) {
                glowObj->setScale(1.2f);
                glowObj->m_zLayer = ZLayer::T2;
                glowObj->m_zOrder = 5;
            }
        }

        this->updateButtons();
        Notification::create("Аккуратный декор наложен!", NotificationIcon::Success)->show();
    }
};
