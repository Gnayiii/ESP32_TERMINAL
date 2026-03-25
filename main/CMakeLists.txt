set(INCLUDES "."
             "rtos_tasks"
             "UI"
             "./UI/generated"
             "./UI/custom"
             "./UI/generated/guider_customer_fonts"
             "./UI/app")
file(GLOB_RECURSE SOURCES
    "./*.c"
    "./UI/generated/*.c"
    "./UI/generated/images/*.c"
    "./UI/custom/*.c"
    "./UI/app/game.c"
    "./UI/generated/guider_customer_fonts/*.c"
)

idf_component_register(
    SRCS             ${SOURCES}
    INCLUDE_DIRS     ${INCLUDES}
    REQUIRES         BSP esp_mm esp_timer esp_wifi esp_event esp_netif lwip log nvs_flash json
                     esp_http_client spiffs esp_audio_codec fatfs driver esp_websocket_client mbedtls
)

target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)

spiffs_create_partition_image(img ../img FLASH_IN_PROJECT)
