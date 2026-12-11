idf_component_register(SRCS "app_main.c" "hdc_smoke.c" "hdc_hamming_s3.S"
                       INCLUDE_DIRS "."
                       PRIV_REQUIRES esp_timer heap esp_system)
set_source_files_properties(hdc_smoke.c PROPERTIES COMPILE_OPTIONS "-std=c11;-Wpedantic")
target_compile_definitions(${COMPONENT_LIB} PRIVATE HDC_XTENSA_ASM=1)
