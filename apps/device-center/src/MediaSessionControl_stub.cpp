#include "MediaSessionControl.h"

namespace sony::devicecenter {

struct MediaSessionControl::Impl {};

MediaSessionControl::MediaSessionControl() : _impl(std::make_unique<Impl>()) {}
MediaSessionControl::~MediaSessionControl() = default;
int MediaSessionControl::pausePlaying() noexcept { return 0; }
void MediaSessionControl::resumePaused() noexcept {}
void MediaSessionControl::forget() noexcept {}
bool MediaSessionControl::supported() noexcept { return false; }

} // namespace sony::devicecenter
