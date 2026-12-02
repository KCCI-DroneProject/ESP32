idf_component_register(
    SRCS
        "src/app_main.cpp"
        "src/KCameraManager.cpp"
        "src/KCameraTask.cpp"
        "src/KNetworkTask.cpp"
        "src/KNetworkManager.cpp"
    INCLUDE_DIRS
        "include"
)

# ESP-IDF 기본 C++ 표준 대신 이 컴포넌트에는 C++17을 사용합니다.
# C 소스가 추가되더라도 이 옵션은 C++ 소스에만 적용됩니다.
target_compile_options(${COMPONENT_LIB} PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:-std=c++17>"
)
