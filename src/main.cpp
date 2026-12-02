#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

class AIDecorPopup : public Popup<EditorUI*> {
protected:
    EditorUI* m_editorUI = nullptr;
    TextInput* m_promptInput = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;
    CCMenu* m_optionsMenu = nullptr;
    std::vector<CCPoint> m_capturedPositions;

    bool setup(EditorUI* editorUI) override {
        m_editorUI = editorUI;
        this->setTitle("AI Decor Assistant");
        auto winSize = m_mainLayer->getContentSize();

        m_statusLabel = CCLabelBMFont::create("Chua chup layout nao", "bigFont.fnt");
        m_statusLabel->setScale(0.35f);
        m_statusLabel->setPosition({winSize.width / 2, winSize.height - 48.f});
        m_mainLayer->addChild(m_statusLabel);

        auto captureSpr = ButtonSprite::create("Chup Layout", "goldFont.fnt", "GJ_button_04.png", 0.7f);
        auto captureBtn = CCMenuItemSpriteExtra::create(captureSpr, this, menu_selector(AIDecorPopup::onCaptureLayout));
        auto topMenu = CCMenu::create();
        topMenu->setPosition({winSize.width / 2, winSize.height - 78.f});
        topMenu->addChild(captureBtn);
        m_mainLayer->addChild(topMenu);

        m_promptInput = TextInput::create(300.f, "Nhap kieu decor...");
        m_promptInput->setPosition({winSize.width / 2, winSize.height / 2 + 5.f});
        m_mainLayer->addChild(m_promptInput);

        auto sendSpr = ButtonSprite::create("Tao 3 Mau Decor", "goldFont.fnt", "GJ_button_01.png", 0.75f);
        auto sendBtn = CCMenuItemSpriteExtra::create(sendSpr, this, menu_selector(AIDecorPopup::onGenerateDecor));
        auto sendMenu = CCMenu::create();
        sendMenu->setPosition({winSize.width / 2, winSize.height / 2 - 38.f});
        sendMenu->addChild(sendBtn);
        m_mainLayer->addChild(sendMenu);

        m_optionsMenu = CCMenu::create();
        m_optionsMenu->setPosition({winSize.width / 2, 35.f});
        m_optionsMenu->setVisible(false);

        for (int i = 1; i <= 3; i++) {
            auto optSpr = ButtonSprite::create(fmt::format("Mau {}", i).c_str(), "goldFont.fnt", "GJ_button_05.png", 0.65f);
            auto optBtn = CCMenuItemSpriteExtra::create(optSpr, this, menu_selector(AIDecorPopup::onSelectOption));
            optBtn->setTag(i);
            optBtn->setPosition({(i - 2) * 105.f, 0.f});
            m_optionsMenu->addChild(optBtn);
        }
        m_mainLayer->addChild(m_optionsMenu);
        return true;
    }

    void onCaptureLayout(CCObject*) {
        m_capturedPositions.clear();
        if (!m_editorUI) return;
        auto objs = m_editorUI->getSelectedObjects();
        if (!objs || objs->count() == 0) {
            m_statusLabel->setString("Hay Select it nhat 1 block truoc!");
            m_statusLabel->setColor({255, 100, 100});
            return;
        }
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            m_capturedPositions.push_back(obj->getPosition());
        }
        m_statusLabel->setString(fmt::format("Da chup {} block!", m_capturedPositions.size()).c_str());
        m_statusLabel->setColor({100, 255, 120});
    }

    void onGenerateDecor(CCObject*) {
        if (m_capturedPositions.empty()) {
            FLAlertLayer::create("Thieu Layout", "Hay bam <cy>Chup Layout</c> sau khi Select block!", "OK")->show();
            return;
        }
        std::string style = m_promptInput->getString();
        if (style.empty()) style = "Mac dinh";
        m_statusLabel->setString(fmt::format("Chon 1 trong 3 mau ({}):", style).c_str());
        m_optionsMenu->setVisible(true);
    }

    void onSelectOption(CCObject* sender) {
        int choice = sender->getTag();
        if (!m_editorUI || !m_editorUI->m_editorLayer) return;
        int decorObjID = (choice == 1) ? 211 : (choice == 2) ? 915 : 1764;
        for (auto& pos : m_capturedPositions) {
            m_editorUI->m_editorLayer->createObject(decorObjID, pos, false);
        }
        Notification::create(fmt::format("Da ap dung Mau {}!", choice), NotificationIcon::Success)->show();
        this->onClose(nullptr);
    }

public:
    static AIDecorPopup* create(EditorUI* editorUI) {
        auto ret = new AIDecorPopup();
        if (ret && ret->initAnchored(380.f, 230.f, editorUI)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;
        auto spr = CCSprite::createWithSpriteFrameName("GJ_chatBtn_001.png");
        spr->setScale(0.75f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MyEditorUI::onOpenAIChat));
        auto menu = CCMenu::create();
        menu->setPosition({45.f, CCDirector::sharedDirector()->getWinSize().height - 85.f});
        menu->addChild(btn);
        this->addChild(menu, 100);
        return true;
    }
    void keyDown(enumKeyCodes key) {
        EditorUI::keyDown(key);
        if (key == enumKeyCodes::KEY_Tab) this->onOpenAIChat(nullptr);
    }
    void onOpenAIChat(CCObject*) {
        AIDecorPopup::create(this)->show();
    }
};
