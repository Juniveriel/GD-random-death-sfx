#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <random>
#include <vector>

using namespace geode::prelude;

static std::vector<std::string> g_deathSounds;

void reloadDeathSounds() {
    g_deathSounds.clear();
    auto dir = Mod::get()->getConfigDir() / "death_sounds";
    
    if (!std::filesystem::exists(dir)) {
        std::filesystem::create_directories(dir);
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        if (!entry.is_regular_file()) continue;
        
        auto ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        
        if (ext == ".ogg" || ext == ".mp3" || ext == ".wav") {
            g_deathSounds.push_back(entry.path().string());
        }
    }
}

$on_mod(Loaded) {
    reloadDeathSounds();
}

class $modify(RandomDeathSFXEngine, FMODAudioEngine) {
    int playEffect(gd::string path, float speed, float p2, float volume) {
        if (std::string_view(path) == "explode_11.ogg" && !g_deathSounds.empty()) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<size_t> dist(0, g_deathSounds.size() - 1);
            path = g_deathSounds[dist(rng)];
        }
        
        return FMODAudioEngine::playEffect(path, speed, p2, volume);
    }
};
