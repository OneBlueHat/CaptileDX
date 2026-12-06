/* AUDIOPLAYER (Source) - Ethan Jones - audioplayer
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "audioengine.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "miniaudio.h"
#include "sound.hpp"
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/

/*===========================================================================*/

/*======== AUDIOENGINE: AUDIO ENGINE ========================================*/
AudioEngine::AudioEngine() {
    ma_result r = ma_engine_init(nullptr, &_engine);
    std::cout << "AudioEngine: " << ma_result_description(r) << std::endl;
    if (r == MA_SUCCESS) {
        _initialized = true;
    }
}
/*===========================================================================*/

/*======== AUDIOENGINE: ~ AUDIO ENGINE ======================================*/
AudioEngine::~AudioEngine() {
    // Destroy all sounds
    _sounds.clear();

    ma_engine_uninit(&_engine);
}
/*===========================================================================*/

/*======== AUDIOENGINE: REGISTER EFFECT =====================================*/
bool AudioEngine::registerEffect(std::string name, const std::string& path, std::size_t poolSize) {
    if (!_initialized) return false;
    auto it = std::lower_bound(
        _sounds.begin(), _sounds.end(), name,
        [](const SoundEffect& effect, const std::string& targetName) {
            return effect.name() < targetName;
        });

    // This name already exists. Fail.
    if (it != _sounds.end() && it->name() == name) {
        return false;
    }

    _sounds.emplace_back(name, &_engine, path, poolSize);
    std::sort(_sounds.begin(), _sounds.end());

    return true;
}
/*===========================================================================*/

/*======== AUDIOENGINE: UNREGISTER EFFECT ===================================*/
bool AudioEngine::unregisterEffect(const std::string& name) {
    if (!_initialized) return false;
    auto it = std::lower_bound(
        _sounds.begin(), _sounds.end(), name,
        [](const SoundEffect& effect, const std::string& targetName) {
            return effect.name() < targetName;
        });

    // We found a sound. Delete it.
    if (it != _sounds.end() && it->name() == name) {
        _sounds.erase(it);
        return true;
    }

    return false;
}
/*===========================================================================*/

/*======== AUDIOENGINE: PLAY EFFECT =========================================*/
bool AudioEngine::playEffect(const std::string& name) {
    if (!_initialized) return false;
    auto it = std::lower_bound(
        _sounds.begin(), _sounds.end(), name,
        [](const SoundEffect& effect, const std::string& targetName) {
            return effect.name() < targetName;
        });

    // We found a sound. Play it.
    if (it != _sounds.end() && it->name() == name) {
        return it->playFromStart(&_engine);
    }

    return false;
}
/*===========================================================================*/

/*======== AUDIOENGINE: STOP EFFECT =========================================*/
bool AudioEngine::stopEffect(const std::string& name) {
    if (!_initialized) return false;
    auto it = std::lower_bound(
        _sounds.begin(), _sounds.end(), name,
        [](const SoundEffect& effect, const std::string& targetName) {
            return effect.name() < targetName;
        });

    // We found a sound. Stop it.
    if (it != _sounds.end() && it->name() == name) {
        it->stopAll();
        return true;
    }

    return false;
}
/*===========================================================================*/
