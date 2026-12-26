# ABOUTME: Reads layout.json and generates layout.h via configure_file.
# ABOUTME: Parallel to BoardOptions.cmake — include this after config.cmake in CMakeLists.txt.

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/layout.json")
file(READ "${CMAKE_SOURCE_DIR}/layout.json" LAYOUT_JSON)

# Main screen — temperature
string(JSON LAYOUT_MAIN_TEMPERATURE_X         GET ${LAYOUT_JSON} screens main temperature x)
string(JSON LAYOUT_MAIN_TEMPERATURE_Y         GET ${LAYOUT_JSON} screens main temperature y)
string(JSON LAYOUT_MAIN_TEMPERATURE_FONT_SIZE GET ${LAYOUT_JSON} screens main temperature font_size)

# Main screen — wind speed
string(JSON LAYOUT_MAIN_WIND_SPEED_X          GET ${LAYOUT_JSON} screens main wind_speed x)
string(JSON LAYOUT_MAIN_WIND_SPEED_Y          GET ${LAYOUT_JSON} screens main wind_speed y)
string(JSON LAYOUT_MAIN_WIND_SPEED_FONT_SIZE  GET ${LAYOUT_JSON} screens main wind_speed font_size)

# Main screen — description
string(JSON LAYOUT_MAIN_DESCRIPTION_X         GET ${LAYOUT_JSON} screens main description x)
string(JSON LAYOUT_MAIN_DESCRIPTION_Y         GET ${LAYOUT_JSON} screens main description y)
string(JSON LAYOUT_MAIN_DESCRIPTION_FONT_SIZE GET ${LAYOUT_JSON} screens main description font_size)

# Main screen — forecast panel, day labels row
string(JSON LAYOUT_MAIN_FORECAST_DAYS_X         GET ${LAYOUT_JSON} screens main forecast_days x)
string(JSON LAYOUT_MAIN_FORECAST_DAYS_Y         GET ${LAYOUT_JSON} screens main forecast_days y)
string(JSON LAYOUT_MAIN_FORECAST_DAYS_FONT_SIZE GET ${LAYOUT_JSON} screens main forecast_days font_size)

# Main screen — forecast panel, high/low row
string(JSON LAYOUT_MAIN_FORECAST_TEMPS_X         GET ${LAYOUT_JSON} screens main forecast_temps x)
string(JSON LAYOUT_MAIN_FORECAST_TEMPS_Y         GET ${LAYOUT_JSON} screens main forecast_temps y)
string(JSON LAYOUT_MAIN_FORECAST_TEMPS_FONT_SIZE GET ${LAYOUT_JSON} screens main forecast_temps font_size)

# Main screen — forecast panel, chance of precipitation row
string(JSON LAYOUT_MAIN_PRECIP_FORECAST_X         GET ${LAYOUT_JSON} screens main precip_forecast x)
string(JSON LAYOUT_MAIN_PRECIP_FORECAST_Y         GET ${LAYOUT_JSON} screens main precip_forecast y)
string(JSON LAYOUT_MAIN_PRECIP_FORECAST_FONT_SIZE GET ${LAYOUT_JSON} screens main precip_forecast font_size)

# Main screen — kitty position (dimensions come from Kitties::w/h)
string(JSON LAYOUT_MAIN_KITTY_X GET ${LAYOUT_JSON} screens main kitty x)
string(JSON LAYOUT_MAIN_KITTY_Y GET ${LAYOUT_JSON} screens main kitty y)

# Main screen — battery info
string(JSON LAYOUT_MAIN_BATTERY_INFO_X         GET ${LAYOUT_JSON} screens main battery_info x)
string(JSON LAYOUT_MAIN_BATTERY_INFO_Y         GET ${LAYOUT_JSON} screens main battery_info y)
string(JSON LAYOUT_MAIN_BATTERY_INFO_FONT_SIZE GET ${LAYOUT_JSON} screens main battery_info font_size)

# Main screen — warnings
string(JSON LAYOUT_MAIN_WARNINGS_X            GET ${LAYOUT_JSON} screens main warnings x)
string(JSON LAYOUT_MAIN_WARNINGS_Y            GET ${LAYOUT_JSON} screens main warnings y)
string(JSON LAYOUT_MAIN_WARNINGS_FONT_SIZE    GET ${LAYOUT_JSON} screens main warnings font_size)

# Loading screen — message
string(JSON LAYOUT_LOADING_MESSAGE_X         GET ${LAYOUT_JSON} screens loading message x)
string(JSON LAYOUT_LOADING_MESSAGE_Y         GET ${LAYOUT_JSON} screens loading message y)
string(JSON LAYOUT_LOADING_MESSAGE_FONT_SIZE GET ${LAYOUT_JSON} screens loading message font_size)

# Loading screen — version
string(JSON LAYOUT_LOADING_VERSION_X         GET ${LAYOUT_JSON} screens loading version x)
string(JSON LAYOUT_LOADING_VERSION_Y         GET ${LAYOUT_JSON} screens loading version y)
string(JSON LAYOUT_LOADING_VERSION_FONT_SIZE GET ${LAYOUT_JSON} screens loading version font_size)

# Loading screen — OTA update prompt
string(JSON LAYOUT_LOADING_OTA_PROMPT_X         GET ${LAYOUT_JSON} screens loading ota_prompt x)
string(JSON LAYOUT_LOADING_OTA_PROMPT_Y         GET ${LAYOUT_JSON} screens loading ota_prompt y)
string(JSON LAYOUT_LOADING_OTA_PROMPT_FONT_SIZE GET ${LAYOUT_JSON} screens loading ota_prompt font_size)

# Loading screen — OTA status line (battery, progress, result)
string(JSON LAYOUT_LOADING_OTA_STATUS_X         GET ${LAYOUT_JSON} screens loading ota_status x)
string(JSON LAYOUT_LOADING_OTA_STATUS_Y         GET ${LAYOUT_JSON} screens loading ota_status y)
string(JSON LAYOUT_LOADING_OTA_STATUS_FONT_SIZE GET ${LAYOUT_JSON} screens loading ota_status font_size)

configure_file(src/layout.h.in ${CMAKE_BINARY_DIR}/generated/weather_station_2/layout.h)
