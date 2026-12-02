#include "KNetworkTask.h"
#include "KNetworkManager.h"

#include "esp_log.h"
#include "freertos/task.h"

namespace
{
constexpr const char *kNetworkTaskTag = "KNetworkTask";
}

namespace KDrone
{
std::atomic<bool> KNetworkTask::isStarted{false};
std::atomic<bool> KNetworkTask::isStopRequested{false};

esp_err_t KNetworkTask::start()
{
    if (isStarted.exchange(true))
    {
        return ESP_ERR_INVALID_STATE;
    }

    isStopRequested.store(false);
    const BaseType_t result = xTaskCreate(networkTaskFun, "network task", kStackBytes, nullptr, kPriority, nullptr);
    if (result != pdPASS)
    {
        isStarted.store(false);
        ESP_LOGE(kNetworkTaskTag, "failed to create network task");
        return ESP_ERR_NO_MEM;
    }

    return ESP_OK;
}

void KNetworkTask::end() noexcept { isStopRequested.store(true); }

void KNetworkTask::wifiEvnetHandler(void *arg, esp_event_base_t eventBase, std::int32_t eventId,
                                    void *eventData) noexcept
{
    if (arg == nullptr)
    {
        return;
    }

    KNetworkManager &manager = *static_cast<KNetworkManager *>(arg);
    manager.handleWIFIEvent(eventBase, eventId, eventData);
}

void KNetworkTask::networkTaskFun(void *arg)
{
    (void)arg;

    {
        KNetworkManager &manager = KNetworkManager::getInstance();
        const esp_err_t initResult = manager.WIFIInit(&KNetworkTask::wifiEvnetHandler);
        if (initResult != ESP_OK)
        {
            ESP_LOGE(kNetworkTaskTag, "failed to initialize wifi: %s", esp_err_to_name(initResult));
        }
        else
        {
            const esp_err_t connectResult = manager.WIFIConnect();
            if (connectResult != ESP_OK)
            {
                ESP_LOGE(kNetworkTaskTag, "failed to request wifi connection: %s", esp_err_to_name(connectResult));
            }
            else
            {
                ESP_LOGI(kNetworkTaskTag, "network task started");
                while (!isStopRequested.load())
                {
                    // 이후 프레임 Queue 수신 및 UDP 송신 흐름을 이곳에 추가합니다.
                    vTaskDelay(pdMS_TO_TICKS(100));
                }
            }

            const esp_err_t cleanupResult = manager.WIFIDeinit();
            if (cleanupResult != ESP_OK)
            {
                ESP_LOGE(kNetworkTaskTag, "failed to deinitialize wifi: %s", esp_err_to_name(cleanupResult));
            }
        }
    }

    isStarted.store(false);
    vTaskDelete(nullptr);
}
} // namespace KDrone
