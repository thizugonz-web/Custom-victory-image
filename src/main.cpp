#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(VictoryImagePlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();

        if (this->m_isPracticeMode || this->m_isTestMode) {
            return;
        }

        auto imagePathStr = Mod::get()->getSettingValue<std::string>("image-path");
        auto soundPathStr = Mod::get()->getSettingValue<std::string>("sound-path");
        auto animStyle = Mod::get()->getSettingValue<std::string>("animation-style");
        float userScale = static_cast<float>(Mod::get()->getSettingValue<double>("image-scale"));

        std::filesystem::path imagePath(imagePathStr);
        std::filesystem::path soundPath(soundPathStr);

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
        float baseScale = (maxDimension > 0.f) ? (190.f / maxDimension) : 1.f;
        float finalScale = baseScale * userScale;

        auto centerPos = ccp(winSize.width / 2.f, winSize.height / 2.f + 20.f);
        sprite->setPosition(centerPos);
        sprite->setZOrder(500);
        this->addChild(sprite);

        if (animStyle == "Doggie Phonk") {
            sprite->setScale(finalScale * 2.4f);
            sprite->setOpacity(0);

            auto slamIn = CCSpawn::createWithTwoActions(
                CCFadeIn::create(0.12f),
                CCEaseExponentialOut::create(CCScaleTo::create(0.25f, finalScale))
            );

            auto shake = CCRepeat::create(
                CCSequence::create(
                    CCMoveBy::create(0.04f, ccp(8.f, -6.f)),
                    CCMoveBy::create(0.04f, ccp(-16.f, 12.f)),
                    CCMoveBy::create(0.04f, ccp(12.f, -10.f)),
                    CCMoveBy::create(0.04f, ccp(-4.f, 4.f)),
                    nullptr
                ),
                8
            );

            auto fadeOut = CCSpawn::createWithTwoActions(
                CCFadeOut::create(0.5f),
                CCScaleTo::create(0.5f, finalScale * 1.15f)
            );

            sprite->runAction(CCSequence::create(
                slamIn,
                shake,
                CCDelayTime::create(0.4f),
                fadeOut,
                CCRemoveSelf::create(),
                nullptr
            ));
        } else if (animStyle == "Rebote") {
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
                CCMoveTo::create(0.6f, centerPos)
            ));
        } else {
            sprite->setScale(finalScale);
        }
    }
};
