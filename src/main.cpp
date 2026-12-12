#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <random>

using namespace geode::prelude;

class $modify(MyAutoDecoUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        // Создаем кнопку для панели редактора
        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        btnSprite->setScale(0.65f);
        
        auto decoBtn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyAutoDecoUI::onAutoDeco)
        );

        // Добавляем кнопку в правое меню редактора
        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(decoBtn);
            menu->updateLayout();
        }

        return true;
    }

    void onAutoDeco(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("AutoDeco", "Сначала выделите блоки в редакторе!", "ОК")->show();
            return;
        }

        // Набор ID базовых декоративных объектов (детали, свечение, блики)
        std::vector<int> decoIDs = { 211, 467, 503, 916, 1705 };
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distID(0, decoIDs.size() - 1);
        std::uniform_real_distribution<float> distScale(0.4f, 0.85f);
        std::uniform_real_distribution<float> distRot(0.f, 360.f);

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();
            int randomDeco = decoIDs[distID(gen)];

            // Создаем декоративный объект поверх выделенного блока
            if (auto newObj = m_editorLayer->createObject(randomDeco, pos, false)) {
                newObj->setScale(distScale(gen));
                newObj->setRotation(distRot(gen));
                newObj->m_zLayer = ZLayer::T1; // Слой поверх блока
            }
        }

        this->updateButtons();
        Notification::create("Декор добавлен!", NotificationIcon::Success)->show();
    }
};
