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
    static void start();

  private:
    void end() noexcept;
    esp_err_t setWIFIConfig(wifi_init_config_t &) noexcept;
    esp_err_t initWIFI(wifi_init_config_t &WIFIConfig);
    esp_err_t deinitWIFI();
    esp_err_t connectWIFI(const char *ip, const char *password);
    esp_err_t disconnectWIFI();
    bool isWIFIConnected();

  private:
    wifi_init_config_t WIFIConfig;
};
} // namespace KDrone