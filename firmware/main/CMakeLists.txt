idf_component_register(
    SRCS
        "main.cpp"
        "sensors.cpp"
        "feature_pipeline.cpp"
        "ai_processor.cpp"
        "ai_model_data.cpp"
        "alerts.cpp"
        "cloud_client.cpp"
        "simulation.cpp"
    INCLUDE_DIRS "."
    REQUIRES
        driver
        esp_wifi
        esp_adc
        esp_timer
        esp_event
        nvs_flash
        mqtt
        esp_http_client
)

