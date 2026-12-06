/* AUDIOPLAYER (Header) - Ethan Jones - audioplayer
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <string>
#include <vector>

#include "miniaudio.h"
/*===========================================================================*/

/*======== FORWARD CLASS DECLARATIONS =======================================*/
class SoundEffect;
/*===========================================================================*/

/*======= AUDIOPLAYER =====================================================*/
/// @brief Manages the underlying `miniaudio` engine and registered `SoundEffect` instances.
class AudioEngine {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    ma_engine _engine;               //!< Underlying `miniaudio` playback engine.
    std::vector<SoundEffect> _sounds; //!< Sorted collection of registered `SoundEffect`s.
    bool _initialized;               //!< Whether `_engine` was successfully initialized.
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   public:
    /// @brief Initializes the `miniaudio` engine for audio playback.
    AudioEngine();

    /// @brief Clears all registered sound effects and uninitializes the audio engine.
    ~AudioEngine();

    /// @brief Registers a new `SoundEffect` to be played.
    /// @param name The name of this `SoundEffect`. Used to reference when playing
    /// sounds. This name must not already exist or registration will fail.
    /// @param path The path to the audio file. Supports WAV, FLAC, and MP3.
    /// @param poolSize When an effect can be played multiple times and overlap is
    /// desired, a copy of the sound may be played. Specifies how many copies exist.
    /// @return `true` on success, `false` on failure.
    bool registerEffect(std::string name, const std::string& path, std::size_t poolSize);

    /// @brief Unregisters a `SoundEffect` matching the name and deallocates its resources.
    /// Currently-playing instances of the `SoundEffect` are stopped.
    /// @param name Name of the `SoundEffect` to be unregistered.
    /// @return `true` if the `SoundEffect` was deleted. `false` if no matching
    /// `SoundEffect` could be found.
    bool unregisterEffect(const std::string& name);

    /// @brief Plays a linked `SoundEffect`.
    /// @param name Name of the `SoundEffect` to be played.
    /// @return `true` if the `SoundEffect` was played. `false` if no
    /// `SoundResource`s were available to play or no matching `SoundEffect` could
    /// be found.
    bool playEffect(const std::string& name);

    /// @brief Stops a linked `SoundEffect`.
    /// @param name Name of the `SoundEffect` to be stopped.
    /// @return `true` if the `SoundEffect` was stopped. `false` if no
    /// matching `SoundEffect` could be found.
    bool stopEffect(const std::string& name);
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

#endif
