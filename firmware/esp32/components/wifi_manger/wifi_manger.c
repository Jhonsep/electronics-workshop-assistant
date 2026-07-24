#include "wifi_manager.h"

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"


static const char *TAG = "WiFi";

static bool s_wifi_connected = false;

esp_err_t wifi_manager_init(void){

    ESP_LOGI(TAG, "Initializing WiFi manager ...");

    // Initialize NVS 

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || 
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
            ESP_ERROR_CHECK(nvs_flash_erase());
            ret = nvs_flash_init();
        }

    ESP_ERROR_CHECK(ret);

    // Initialize esp_netif
    ESP_ERROR_CHECK(esp_netif_init());

    //Create default event loop
    ESP_ERROR_CHECK(esp_event_loop_create_default());

   
    return ESP_OK;
}

bool wifi_manager_is_connected(void){
    return s_wifi_connected;
}