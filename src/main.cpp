#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <random>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;

static std::vector<std::string> g_deathSounds;

void reloadDeathSounds() {
    g_deathSounds.clear();
    auto dir = Mod::get()->getConfigDir() / "death_sounds";
    
    // Safely creates the directory if missing, or does nothing if it already exists
    (void)file::createDirectoryAll(dir);

    auto filesRes = file::readDirectory(dir);
    if (!filesRes) return;

    for (const auto& entry : filesRes.unwrap()) {
        std::string ext(entry.extension().value_or(""));
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        
        if (ext == ".ogg" || ext == ".mp3" || ext == ".wav") {
            g_deathSounds.push_back(entry.string());
        }
    }
}

$on_mod(Loaded) {
    reloadDeathSounds();
}

class $modify(RandomDeathSFXEngine, FMODAudioEngine) {
    int playEffect(std::string path, float speed, float p2, float volume) {
        log::info("playEffect called with: {}", path);

        if (path == "explode_11.ogg" && !g_deathSounds.empty()) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<size_t> dist(0, g_deathSounds.size() - 1);
            path = g_deathSounds[dist(rng)];
        }
        
        return FMODAudioEngine::playEffect(path, speed, p2, volume);
    }
};
