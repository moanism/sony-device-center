// Windows implementation via C++/WinRT (Windows.Media.Control).
// Kept free of Qt headers: Qt's keyword macros and the WinRT projection
// headers are safest in separate translation units.
#include "MediaSessionControl.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>

#include <vector>

namespace sony::devicecenter {

using winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession;
using winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
using winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

struct MediaSessionControl::Impl {
    bool apartmentReady{false};
    GlobalSystemMediaTransportControlsSessionManager manager{nullptr};
    std::vector<GlobalSystemMediaTransportControlsSession> paused;

    bool ensureManager() {
        if (!apartmentReady) {
            // The worker thread is not a Qt GUI thread, so it can join the
            // multithreaded apartment, where blocking on .get() is allowed.
            try { winrt::init_apartment(winrt::apartment_type::multi_threaded); }
            catch (const winrt::hresult_error&) { /* already initialised on this thread */ }
            apartmentReady = true;
        }
        if (!manager) {
            try { manager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get(); }
            catch (...) { manager = nullptr; }
        }
        return static_cast<bool>(manager);
    }
};

MediaSessionControl::MediaSessionControl() : _impl(std::make_unique<Impl>()) {}

MediaSessionControl::~MediaSessionControl() {
    // Release WinRT references on the owning thread before the apartment goes.
    if (_impl) { _impl->paused.clear(); _impl->manager = nullptr; }
}

int MediaSessionControl::pausePlaying() noexcept {
    try {
        _impl->paused.clear();
        if (!_impl->ensureManager()) return 0;
        for (const auto& session : _impl->manager.GetSessions()) {
            try {
                const auto info = session.GetPlaybackInfo();
                if (!info || info.PlaybackStatus() != GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing)
                    continue;
                if (session.TryPauseAsync().get()) _impl->paused.push_back(session);
            } catch (...) {
                // One misbehaving player must not stop the others from pausing.
            }
        }
        return static_cast<int>(_impl->paused.size());
    } catch (...) {
        return 0;
    }
}

void MediaSessionControl::resumePaused() noexcept {
    try {
        for (const auto& session : _impl->paused) {
            try {
                // Skip players the user restarted or stopped in the meantime.
                const auto info = session.GetPlaybackInfo();
                if (info && info.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Paused)
                    session.TryPlayAsync().get();
            } catch (...) {
                // The player may have closed while paused.
            }
        }
    } catch (...) {}
    _impl->paused.clear();
}

void MediaSessionControl::forget() noexcept { _impl->paused.clear(); }

bool MediaSessionControl::supported() noexcept { return true; }

} // namespace sony::devicecenter
