#include "AudioManager.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <system_error>
#include <utility>
#include <vector>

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
    static_cast<void>(directory);
    constexpr unsigned int sampleRate = 22050;
    constexpr float sampleRateFloat = static_cast<float>(sampleRate);
    constexpr float pi = 3.14159265359F;

    struct Tone
    {
        float start;
        float end;
        float firstPitch;
        float lastPitch;
        float volume;
    };

    for (std::size_t effectIndex = 0; effectIndex < EffectCount; ++effectIndex)
    {
        const auto effect = static_cast<SoundEffect>(effectIndex);
        std::array<Tone, 5> tones{};
        float duration = 0.28F;
        float noiseAmount = 0.0F;
        bool squareWave = false;

        switch (effect)
        {
            case SoundEffect::Jump:
                tones[0] = {0.0F, 0.23F, 360.0F, 730.0F, 0.54F};
                tones[1] = {0.025F, 0.19F, 540.0F, 820.0F, 0.20F};
                duration = 0.27F;
                break;
            case SoundEffect::Slide:
                tones[0] = {0.0F, 0.25F, 210.0F, 95.0F, 0.25F};
                duration = 0.30F;
                noiseAmount = 0.18F;
                break;
            case SoundEffect::Coin:
                tones[0] = {0.0F, 0.13F, 880.0F, 880.0F, 0.48F};
                tones[1] = {0.055F, 0.20F, 1320.0F, 1320.0F, 0.36F};
                tones[2] = {0.12F, 0.25F, 1760.0F, 1760.0F, 0.20F};
                duration = 0.38F;
                break;
            case SoundEffect::Stomp:
                tones[0] = {0.0F, 0.20F, 140.0F, 75.0F, 0.65F};
                tones[1] = {0.0F, 0.10F, 320.0F, 120.0F, 0.18F};
                duration = 0.25F;
                noiseAmount = 0.10F;
                break;
            case SoundEffect::Hurt:
                tones[0] = {0.0F, 0.36F, 440.0F, 125.0F, 0.43F};
                tones[1] = {0.04F, 0.32F, 220.0F, 110.0F, 0.25F};
                duration = 0.43F;
                noiseAmount = 0.06F;
                squareWave = true;
                break;
            case SoundEffect::GameOver:
                tones[0] = {0.00F, 0.15F, 523.25F, 523.25F, 0.28F};
                tones[1] = {0.14F, 0.15F, 659.25F, 659.25F, 0.30F};
                tones[2] = {0.28F, 0.17F, 783.99F, 783.99F, 0.31F};
                tones[3] = {0.44F, 0.18F, 659.25F, 659.25F, 0.25F};
                tones[4] = {0.61F, 0.42F, 1046.50F, 1046.50F, 0.30F};
                duration = 1.08F;
                break;
            case SoundEffect::LevelComplete:
                tones[0] = {0.00F, 0.19F, 523.0F, 523.0F, 0.35F};
                tones[1] = {0.15F, 0.20F, 659.0F, 659.0F, 0.37F};
                tones[2] = {0.30F, 0.22F, 784.0F, 784.0F, 0.38F};
                tones[3] = {0.48F, 0.42F, 1047.0F, 1047.0F, 0.38F};
                duration = 0.96F;
                break;
            case SoundEffect::MenuSelect:
                tones[0] = {0.0F, 0.10F, 660.0F, 660.0F, 0.32F};
                tones[1] = {0.06F, 0.13F, 990.0F, 990.0F, 0.30F};
                duration = 0.24F;
                break;
            case SoundEffect::MenuBack:
                tones[0] = {0.0F, 0.12F, 520.0F, 520.0F, 0.30F};
                tones[1] = {0.07F, 0.14F, 350.0F, 350.0F, 0.27F};
                duration = 0.25F;
                break;
            case SoundEffect::Count:
                continue;
        }

        const auto sampleCount = static_cast<std::size_t>(duration * sampleRateFloat);
        std::vector<std::int16_t> samples(sampleCount);
        for (std::size_t i = 0; i < sampleCount; ++i)
        {
            const float t = static_cast<float>(i) / sampleRateFloat;
            float value = 0.0F;
            for (const Tone& tone : tones)
            {
                if (tone.volume <= 0.0F || t < tone.start || t >= tone.start + tone.end)
                    continue;
                const float local = t - tone.start;
                const float progress = local / tone.end;
                const float pitch = tone.firstPitch + (tone.lastPitch - tone.firstPitch) * progress;
                const float phase = 2.0F * pi * pitch * local;
                const float wave = squareWave ? (std::sin(phase) >= 0.0F ? 1.0F : -1.0F)
                                              : std::sin(phase);
                const float fadeIn = std::min(1.0F, local / 0.008F);
                const float fadeOut = std::max(0.0F, (tone.end - local) / 0.045F);
                value += wave * tone.volume * fadeIn * fadeOut;
            }
            if (noiseAmount > 0.0F)
            {
                const float pseudoNoise = std::sin(static_cast<float>(i) * 12.9898F) *
                                          std::sin(static_cast<float>(i) * 0.173F);
                value += pseudoNoise * noiseAmount * std::exp(-t * 9.0F);
            }
            const float clipped = std::clamp(value * 0.62F, -1.0F, 1.0F);
            samples[i] = static_cast<std::int16_t>(clipped * 30000.0F);
        }

        auto buffer = std::make_unique<sf::SoundBuffer>();
        const std::vector channels{sf::SoundChannel::Mono};
        if (!buffer->loadFromSamples(samples.data(), samples.size(), 1, sampleRate, channels))
            continue;
        auto sound = std::make_unique<sf::Sound>(*buffer);
        sound->setVolume(volume_);
        buffers_[effectIndex] = std::move(buffer);
        sounds_[effectIndex] = std::move(sound);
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

