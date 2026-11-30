#include "../../feeder/src/ObsNativeNv12FastPath.h"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <vector>

int main() {
    constexpr std::uint32_t width = 1280;
    constexpr std::uint32_t height = 720;
    constexpr std::size_t frameBytes = std::size_t(width) * height * 3 / 2;
    std::vector<std::uint8_t> src(frameBytes), dest(frameBytes, 0);
    for (std::size_t i = 0; i < frameBytes; ++i)
        src[i] = static_cast<std::uint8_t>((i * 37u + 19u) & 0xffu);
    using avcam::obs::CopyNativeNv12Frame;
    assert(CopyNativeNv12Frame(src.data(), src.size(), width, height,
                               dest.data(), dest.size(), width, height));
    assert(src == dest);
    std::fill(dest.begin(), dest.end(), 0);
    assert(!CopyNativeNv12Frame(src.data(), src.size(), 640, 480,
                                dest.data(), dest.size(), width, height));
    assert(!CopyNativeNv12Frame(src.data(), src.size() - 1, width, height,
                                dest.data(), dest.size(), width, height));
    assert(!CopyNativeNv12Frame(src.data(), src.size(), width, height,
                                dest.data(), dest.size() - 1, width, height));
    assert(!CopyNativeNv12Frame(src.data(), src.size(), width | 1u, height,
                                dest.data(), dest.size(), width | 1u, height));
    assert(!CopyNativeNv12Frame(nullptr, src.size(), width, height,
                                dest.data(), dest.size(), width, height));
    assert(!CopyNativeNv12Frame(src.data(), src.size(), width, height,
                                nullptr, dest.size(), width, height));
    const std::size_t vgaBytes = std::size_t(640u) * 480u * 3u / 2u;
    std::vector<std::uint8_t> vga(vgaBytes, 71), out(vgaBytes, 0);
    assert(CopyNativeNv12Frame(vga.data(), vga.size(), 640, 480,
                               out.data(), out.size(), 640, 480));
    assert(vga == out);
    std::puts("AVCAM_OBS_NATIVE_NV12_FAST_PATH_PASS");
}
