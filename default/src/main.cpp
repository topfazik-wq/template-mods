#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        // Своё меню: не зависим от чужих node ID
        auto menu = CCMenu::create();
        menu->setID("auto-deco-menu"_spr);
        menu->setPosition({0.f, 0.f});

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Deco"),
            this,
            menu_selector(AutoDecoEditorUI::onAutoDeco)
        );
        button->setID("auto-deco-button"_spr);
        button->setScale(0.6f);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        button->setPosition({35.f, winSize.height / 2.f + 40.f});

        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    void onAutoDeco(CCObject*) {
        // Возвращает и одиночное, и множественное выделение
        auto selected = this->getSelectedObjects();

        if (!selected || selected->count() == 0) {
            Notification::create("Ничего не выделено", NotificationIcon::Warning)->show();
            return;
        }

        log::info("Auto-Deco: выделено объектов: {}", selected->count());

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            log::info(
                "ID={} x={:.2f} y={:.2f}",
                obj->m_objectID, obj->getPositionX(), obj->getPositionY()
            );
        }

        // Видно и на Android, где консоли нет
        Notification::create(
            fmt::format("Выделено: {}", selected->count()),
            NotificationIcon::Success
        )->show();
    }
};
