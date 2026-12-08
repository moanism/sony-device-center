#pragma once

#include <memory>

namespace sony::devicecenter {

// Pauses whatever media is currently playing on the computer and later resumes
// exactly those players. Used by Quick Attention so a conversation does not
// start an unrelated, already-paused player.
//
// Windows uses the System Media Transport Controls (the same sessions shown in
// the volume flyout). Other platforms get a no-op implementation.
//
// Calls block while the OS answers, so they must run off the GUI thread, and
// all calls on one instance must come from the same thread.
class MediaSessionControl {
public:
    MediaSessionControl();
    ~MediaSessionControl();
    MediaSessionControl(const MediaSessionControl&) = delete;
    MediaSessionControl& operator=(const MediaSessionControl&) = delete;

    // Pauses every playing session and remembers them. Returns how many paused.
    int pausePlaying() noexcept;
    // Resumes the sessions remembered by the last pausePlaying(), then forgets them.
    void resumePaused() noexcept;
    // Forgets remembered sessions without resuming them.
    void forget() noexcept;

    static bool supported() noexcept;

private:
    struct Impl;
    std::unique_ptr<Impl> _impl;
};

} // namespace sony::devicecenter
