#include "engine/script/script.hpp"
#include "engine/core/exec/patterns.hpp"
#include "loader/config.hpp"
#include "sid/sidbase.hpp"
#include "log.hpp"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <unordered_set>


// Actors loaded through MEMORY::LOAD_ACTOR, unloaded by SL::CLEAN_MEMORY.
static std::vector<std::string> loadedActors;

namespace AUDIO
{
    uint64_t TRY_PLAY_SOUND(StringId64 sfxName)
    {
        return DC::Call<"play-sound">(sfxName, 0);
    }

    void PLAY_SOUND(StringId64 sfxName)
    {
        (void)TRY_PLAY_SOUND(sfxName);
    }

    void PLAY_SOUND_AT_POSITION(StringId64 sfxName, uint64_t positionPtr)
    {
        DC::Call<"play-sound-at-position">(sfxName, positionPtr, 0, 0);
    }

    uint64_t PLAY_VOICE_LINE(StringId64 npc, StringId64 voiceLineID, uint64_t priority)
    {
        return DC::Call<"say">(npc, voiceLineID, priority, 0);
    }

    uint64_t CURRENT_MUSIC_PLAYLIST()
    {
        return DC::Call<"get-current-music-playlist">();
    }

    void AUDIO_GAMEPLAY_EVENT(StringId64 eventId, uint64_t position, StringId64 causeEntity) // causeEntity = entity that caused the event
    {
        DC::Call<"audio-gameplay-event">(eventId, position, causeEntity);
    }

    void PLAY_MUSIC_PLAYLIST(StringId64 playlistId)
    {
        DC::Call<"play-music-stinger">(playlistId, 0);
    }

    void STOP_MUSIC_PLAYLIST()
    {
        DC::Call<"play-music-stinger">(SID("*music-playlist-force-stop*"), 0);
    }

    void SET_MASK_FLAG(StringId64 entity, StringId64 maskFlag)
    {
        DC::Call<"audio-set-gas-mask-flag">(entity, maskFlag);
    }

    void CLEAR_MASK_FLAG(StringId64 entity)
    {
        DC::Call<"audio-clear-gas-mask-flag">(entity);
    }
}

