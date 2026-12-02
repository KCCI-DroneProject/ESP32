#pragma once

#include <atomic>
#include <cstdint>

#include "esp_err.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"

#include "esp_wifi_types_generic.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"

struct Frame;

namespace KDrone
{
const char KNetworkTaskTAG[] = "KNetworkTask";
class KNetworkTask final
{
  public:
    explicit KNetworkTask() = default;
    ~KNetworkTask() noexcept;
    KNetworkTask(const KNetworkTask &) = delete;
    KNetworkTask(KNetworkTask &&) = delete;
    KNetworkTask &operator=(KNetworkTask &) = delete;
    KNetworkTask &operator=(KNetworkTask &&) = delete;
    static KNetworkTask &getInstance() noexcept
    {
        static KNetworkTask networkTask;
        return networkTask;
    }
    static esp_err_t start();
    bool isWIFIConnected() const noexcept;

  private:
    void end() noexcept;
    esp_err_t setInitWIFIConfig() noexcept;
    esp_err_t setWIFIConfig(const char[], const char[]) noexcept;
    esp_err_t initWIFI() noexcept;
    esp_err_t deinitWIFI() noexcept;
    esp_err_t connectWIFI() noexcept;
    esp_err_t disconnectWIFI() noexcept;
    static void wifiEvnetHandler(void *arg, esp_event_base_t eventBase, std::int32_t eventId, void *eventData) noexcept;

  private:
    wifi_init_config_t InitWIFIConfig{};
    wifi_config_t wifiConfig{};
    esp_netif_t *wifiNetif{nullptr};
    esp_event_handler_instance_t wifiConnectedEventHandler{nullptr};
    esp_event_handler_instance_t wifiDisconnectedEventHandler{nullptr};
    std::atomic<bool> wifiInitialized{false};
    std::atomic<bool> wifiStarted{false};

    // AP 연결 여부이며, IP 주소 획득 여부는 포함하지 않습니다.
    std::atomic<bool> wifiConnected{false};
    // 의도적인 해제 요청 후, 해제 이벤트 처리가 끝날 때까지 true입니다.
    std::atomic<bool> wifiDisconnectRequested{false};
};
} // namespace KDrone
