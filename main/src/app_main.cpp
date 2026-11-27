#include "KCameraTask.h"

#include "esp_camera.h"
#include "esp_err.h"
using namespace KDrone;

extern "C" void app_main(void)
{

    // app_main() 반환 후에도 객체가 유지되어야 한다.
    KCameraTask::start();
}