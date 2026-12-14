cmake_minimum_required(VERSION 3.22.1)
project("ioschecker")

set(PREBUILT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/prebuilt/${ANDROID_ABI})

include_directories(${PREBUILT_DIR}/include)
link_directories(${PREBUILT_DIR}/lib)

add_library(ioschecker SHARED native-lib.cpp)

target_link_libraries(ioschecker
        imobiledevice-1.0
        usbmuxd-2.0
        imobiledevice-glue-1.0
        plist-2.0
        usb-1.0
        ssl
        crypto
        log
        android)
