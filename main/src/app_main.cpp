#include "KCameraTask.h"
#include "KNetworkTask.h"
#include "driver/gpio.h"
#include "esp_err.h"

namespace KDrone
{
void initializeTokayPower()
{
    constexpr gpio_num_t powerEnablePin = GPIO_NUM_14;

    gpio_config_t config{};
    config.pin_bit_mask = 1ULL << powerEnablePin;
    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    // 출력으로 전환하기 전에 HIGH 값을 준비합니다.
    ESP_ERROR_CHECK(gpio_set_level(powerEnablePin, 1));
    ESP_ERROR_CHECK(gpio_config(&config));
}
} // namespace KDrone

extern "C" void app_main(void)
{
    KDrone::initializeTokayPower();
    KDrone::KNetworkTask::start();
    //   ESP_ERROR_CHECK(KDrone::KCameraTask::start());
}
