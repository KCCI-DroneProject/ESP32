#include "KNetworkTask.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"

#include "esp_wifi_types_generic.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "nvs_flash.h"

#include "KNetworkTask.h"

using namespace KDrone;

KNetworkTask::~KNetworkTask()
{
    this->deinitWIFI();
    this->disconnectWIFI();
}

esp_err_t KNetworkTask::setWIFIConfig(wifi_init_config_t &config) noexcept
{
    config = WIFI_INIT_CONFIG_DEFAULT();
    this->WIFIConfig = config;
    return ESP_OK;
}

esp_err_t KNetworkTask::initWIFI(wifi_init_config_t &config)
{
    esp_err_t result;
    // Wi-Fi 드라이버 설정을 저장할 기본 NVS를 준비.
    ESP_ERROR_CHECK(nvs_flash_init());
    // 네트워크 인터페이스와 이벤트 루프를 준비.
    result = setWIFIConfig(config);
    if (result != ESP_OK)
    {
        ESP_LOGE(KNetworkTaskTAG, "error set wifi config\n");
        return ESP_ERR_WIFI_NOT_INIT;
    }
    return ESP_OK;
}