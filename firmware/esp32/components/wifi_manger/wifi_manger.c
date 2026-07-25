#include "wifi_manager.h"

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include <string.h>

#define WIFI_SSID "Jhonsep"
#define WIFI_PASSWORD "Pz91Vs82Vnzla37"


static const char *TAG = "WiFi";
static bool s_is_connected = false;
static esp_event_handler_instance_t s_wifi_event_instance = NULL;
static esp_event_handler_instance_t s_ip_event_instance = NULL;

static void wifi_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data);

static void ip_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data);

static esp_err_t wifi_init_nvs(void);

static esp_err_t wifi_init_network(void);

static esp_err_t wifi_init_driver(void);

static esp_err_t wifi_register_events(void);

static esp_err_t wifi_start(void);

esp_err_t wifi_manager_init(void){

    ESP_LOGI(TAG, "Initializing WiFi manager ...");

    ESP_ERROR_CHECK(wifi_init_nvs());

    ESP_ERROR_CHECK(wifi_init_network());

    ESP_ERROR_CHECK(wifi_init_driver());

    ESP_ERROR_CHECK(wifi_register_events());

    ESP_ERROR_CHECK(wifi_start());

    return ESP_OK;
   
}

bool wifi_manager_is_connected(void){
    return s_is_connected;
}

// Initialize NVS 
static esp_err_t wifi_init_nvs(void){


    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || 
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
            ESP_ERROR_CHECK(nvs_flash_erase());
            ret = nvs_flash_init();
        }

    ESP_ERROR_CHECK(ret);

    return ret;
}

// Network interface initialization
static esp_err_t wifi_init_network(void){
    
    
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    
    return ESP_OK;
}

// Initialization of wifi with default config
static esp_err_t wifi_init_driver(void){

    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    
    return ESP_OK;
}

// Register wifi and ip events
static esp_err_t wifi_register_events(void){
    
    ESP_ERROR_CHECK(
        esp_event_handler_instance_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            &wifi_event_handler,
            NULL,
            &s_wifi_event_instance));

    ESP_ERROR_CHECK(
        esp_event_handler_instance_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            &ip_event_handler,
            NULL,
            &s_ip_event_instance));
   
    
    return ESP_OK;
    
}

static esp_err_t wifi_start(void){
    wifi_config_t wifi_config = {
        .sta = {
           .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };

    strncpy((char *)wifi_config.sta.ssid,
        WIFI_SSID,
        sizeof(wifi_config.sta.ssid));
    
    strncpy((char *)wifi_config.sta.password,
        WIFI_PASSWORD,
        sizeof(wifi_config.sta.password));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    ESP_ERROR_CHECK(
    esp_wifi_set_config(
        WIFI_IF_STA,
        &wifi_config));

    ESP_ERROR_CHECK(esp_wifi_start());
    
    return ESP_OK;
}

// Event handler for wifi events
static void wifi_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data){

    switch(event_id){
        case WIFI_EVENT_STA_START:
            ESP_LOGI(TAG, "WiFi started, connecting...");
            ESP_ERROR_CHECK(esp_wifi_connect());
            break;
        case WIFI_EVENT_STA_DISCONNECTED:
            ESP_LOGI(TAG, "Disconnected");
            s_is_connected = false;
            break;
        default:
            break;  
    }
}

// Event handler for ip events
static void ip_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data){

    ip_event_got_ip_t *event = (ip_event_got_ip_t *) event_data;

    s_is_connected = true;

    ESP_LOGI(
        TAG, 
        "IP Address: " IPSTR,
        IP2STR(&event->ip_info.ip));
}