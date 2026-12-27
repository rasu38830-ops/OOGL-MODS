#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

struct OoglConfig {
    bool noclip = false;
    bool infiniteJumps = false;
    bool aiCompletion = false;
};
OoglConfig g_cfg;

// 1. Ноуклип
class $modify(OoglPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) override {
        if (g_cfg.noclip) return;
        PlayLayer::destroyPlayer(player, object);
    }
};

// 2. Бесконечные прыжки
class $modify(OoglPlayer, PlayerObject) {
    void pushButton(PlayerButton button) override {
        if (g_cfg.infiniteJumps && button == PlayerButton::Jump) {
            this->m_yVelocity = 16.0;
        }
        PlayerObject::pushButton(button);
    }
};

// Окно меню OOGL MODS
class OoglMenuLayer : public CCLayer {
public:
    static OoglMenuLayer* create() {
        auto ret = new OoglMenuLayer();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!CCLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        this->setTouchEnabled(true);
        this->setKeypadEnabled(true);

        auto bg = CCLayerColor::create({8, 15, 18, 245}, winSize.width, winSize.height);
        this->addChild(bg);

        auto title = CCLabelBMFont::create("OOGL MODS", "goldFont.fnt");
        title->setPosition({winSize.width / 2, winSize.height - 45});
        title->setColor({0, 230, 195});
        title->setScale(0.9f);
        this->addChild(title);

        auto btnNoclip = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(OoglMenuLayer::onNoclip), 0.7f
        );
        btnNoclip->toggle(g_cfg.noclip);
        btnNoclip->setPosition({winSize.width / 2 - 100, winSize.height / 2 + 60});

        auto btnJump = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(OoglMenuLayer::onJumps), 0.7f
        );
        btnJump->toggle(g_cfg.infiniteJumps);
        btnJump->setPosition({winSize.width / 2 - 100, winSize.height / 2});

        auto btnAI = CCMenuItemToggler::createWithStandardSprites(
            this, nullptr, 0.7f
        );
        btnAI->setEnabled(false);
        btnAI->setPosition({winSize.width / 2 - 100, winSize.height / 2 - 60});

        auto menu = CCMenu::create(btnNoclip, btnJump, btnAI, nullptr);
        menu->setPosition({0, 0});
        this->addChild(menu);

        auto lbl1 = CCLabelBMFont::create("1. Ноуклип", "bigFont.fnt");
        lbl1->setPosition({winSize.width / 2 + 20, winSize.height / 2 + 60});
        lbl1->setScale(0.55f);
        this->addChild(lbl1);

        auto lbl2 = CCLabelBMFont::create("2. Бесконечные прыжки", "bigFont.fnt");
        lbl2->setPosition({winSize.width / 2 + 50, winSize.height / 2});
        lbl2->setScale(0.55f);
        this->addChild(lbl2);

        auto lbl3 = CCLabelBMFont::create("3. ИИ прохождение (не работает)", "bigFont.fnt");
        lbl3->setPosition({winSize.width / 2 + 80, winSize.height / 2 - 60});
        lbl3->setScale(0.5f);
        lbl3->setColor({130, 150, 155});
        this->addChild(lbl3);

        auto closeBtn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"),
            this,
            menu_selector(OoglMenuLayer::onClose)
        );
        auto closeMenu = CCMenu::create(closeBtn, nullptr);
        closeMenu->setPosition({winSize.width - 40, winSize.height - 40});
        this->addChild(closeMenu);

        return true;
    }

    void onNoclip(CCObject*) { g_cfg.noclip = !g_cfg.noclip; }
    void onJumps(CCObject*) { g_cfg.infiniteJumps = !g_cfg.infiniteJumps; }
    void onClose(CCObject*) { this->removeFromParentAndCleanup(true); }
    void keyBackClicked() override { onClose(nullptr); }
};

// Кнопка открытия меню в паузе игры
class $modify(OoglPauseLayer, PauseLayer) {
    void customSetup() override {
        PauseLayer::customSetup();

        auto btn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("OOGL MODS", "bigFont.fnt", "GJ_button_01.png", 0.6f),
            this,
            menu_selector(OoglPauseLayer::onOpenOogl)
        );
        auto menu = this->getChildByID("right-button-menu");
        if (menu) {
            static_cast<CCMenu*>(menu)->addChild(btn);
            static_cast<CCMenu*>(menu)->updateLayout();
        }
    }

    void onOpenOogl(CCObject*) {
        auto layer = OoglMenuLayer::create();
        this->addChild(layer, 100);
    }
};

$on_mod(Loaded) {
    log::info("OOGL MODS loaded");
}
