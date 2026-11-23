# ESP32

DFR0602 ESP32-CAM 펌웨어 프로젝트입니다.
ESP-IDF v5.5.6 / 타깃 `esp32` / 애플리케이션 C++17을 사용합니다.
현재는 C++ 개발 환경과 클래스 작성 위치를 구성한 단계이며, 카메라 및 태스크 기능은 아직 구현하지 않았습니다.

## 폴더 구조

```text
ESP32/
├── CMakeLists.txt
├── README.md
├── .vscode/
│   ├── settings.json       # ESP-IDF SDK 선택 및 IntelliSense 빌드 정보
│   └── extensions.json     # ESP-IDF / C·C++ 확장 권장
└── main/
    ├── CMakeLists.txt
    ├── include/              # 헤더 파일: 외부 인터페이스 및 타입 선언
    │   └── KCameraManager.h
    └── src/                  # 구현 파일
        ├── app_main.cpp      # C linkage를 사용하는 ESP-IDF 진입점
        └── KCameraManager.cpp
```

위 구조는 현재 빌드 대상을 표시합니다. 이전 C 기반 `camera_task.c`,
`frame_processor.c` 및 관련 헤더는 보존하되 현재 빌드 목록에서 제외합니다.

`app_main.cpp`는 ESP-IDF가 호출하는 진입점이므로 별도 헤더를 두지 않습니다.
진입점은 `extern "C" void app_main(void)`로 정의합니다.
클래스는 같은 이름의 `.h`와 `.cpp`를 각각 `include/`, `src/`에 배치합니다.
헤더에 함수 구현을 작성하지 않고, 공개할 선언만 작성합니다.

`main/CMakeLists.txt`의 `SRCS`에 구현 파일을 등록하고, `INCLUDE_DIRS`에는
`include`를 지정합니다. 소스에서 헤더는 `#include "KCameraManager.h"`와 같이
파일 이름으로 포함할 수 있습니다. `.cpp` 파일을 추가하면 `SRCS`에도 등록합니다.

## 예정된 클래스 역할

- `KCameraManager`: 카메라 모듈 초기화·해제, JPEG 프레임 획득·반환,
  기본 검사 및 메타데이터 생성. FreeRTOS Task 생성은 담당하지 않습니다.
- `KCameraTask`: `KCameraManager` 객체의 생명주기 관리, FreeRTOS Task 실행 및
  Manager의 프레임 획득 함수 호출. 선언과 구현은 다음 단계에서 추가합니다.

## VS Code 빌드

1. 프로젝트 루트 `ESP32` 폴더를 엽니다.
2. `ESP-IDF: Select Current ESP-IDF Version`에서 v5.5.6을 선택합니다.
3. 타깃은 `esp32`를 사용합니다. 이미 설정된 프로젝트에서 다시 설정할 필요는 없습니다.
4. `ESP-IDF: Build your Project`를 실행합니다.

일반 터미널에서는 다음 명령을 사용합니다.

```sh
source ~/.espressif/tools/activate_idf_v5.5.6.sh
cd /Users/wooseok_kim/projects/On_Device_AI/final_project/ESP32
idf.py build
```

`main/CMakeLists.txt`에서 C++ 소스에 `-std=c++17`을 지정합니다.
VS Code C/C++ 확장은 `build/compile_commands.json`의 실제 컴파일 옵션과
헤더 경로를 사용합니다. 새 파일을 등록한 뒤에는 다시 빌드하거나
`ESP-IDF: Run idf.py reconfigure Task`를 실행해 빌드 정보를 갱신합니다.
예외 처리와 RTTI는 ESP-IDF의 기본 비활성 설정을 사용합니다.

[ESP-IDF C++ 개발 안내](https://docs.espressif.com/projects/esp-idf/en/v5.5/esp32/api-guides/cplusplus.html)

## 카메라 드라이버 의존성

`esp_camera.h`는 ESP-IDF 기본 헤더가 아니라 `espressif/esp32-camera`
컴포넌트에서 제공합니다. `main/idf_component.yml`에 의존성을 선언하며,
Component Manager가 다운로드와 헤더 검색 경로 구성을 담당합니다.
이미 빌드한 프로젝트에 매니페스트를 처음 추가했다면
`idf.py reconfigure build`를 실행해 CMake 재구성과 빌드를 수행합니다.
설치 이후에는 `idf.py build`를 사용합니다.

```yaml
dependencies:
  espressif/esp32-camera: "^2.1.9"
```

설치 후 헤더 위치는 `managed_components/espressif__esp32-camera/driver/include/esp_camera.h`입니다.
VS Code에서만 헤더 오류가 남으면 빌드 완료 후 `C/C++: Reset IntelliSense Database`를
실행하고, 필요하면 `Developer: Reload Window`를 실행합니다.

[공식 카메라 드라이버 설치 안내](https://components.espressif.com/components/espressif/esp32-camera)

네트워크 송신 모듈은 송신 단계에서 같은 규칙으로 추가합니다.
`build/`, `managed_components/`, `sdkconfig`는 로컬 생성 파일로 Git에서 제외하며,
생성되는 `dependencies.lock`은 저장소에 포함합니다.
