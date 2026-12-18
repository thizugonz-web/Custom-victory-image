#include <Geode/Geode.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

using namespace geode::prelude;

namespace {
    std::filesystem::path prepareInternalFile(std::string const& settingKey, std::string const& targetName) {
        auto rawStr = Mod::get()->getSettingValue<std::string>(settingKey);
        if (rawStr.empty()) return {};

        std::filesystem::path srcPath(rawStr);
        auto saveDir = Mod::get()->getSaveDir();
        std::error_code ec;
        std::filesystem::create_directories(saveDir, ec);

        auto ext = srcPath.extension().string();
        if (ext.empty()) ext = (settingKey == "image-path") ? ".png" : ".mp3";
        auto destPath = saveDir / (targetName + ext);

        if (std::filesystem::exists(srcPath, ec)) {
            std::filesystem::copy_file(srcPath, destPath, std::filesystem::copy_options::overwrite_existing, ec);
            if (!ec && std::filesystem::exists(destPath, ec)) {
                return destPath;
            }
            return srcPath;
        }

        if (std::filesystem::exists(destPath, ec)) {
            return destPath;
        }
        return {};
    }
}

class $modify(VictoryEndLevelLayer, EndLevelLayer) {
    void customSetup() {
        EndLevelLayer::customSetup();

        auto pl = PlayLayer::get();
        if (pl && (pl->m_isPracticeMode || pl->m_isTestMode)) {
            return;
        }

        auto imagePath = prepareInternalFile("image-path", "victory_img");
        auto soundPath = prepareInternalFile("sound-path", "victory_snd");
        auto animStyle = Mod::get()->getSettingValue<std::string>("animation-style");
        float userScale = static_cast<float>(Mod::get()->getSettingValue<double>("image-scale"));

        if (!soundPath.empty()) {
            FMODAudioEngine::sharedEngine()->playEffect(soundPath.string());
        }

        if (imagePath.empty()) {
            Notification::create("No se encontro la imagen PNG", NotificationIcon::Error)->show();
            return;
        }

        auto sprite = CCSprite::create(imagePath.string().c_str());
        if (!sprite) {
            Notification::create("Error al cargar el PNG (verifica que sea PNG valido)", NotificationIcon::Error)->show();
            return;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float maxDimension = std::max(sprite->getContentSize().width, sprite->getContentSize().height);
        float baseScale = (maxDimension > 0.f) ? (190.f / maxDimension) : 1.f;
        float finalScale = baseScale * userScale;

        auto centerPos = ccp(winSize.width / 2.f, winSize.height / 2.f + 20.f);
        sprite->setPosition(centerPos);
        sprite->setZOrder(999);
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
