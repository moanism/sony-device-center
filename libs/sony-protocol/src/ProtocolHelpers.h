#pragma once

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <string>
#include <utility>

// Byte-level helpers shared by the V1 and V2 command sets. Both generations
// encode equalizer values as value+10 and report the same codec codes.
namespace sony::protocol::detail {

inline std::string codecName(uint8_t code) {
    switch (code) {
        case 0x01: return "SBC";
        case 0x02: return "AAC";
        case 0x10: return "LDAC";
        case 0x20: return "aptX";
        case 0x21: return "aptX HD";
        default:   return "";
    }
}

// Auto power off byte pairs, indexed by sony::protocol::AutoPowerOff
// (0=Off, 1=5min, 2=30min, 3=1h, 4=3h, 5=when taken off). V2 carries them in
// 27/28 05 <c0> <c1>; V1 in F7/F8 04 01 <c0> <c1>. Same table as
// Gadgetbridge's AutomaticPowerOff and the legacy Client/Headphones.cpp.
inline constexpr std::pair<uint8_t, uint8_t> kAutoPowerOffCodes[] = {
    { 0x11, 0x00 }, { 0x00, 0x00 }, { 0x01, 0x01 }, { 0x02, 0x02 }, { 0x03, 0x03 }, { 0x10, 0x00 }
};

// Index of a reported code pair, or -1 when the pair is not one we know.
inline int autoPowerOffIndexFromCode(uint8_t c0, uint8_t c1) {
    for (int i = 0; i < static_cast<int>(std::size(kAutoPowerOffCodes)); i++) {
        if (kAutoPowerOffCodes[i].first == c0 && kAutoPowerOffCodes[i].second == c1) return i;
    }
    return -1;
}

inline uint8_t clampEqValue(int v) {
    return static_cast<uint8_t>(std::max(-10, std::min(10, v)) + 10);
}

// The newer 10-band layout (e.g. WH-1000XM6) encodes each band as a raw,
// unsigned device value with no +10 bias -- a real capture of Sound Connect
// showed the range 0x00..0x0c (0..12). Sound Connect's own dB labels for
// this scale have not been reverse-engineered, so callers see/set these as
// opaque raw units rather than a (possibly wrong) dB conversion.
inline uint8_t clampEqValueRaw(int v) {
    return static_cast<uint8_t>(std::max(0, std::min(12, v)));
}

} // namespace sony::protocol::detail
