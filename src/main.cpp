#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(VictoryImagePlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();

        if (this->m_isPracticeMode || this->m_isTestMode) {
            return;
        }

        auto imagePath = Mod::get()->getSettingValue<std::filesystem::path>("image-path");
        auto soundPath = Mod::get()->getSettingValue<std::filesystem::path>("sound-path");
        auto animStyle = Mod::get()->getSettingValue<std::string>("animation-style");
        float userScale = static_cast<float>(Mod::get()->getSettingValue<double>("image-scale"));

        std::error_code ec;
        if (!soundPath.empty() && std::filesystem::exists(soundPath, ec)) {
            FMODAudioEngine::sharedEngine()->playEffect(soundPath.string());
        }

        if (imagePath.empty() || !std::filesystem::exists(imagePath, ec)) {
            return;
        }

        auto sprite = CCSprite::create(imagePath.string().c_str());
        if (!sprite) {
            return;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float maxDimension = std::max(sprite->getContentSize().width, sprite->getContentSize().height);
        float baseScale = (maxDimension > 0.f) ? (180.f / maxDimension) : 1.f;
        float finalScale = baseScale * userScale;

        sprite->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 25.f });
        sprite->setZOrder(500);
        this->addChild(sprite);

        if (animStyle == "Rebote") {
            sprite->setScale(0.01f);
            sprite->runAction(CCEaseElasticOut::create(
                CCScaleTo::create(0.85f, finalScale), 0.45f
            ));
        } else if (animStyle == "Zoom Giro") {
            sprite->setScale(0.01f);
            sprite->setRotation(-360.f);
            sprite->runAction(CCSpawn::createWithTwoActions(
                CCEaseBackOut::create(CCScaleTo::create(0.65f, finalScale)),
                CCEaseBackOut::create(CCRotateTo::create(0.65f, 0.f))
            ));
        } else if (animStyle == "Desde Abajo") {
            sprite->setScale(finalScale);
            sprite->setPosition({ winSize.width / 2.f, -150.f });
            sprite->runAction(CCEaseBackOut::create(
                CCMoveTo::create(0.6f, { winSize.width / 2.f, winSize.height / 2.f + 25.f })
            ));
        } else {
            sprite->setScale(finalScale);
        }
    }
};
