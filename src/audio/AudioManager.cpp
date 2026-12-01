#include "AudioManager.h"

#include <algorithm>
#include <array>
#include <system_error>
#include <utility>

bool AudioManager::loadEffect(SoundEffect effect, const std::filesystem::path& filePath)
{
    const auto index = static_cast<std::size_t>(effect);
    if (index >= EffectCount)
        return false;

    auto buffer = std::make_unique<sf::SoundBuffer>();
    if (!buffer->loadFromFile(filePath))
        return false;

    auto sound = std::make_unique<sf::Sound>(*buffer);
    sound->setVolume(volume_);

    // A sound refers to its buffer, so retain both heap-allocated objects.
    buffers_[index] = std::move(buffer);
    sounds_[index] = std::move(sound);
    return true;
}

void AudioManager::loadDefaultEffects(const std::filesystem::path& directory)
{
    const std::array<std::pair<SoundEffect, const char*>, EffectCount> defaults{{
        {SoundEffect::Jump, "jump.wav"},
        {SoundEffect::Slide, "slide.wav"},
        {SoundEffect::Coin, "coin.wav"},
        {SoundEffect::Stomp, "stomp.wav"},
        {SoundEffect::Hurt, "hurt.wav"},
        {SoundEffect::LevelComplete, "level_complete.wav"}
    }};

    for (const auto& item : defaults)
    {
        const auto path = directory / item.second;
        std::error_code error;
        if (std::filesystem::exists(path, error) && !error)
            loadEffect(item.first, path);
    }
}

void AudioManager::play(SoundEffect effect)
{
    const auto index = static_cast<std::size_t>(effect);
    if (index < EffectCount && sounds_[index])
        sounds_[index]->play();
}

void AudioManager::stopAll()
{
    for (auto& sound : sounds_)
    {
        if (sound)
            sound->stop();
    }
}

void AudioManager::setVolume(float volume)
{
    volume_ = std::clamp(volume, 0.0F, 100.0F);
    for (auto& sound : sounds_)
    {
        if (sound)
            sound->setVolume(volume_);
    }
}
