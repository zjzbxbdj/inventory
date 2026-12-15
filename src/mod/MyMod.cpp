#include "mod/MyMod.h"

#include <filesystem>
#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace clange_me {

namespace {
constexpr const char* ModuleId      = "inventory.sort.module";
constexpr const char* SortButtonId  = "inventory.sort.button";
} // namespace

ClangeMeMod& ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool ClangeMeMod::load() {
    auto& self = getSelf();
    self.getLogger().debug("Loading...");

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error("Failed to create data directory {}: {}", self.getDataDir().string(), ec.message());
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error("Failed to create config directory {}: {}", self.getConfigDir().string(), ec.message());
        return false;
    }

    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load typed config");
        return false;
    }
    mConfig = mConfigFile->value();

    self.getLogger().info("Loaded {} from {}", self.getName(), self.getModDir().string());
    return true;
}

bool ClangeMeMod::enable() {
    auto& self = getSelf();
    self.getLogger().debug("Enabling...");
    if (!mConfig.enabled) {
        self.getLogger().info("clange_me is disabled by config");
        return true;
    }

    // 1. 注册内置菜单总开关
    pl::modmenu::ModuleBuilder(ModuleId, "一键整理背包")
        .modId(self.getId())
        .description("在屏幕上显示快捷整理背包按钮")
        .defaultEnabled(true)
        .registerModule();

    // 2. 注册屏幕浮动按钮【整理】
    pl::modmenu::ButtonBuilder(SortButtonId, "整理背包按钮")
        .modId(self.getId())
        .moduleId(ModuleId)
        .label("整理")
        .behavior(pl::modmenu::ButtonBehavior::Click)
        .onEvent([&self](std::string_view btnId, pl::modmenu::ButtonEvent event, float value) {
            if (event == pl::modmenu::ButtonEvent::Click) {
                self.getLogger().info("【整理】按钮已触发！");
                // 注意：此处负责触发按钮交互；具体物品栏排序逻辑需结合对应版本的背包界面符号或辅助指令执行
            }
        })
        .registerButton();

    return true;
}

bool ClangeMeMod::disable() {
    getSelf().getLogger().debug("Disabling...");
    pl::modmenu::unregisterButton(SortButtonId);
    pl::modmenu::unregisterModule(ModuleId);
    return true;
}

bool ClangeMeMod::unload() {
    getSelf().getLogger().debug("Unloading...");
    return true;
}

} // namespace clange_me
