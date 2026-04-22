#pragma once

#include "configs/models/LevelConfig.h"
#include <string>

/**
 * @brief 关卡配置加载器。
 *
 * 负责从json文件解析出LevelConfig。
 */
class LevelConfigLoader
{
public:
    /**
     * @brief 加载关卡配置。
     * @param filePath Resources目录下的相对路径。
     * @param outConfig 输出配置。
     * @return 成功返回true。
     */
    static bool loadFromFile(const std::string& filePath, LevelConfig& outConfig);
};
