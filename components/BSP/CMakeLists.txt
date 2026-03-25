set(src_dirs
            LED
            MYIIC
            XL9555
            RGBLCD
            MYSPI
            MYI2S
            SPI_SD
            ES8388
            TOUCH)

set(include_dirs
            LED
            MYIIC
            XL9555
            RGBLCD
            MYSPI
            MYI2S
            SPI_SD
            ES8388
            TOUCH)

set(requires
            driver
            esp_lcd
            fatfs)

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires})

component_compile_options(-ffast-math -O3 -Wno-error=format=-Wno-format)