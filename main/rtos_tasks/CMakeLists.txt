set(src_dirs
            WIFI)

set(include_dirs
            WIFI)

set(requires
            freertos
            driver
            esp_wifi
            esp_event
            esp_netif
            log
            nvs_flash)

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires})
