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

    (void)file::createDirectoryAll(dir);
    log::info("Looking for death sounds in: {}", dir.string());

    auto filesRes = file::readDirectory(dir);
    if (!filesRes) {
        log::warn("Failed to read death_sounds directory");
        return;
    }

    for (const auto& entry : filesRes.unwrap()) {
        std::string ext(entry.extension().value_or(""));
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

        if (ext == "ogg" || ext == "mp3" || ext == "wav" ||
            ext == ".ogg" || ext == ".mp3" || ext == ".wav") {
            g_deathSounds.push_back(entry.string());
        }
    }

    log::info("Loaded {} custom death sound(s)", g_deathSounds.size());
}

$on_mod(Loaded) {
    reloadDeathSounds();
}

class $modify(RandomDeathSFXEngine, FMODAudioEngine) {
    int playEffect(std::string path, float speed, float p2, float volume) {
        if (path == "explode_11.ogg") {
            if (g_deathSounds.empty()) {
                reloadDeathSounds();
            }

            if (!g_deathSounds.empty()) {
                static std::mt19937 rng(std::random_device{}());
                std::uniform_int_distribution<size_t> dist(0, g_deathSounds.size() - 1);
                path = g_deathSounds[dist(rng)];
                log::info("Swapped death sound for: {}", path);
            } else {
                log::warn("No custom death sounds found; keeping explode_11.ogg");
            }
        }

        return FMODAudioEngine::playEffect(path, speed, p2, volume);
    }
};
