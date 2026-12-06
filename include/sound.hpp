/* AUDIOPLAYER (Header) - Ethan Jones - audioplayer
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef SOUND_H
#define SOUND_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <atomic>
#include <memory>
#include <string>
#include <vector>

#include "miniaudio.h"
/*===========================================================================*/

/*======== SOUND RESOURCE ===================================================*/
/// @brief A container to abstract the playing sounds. Each SoundResource is a
/// representation of a ma_sound type and is responsible for initialization,
/// playing, and destruction.
class SoundResource {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    std::unique_ptr<ma_sound> _sound; /*!< The ID of the sound object this
                                           `SoundResource` Represents */
    bool _initialized = false; //!< If this `SoundResource` is initailized
    std::atomic<bool> _finished{true}; //!< If the sound is finished. Thread safe.
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   private:
    /// @brief Callback for miniaudio to set the finished flag when a sound completes.
    /// @param pUserData Pointer to the owning `SoundResource` instance.
    /// @param pSound Pointer to the miniaudio sound that ended (unused).
    static void onSoundEnd(void* pUserData, ma_sound* pSound);

    /// @brief Moves sound state and rebinds the end callback from another `SoundResource`.
    /// @param other Source `SoundResource` moved from.
    void moveFrom(SoundResource& other) noexcept;

   public:
    /// @brief Constructs an uninitialized `SoundResource`.
    SoundResource() = default;

    /// @brief Initializes a `SoundResource` from a sound file.
    /// @param engine The `AudioEngine` to bind to.
    /// @param filePath The file to load. Supports WAV, FLAC, and MP3.
    /// @param flags What flags to use.
    /// @param group What sound group to assign to.
    SoundResource(
        ma_engine* engine,
        const char* filePath,
        ma_uint32 flags = MA_SOUND_FLAG_DECODE,
        ma_sound_group* group = nullptr);

    /// @brief Creates a shared-resource copy from an existing template `SoundResource`.
    /// @param engine The `AudioEngine` to bind to.
    /// @param templateSound The `SoundResource` to clone from.
    /// @param flags What flags to use.
    /// @param group What sound group to assign to.
    static SoundResource cloneFrom(
        ma_engine* engine,
        SoundResource& templateSound,
        ma_uint32 flags = MA_SOUND_FLAG_DECODE,
        ma_sound_group* group = nullptr);

    /// @brief Destroys the `SoundResource` and uninitializes its sound data.
    ~SoundResource();

    SoundResource(const SoundResource&) = delete;
    SoundResource& operator=(const SoundResource&) = delete;

    /// @brief Move constructor for `SoundResource`.
    /// @param other Source `SoundResource` to move from.
    SoundResource(SoundResource&& other) noexcept;

    /// @brief Move assignment operator for `SoundResource`.
    /// @param other Source `SoundResource` to move from.
    /// @return Reference to this `SoundResource`.
    SoundResource& operator=(SoundResource&& other) noexcept;

    /// @brief Destroys all data associated with this `SoundResource` and resets it.
    void reset();

    /// @brief Checks if this `SoundResource` has finished playing and is ready to be recycled.
    /// @return `true` if finished, `false` if not.
    bool isFinished() const;

    /// @brief Updates the finished state per frame.
    void updateFinishedState();

    /// @brief Plays a sound effect from the beginning.
    /// @return `true` if the sound effect was able to start, `false` if it wasn't.
    bool playFromStart();

    /// @brief Verifies if a sound is initialized.
    /// @return `true` if so, `false` if not.
    bool isValid() const;

    /// @brief Stops the currently playing sound and sets the finished flag.
    void stop();
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== AUDIOPLAYER ======================================================*/
class SoundEffect {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    std::vector<SoundResource> _pool; //!< Pool for multiple overlapping effects
    std::string _name; //!< How this `SoundEffect` is referred to in the AudioEngine
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   public:
    /// @brief Constructs a `SoundEffect` with a pool of playable sound instances.
    /// @param name The name of the sound effect to be used when referencing this
    /// `SoundEffect`.
    /// @param engine The `AudioEngine` each `SoundResource` should bind to.
    /// @param filePath The file to load. Supports WAV, FLAC, and MP3.
    /// @param poolSize The number of instances to be loaded to support multiple
    /// copies of this sound to play and overlap.
    SoundEffect(std::string name, ma_engine* engine, const std::string& filePath, std::size_t poolSize);
    ~SoundEffect() = default;

    SoundEffect(const SoundEffect&) = delete;
    SoundEffect& operator=(const SoundEffect&) = delete;
    SoundEffect(SoundEffect&&) noexcept = default;
    SoundEffect& operator=(SoundEffect&&) noexcept = default;

    // void play();
    // void play_callback(void (*callback)());

    /// @brief Starts a `SoundResource` (if available) to play the sound.
    /// @param engine Audio engine associated with playback.
    /// @return `true` if a `SoundResource` was found and able to start playing,
    /// `false` if all `SoundResources` are busy or the one we chose failed to start.
    bool playFromStart(ma_engine* engine);
    // void playFromStart_callback(void (*callback)());

    /// @brief Stops all sounds from every `SoundResource`.
    void stopAll();
    // void pauseAll();

    /// @brief Gets the name of this `SoundEffect`.
    /// @return Const reference to the sound effect's name.
    const std::string& name() const;
    /*-------- OPERATOR OVERLOADS -------------------------------------------*/
    bool operator==(SoundEffect&) const;
    bool operator<(SoundEffect&) const;
    bool operator>(SoundEffect&) const;
    bool operator<=(SoundEffect&) const;
    bool operator>=(SoundEffect&) const;
    bool operator!=(SoundEffect&) const;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== OTHER FUNCTION PROTOTYPES ========================================*/

/*===========================================================================*/

#endif
