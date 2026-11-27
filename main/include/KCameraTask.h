#pragma once
/* 카메라 태스크의 외부 인터페이스를 정의할 위치입니다. */
#include "esp_camera.h"
#include "freertos/FreeRTOS.h"
#include <atomic>
// #include "KCameraManager.h"
class KCameraManager;
struct Frame;
namespace KDrone
{
constexpr const char *kCameraTaskTag = "KCameraTask";
constexpr const uint32_t kStackBytes = 4096;
constexpr UBaseType_t kPriority = 5;

class KCameraTask final
{
  public:
    explicit KCameraTask() = default;
    ~KCameraTask() = default;
    KCameraTask(const KCameraTask &) = delete;
    KCameraTask(KCameraTask &&) = delete;
    KCameraTask &operator=(const KCameraTask &) = delete;
    KCameraTask &operator=(KCameraTask &&) = delete;

    static esp_err_t start();
    void requestStop() noexcept;
    bool checkIsRunning() const noexcept;
    static KCameraTask &getInstance()
    {
        static KCameraTask task;
        return task;
    }

  private:
    static void taskEntry(void *arg);
    void run();
    void initConfig(const camera_config_t &config);
    void processFrame(Frame &frame) noexcept;

  private:
    camera_config_t cameraConfig;
    std::atomic<bool> isStarted{false};
    std::atomic<bool> isRunning{false};
    std::atomic<bool> isStopRequested{false};
};

typedef struct argType_t
{
    KCameraTask task;
    camera_config_t config;
} argType;

} // namespace KDrone