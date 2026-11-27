#pragma once

#include <cstddef>
#include <cstdint>

#include "esp_camera.h"

#include "esp_err.h"
/* KCameraTask 하나에서 순차적으로 호출합니다. 드라이버를 외부에서 해제하지 않습니다. */
struct FrameMetadata
{
    std::uint32_t frameId = 0;
    std::int64_t accquiredAtUs = 0;
    std::size_t width = 0;
    std::size_t height = 0;
    std::size_t payloadSize = 0;
    pixformat_t pixelFormat = PIXFORMAT_JPEG;
};

struct Frame
{
    // releaseFrame() 또는 Manager 소멸 이후에는 data를 사용할 수 없습니다.
    const std::uint8_t *data = nullptr;
    FrameMetadata metadata{};
};

namespace KDrone
{
constexpr const char *TAG = "KCameraManager";

class KCameraManager final
{
  public:
    KCameraManager() = default;
    ~KCameraManager() noexcept;
    KCameraManager(const KCameraManager &) = delete;
    KCameraManager &operator=(const KCameraManager &) = delete;
    KCameraManager(KCameraManager &&) = delete;
    KCameraManager &operator=(KCameraManager &&) = delete;
    esp_err_t initialize(const camera_config_t &config);
    esp_err_t deinitialize();
    esp_err_t acquireFrame(Frame &outFrame);
    void releaseFrame() noexcept;
    bool checkIsInitialized() const noexcept;
    bool hasAcquiredFrame() const noexcept;
    static KCameraManager &getInstance() noexcept
    {
        static KCameraManager manager;
        return manager;
    }

  private:
    esp_err_t validateConfig(const camera_config_t &config) const;
    esp_err_t validateFrame(const camera_fb_t &frame) const;
    FrameMetadata createMetadata(const camera_fb_t &frame, std::uint32_t frameId, std::int64_t acquiredAtUs) const;

  private:
    bool isInitialized = false;
    camera_config_t config{};
    camera_fb_t *currentFrame = nullptr;
    std::uint32_t nextFrameId = 0;
};

} // namespace KDrone