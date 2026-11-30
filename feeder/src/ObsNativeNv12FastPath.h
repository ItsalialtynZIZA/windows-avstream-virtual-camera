#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

// Preserve the OBS NV12 payload when its dimensions already match the
// downstream 1280x720 AvCam transport. This avoids a lossy and CPU-heavy
// NV12 -> BGRA -> NV12 roundtrip; BGRA is still used for the MJPEG path.
namespace avcam { namespace obs {

inline bool CopyNativeNv12Frame(
    const std::uint8_t* source, std::size_t sourceBytes,
    std::uint32_t sourceWidth, std::uint32_t sourceHeight,
    std::uint8_t* destination, std::size_t destinationBytes,
    std::uint32_t targetWidth, std::uint32_t targetHeight) noexcept {
    if (!source || !destination ||
        sourceWidth == 0 || sourceHeight == 0 ||
        (sourceWidth & 1u) || (sourceHeight & 1u) ||
        sourceWidth != targetWidth || sourceHeight != targetHeight)
        return false;
    const std::uint64_t pixels =
        static_cast<std::uint64_t>(sourceWidth) * sourceHeight;
    const std::uint64_t requiredBytes = pixels + pixels / 2u;
    if (requiredBytes > static_cast<std::uint64_t>(SIZE_MAX) ||
        sourceBytes != requiredBytes || destinationBytes != requiredBytes)
        return false;
    std::memcpy(destination, source, static_cast<std::size_t>(requiredBytes));
    return true;
}

}} // namespace avcam::obs
