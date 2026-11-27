/* 카메라 태스크의 실행 흐름을 구현할 위치입니다. */
#include "KCameraTask.h"
#include "KCameraManager.h"
#include "esp_camera.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "portmacro.h"

using namespace KDrone;

namespace KDrone
{

camera_config_t createCameraConfig()
{
    camera_config_t config{};

    config.pin_pwdn = 32;
    config.pin_reset = -1;

    config.pin_xclk = 0;
    config.pin_sccb_sda = 26;
    config.pin_sccb_scl = 27;

    config.pin_d0 = 5;
    config.pin_d1 = 18;
    config.pin_d2 = 19;
    config.pin_d3 = 21;
    config.pin_d4 = 36;
    config.pin_d5 = 39;
    config.pin_d6 = 34;
    config.pin_d7 = 35;

    config.pin_vsync = 25;
    config.pin_href = 23;
    config.pin_pclk = 22;

    config.xclk_freq_hz = 20000000;

    config.ledc_timer = LEDC_TIMER_0;
    config.ledc_channel = LEDC_CHANNEL_0;

    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;

    // 초기 확인은 PSRAM에 의존하지 않는 단일 버퍼 사용.
    config.fb_count = 1;
    config.fb_location = CAMERA_FB_IN_DRAM;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

    config.jpeg_buffer_size = 0;

    return config;
}

} // namespace KDrone

esp_err_t KCameraTask::start()
{
    KCameraTask &task = KCameraTask::getInstance();

    if (task.isStarted.load())
    {
        return ESP_ERR_INVALID_STATE;
    }
    task.isStarted.store(true);
    task.isRunning.store(false);
    task.isStopRequested.store(false);
    const camera_config_t config = createCameraConfig();

    const BaseType_t result = xTaskCreate(taskEntry, "camera task", kStackBytes, (void *)&config, kPriority, nullptr);
    if (result != pdPASS)
    {
        ESP_LOGE(kCameraTaskTag, "failed to create camera task\n");
        task.isStarted.store(false);
        task.isRunning.store(false);
        return ESP_ERR_INVALID_RESPONSE;
    }

    return ESP_OK;
}

void KCameraTask::requestStop() noexcept { this->isStopRequested.store(true); }

bool KCameraTask::checkIsRunning() const noexcept { return this->isRunning.load(); }

void KCameraTask::taskEntry(void *arg)
{
    KCameraTask &obj = KCameraTask::getInstance();
    if (!obj.isRunning.load())
    {
        obj.isRunning.store(true);
        obj.initConfig(*((camera_config_t *)arg));
        obj.run();
        obj.isRunning.store(false);
        obj.isStarted.store(false);
        vTaskDelete(nullptr);
    }
}
void KCameraTask::initConfig(const camera_config_t &config) { this->cameraConfig = config; }
void KCameraTask::run()
{
    KCameraManager &manager = KCameraManager::getInstance();
    esp_err_t result;
    if (!manager.checkIsInitialized() && (result = manager.initialize(this->cameraConfig) != ESP_OK))
    {
        ESP_LOGE(kCameraTaskTag, "failed to initialize camera manager");
        return;
    }
    ESP_LOGI(kCameraTaskTag, "started gather frame\n");
    while (!this->isStopRequested.load())
    {
        if (!manager.hasAcquiredFrame())
        {
            Frame frame{};
            const esp_err_t result = manager.acquireFrame(frame);
            if (result == ESP_OK)
            {
                processFrame(frame);
                manager.releaseFrame();
                frame = {};
            }
            else
            {
                ESP_LOGE(kCameraTaskTag, "failed to acquire frame\n");
            }
            vTaskDelay(pdMS_TO_TICKS(200));
        }
    }
    manager.deinitialize();
}

void KCameraTask::processFrame(Frame &frame) noexcept
{
    const FrameMetadata metadata = frame.metadata;
    ESP_LOGI(kCameraTaskTag, "frame id : %zu resolution : %zu * %zu size: %zu", metadata.frameId, metadata.width,
             metadata.height, metadata.payloadSize);
}
