#include "configs/loaders/LevelConfigLoader.h"
#include "base/CCDirector.h"
#include "base/CCValue.h"
#include "platform/CCFileUtils.h"
#include "json/document.h"

using namespace cocos2d;

namespace
{
CardFaceType toFace(int value)
{
    return static_cast<CardFaceType>(value);
}

CardSuitType toSuit(int value)
{
    return static_cast<CardSuitType>(value);
}
}

bool LevelConfigLoader::loadFromFile(const std::string& filePath, LevelConfig& outConfig)
{
    const std::string jsonText = FileUtils::getInstance()->getStringFromFile(filePath);
    if (jsonText.empty())
    {
        CCLOG("LevelConfigLoader: file is empty, path=%s", filePath.c_str());
        return false;
    }

    rapidjson::Document doc;
    doc.Parse<0>(jsonText.c_str());
    if (doc.HasParseError() || !doc.IsObject())
    {
        CCLOG("LevelConfigLoader: parse failed, path=%s", filePath.c_str());
        return false;
    }

    outConfig.playfieldConfigs.clear();
    outConfig.stackConfigs.clear();

    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        const auto& playfieldArray = doc["Playfield"];
        for (rapidjson::SizeType i = 0; i < playfieldArray.Size(); ++i)
        {
            const auto& item = playfieldArray[i];
            CardConfig config;
            config.face = toFace(item["CardFace"].GetInt());
            config.suit = toSuit(item["CardSuit"].GetInt());
            config.position = Vec2(item["Position"]["x"].GetFloat(), item["Position"]["y"].GetFloat());
            outConfig.playfieldConfigs.push_back(config);
        }
    }

    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        const auto& stackArray = doc["Stack"];
        for (rapidjson::SizeType i = 0; i < stackArray.Size(); ++i)
        {
            const auto& item = stackArray[i];
            CardConfig config;
            config.face = toFace(item["CardFace"].GetInt());
            config.suit = toSuit(item["CardSuit"].GetInt());
            config.position = Vec2(item["Position"]["x"].GetFloat(), item["Position"]["y"].GetFloat());
            outConfig.stackConfigs.push_back(config);
        }
    }

    return true;
}
