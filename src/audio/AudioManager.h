#pragma once

#include <SFML/Audio.hpp>

#include <array>
#include <cstddef>
#include <filesystem>
#include <memory>

enum class SoundEffect : std::size_t
{
    Jump,
    Slide,
    Coin,
    Stomp,
    Hurt,
    GameOver,
    LevelComplete,
    MenuSelect,
    MenuBack,
    Count
};

class AudioManager
{
public:
    AudioManager() = default;

    bool loadEffect(SoundEffect effect, const std::filesystem::path& filePath);
    void loadDefaultEffects(const std::filesystem::path& directory = "assets/audio");
    void play(SoundEffect effect);
    void stopAll();
    void setVolume(float volume);

private:
    static constexpr std::size_t EffectCount =
        static_cast<std::size_t>(SoundEffect::Count);

    std::array<std::unique_ptr<sf::SoundBuffer>, EffectCount> buffers_{};
    std::array<std::unique_ptr<sf::Sound>, EffectCount> sounds_{};
    float volume_{70.0F};
};

