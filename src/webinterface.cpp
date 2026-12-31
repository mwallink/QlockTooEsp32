#include "webinterface.h"
#include <ArduinoOTA.h>
#include <AsyncTCP.h>
#include <ESPmDNS.h>
#include <FS.h>
#include <SPIFFS.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFSEditor.h>
#include "Arduino.h"
#include "ArduinoJson.h"
#include "AsyncJson.h"
#include <cmath>
#include "apps/clock.h"
#include "apps/timer.h"
#include "apps/timerlogic.h"
#include "apps/marquee.h"
#include "apps/marqueefont.h"
#include "transitions/effects.h"
#include "configservice.h"
#include "imagestore.h"
#include "buildinfo.h"

using namespace std;
using namespace qlocktoo;

// Returns the complete body once the last chunk arrived, nullptr while still receiving or after rejecting it.
static const char *collectBody(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
    if (total > ImageStore::MAX_BODY_SIZE) {
        if (index == 0) request->send(413, "application/json", "{ \"status\": \"body too large\" }");
        return nullptr;
    }
    if (index == 0) {
        request->_tempObject = malloc(total + 1);
    }
    char *buffer = (char *)request->_tempObject;
    if (!buffer) return nullptr;
    memcpy(buffer + index, data, len);
    if (index + len < total) return nullptr;
    buffer[total] = 0;
    return buffer;
}

static bool readTimerColor(JsonVariantConst value, HsbColor &color) {
    if (!value.is<JsonObjectConst>()) return false;
    JsonObjectConst object = value.as<JsonObjectConst>();
    JsonVariantConst h = object["h"], s = object["s"], v = object["v"];
    if (!h.is<float>() || !s.is<float>() || !v.is<float>()) return false;
    const float hue = h.as<float>(), saturation = s.as<float>(), brightness = v.as<float>();
    if (!std::isfinite(hue) || !std::isfinite(saturation) || !std::isfinite(brightness) ||
        hue < 0 || hue > 1 || saturation < 0 || saturation > 1 || brightness < 0 || brightness > 1) return false;
    color = HsbColor(hue, saturation, brightness);
    return true;
}

Webinterface::Webinterface(int port) : server(AsyncWebServer(port)) {
    ESP_LOGI(LOG_TAG, "Webinterface started on port: %u", port);
}

void Webinterface::begin() {
    // Host the static Angular application which should be stored in SPIFFS.
    server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.html");

    // API: Get current clock configuration
    server.on("/api/clock", HTTP_GET, [&](AsyncWebServerRequest *request) {
        ESP_LOGI(LOG_TAG, "Current clock config requested");
        auto config = &ConfigService::CONFIG.clockConfig;
        
        DynamicJsonDocument jsonDoc(3072);
        auto colorItIs = jsonDoc.createNestedObject("colorItIs");
        auto colorWords = jsonDoc.createNestedObject("colorWords");
        auto colorHour = jsonDoc.createNestedObject("colorHour");
        auto colorMinutes = jsonDoc.createNestedObject("colorMinutes");
        colorItIs[KEY_HUE] = config->colorItIs.H;
        colorItIs[KEY_SATURATION] = config->colorItIs.S;
        colorItIs[KEY_VALUE] = config->colorItIs.B;
        colorWords[KEY_HUE] = config->colorWords.H;
        colorWords[KEY_SATURATION] = config->colorWords.S;
        colorWords[KEY_VALUE] = config->colorWords.B;
        colorHour[KEY_HUE] = config->colorHour.H;
        colorHour[KEY_SATURATION] = config->colorHour.S;
        colorHour[KEY_VALUE] = config->colorHour.B;
        colorMinutes[KEY_HUE] = ConfigService::MINUTE_COLOR.H;
        colorMinutes[KEY_SATURATION] = ConfigService::MINUTE_COLOR.S;
        colorMinutes[KEY_VALUE] = ConfigService::MINUTE_COLOR.B;
#ifdef BOARD_QLOCKTOO
        jsonDoc["colorMinutesSupported"] = true;
#else
        jsonDoc["colorMinutesSupported"] = false;
#endif
        ConfigService::effectsToJson(jsonDoc.createNestedObject("effects"));
        ConfigService::ambientToJson(jsonDoc.createNestedObject("ambient"));
        ConfigService::optionsToJson(jsonDoc.createNestedObject("options"));

        String response;
        serializeJsonPretty(jsonDoc, response);
        request->send(200, "application/json", response);
    });

    // API: Get current network configuration
    server.on("/api/network", HTTP_GET, [&](AsyncWebServerRequest *request) {
        ESP_LOGI(LOG_TAG, "Current network config requested");
        auto config = &ConfigService::CONFIG.networkConfig;
        
        StaticJsonDocument<256> jsonDoc;
        jsonDoc[KEY_HOSTNAME] = config->hostname;
        jsonDoc[KEY_SSID] = config->ssid;
        jsonDoc[KEY_WIFI_CONNECTED] = ConfigService::connectedToWifi;
        
        String response;
        serializeJsonPretty(jsonDoc, response);
        request->send(200, "application/json", response);
    });

    server.on("/api/status", HTTP_GET, [&](AsyncWebServerRequest *request) {
        ESP_LOGI(LOG_TAG, "Current status requested");
        auto config = &ConfigService::CONFIG.networkConfig;
        
        // TODO: move network status here
        StaticJsonDocument<256> jsonDoc;
        jsonDoc[KEY_VERSION] = BuildInfo::version;

        String response;
        serializeJsonPretty(jsonDoc, response);
        request->send(200, "application/json", response);
    });

    // Partial updates: keys missing from the body leave the stored value untouched.
    server.on("/api/clock", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        const char *body = collectBody(request, data, len, index, total);
        if (!body) return;
        DynamicJsonDocument jsonDoc(3072);
        if (DeserializationError::Ok == deserializeJson(jsonDoc, body)) {
            ESP_LOGI(LOG_TAG, "Updating clock config");
            auto config = &ConfigService::CONFIG.clockConfig;
            auto readColor = [&](const char *key, HsbColor &target) {
                JsonObjectConst color = jsonDoc[key];
                if (color.isNull()) return;
                target = HsbColor(color[KEY_HUE] | 0.0f, color[KEY_SATURATION] | 0.0f, color[KEY_VALUE] | 0.0f);
            };
            readColor("colorItIs", config->colorItIs);
            readColor("colorWords", config->colorWords);
            readColor("colorHour", config->colorHour);
            readColor("colorMinutes", ConfigService::MINUTE_COLOR);

            JsonObjectConst effects = jsonDoc["effects"];
            if (!effects.isNull()) {
                ConfigService::effectsFromJson(effects);
            }

            JsonObjectConst ambient = jsonDoc["ambient"];
            if (!ambient.isNull()) {
                ConfigService::ambientFromJson(ambient);
            }

            JsonObjectConst options = jsonDoc["options"];
            if (!options.isNull()) {
                ConfigService::optionsFromJson(options);
            }

            // TODO: Only save when there's a difference with the already stored 
            ConfigService::saveEventually();
        }
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/network", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        StaticJsonDocument<256> jsonDoc;
        if (DeserializationError::Ok == deserializeJson(jsonDoc, (const char *)data)) {
            ESP_LOGI(LOG_TAG, "Updating network config");
            NetworkConfig networkConfig;
            strlcpy(networkConfig.hostname, jsonDoc[KEY_HOSTNAME] | "", sizeof(networkConfig.hostname));
            strlcpy(networkConfig.ssid, jsonDoc[KEY_SSID] | "", sizeof(networkConfig.ssid));
            strlcpy(networkConfig.password, jsonDoc[KEY_PASSWORD] | "", sizeof(networkConfig.password));
            xQueueSend(xWifiConfigChangedQueue, &networkConfig, 0);
        }
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/image", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        const char *body = collectBody(request, data, len, index, total);
        if (!body) return;
        StaticJsonDocument<128> jsonDoc;
        if (DeserializationError::Ok != deserializeJson(jsonDoc, body)) {
            request->send(400, "application/json", "{ \"status\": \"invalid json\" }");
            return;
        }
        String image = jsonDoc["image"] | "";
        String id = jsonDoc["id"] | "";
        Mode newMode;
        if (!id.isEmpty()) {
            if (!ImageStore::exists(id)) {
                request->send(404, "application/json", "{ \"status\": \"image does not exist\" }");
                return;
            }
            ImageStore::select(id);
            newMode = Mode::Image;
        } else if (image.equals("error")) {
            newMode = Mode::Error;
        } else if (image.equals("wifi")) {
            newMode = Mode::WifiConnecting;
        } else {
            request->send(400, "application/json", "{ \"status\": \"specify id or image\" }");
            return;
        }
        ESP_LOGI(LOG_TAG, "Mode set to show image");
        xQueueOverwrite(xChangeAppQueue, &newMode);
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/images", HTTP_GET, [](AsyncWebServerRequest *request) {
        AsyncResponseStream *response = request->beginResponseStream("application/json");
        ImageStore::writeAll(*response);
        request->send(response);
    });

    server.on("/api/images", HTTP_PUT, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        const char *body = collectBody(request, data, len, index, total);
        if (!body) return;
        String id = request->hasParam("id") ? request->getParam("id")->value() : "";
        if (!ImageStore::save(id, body)) {
            request->send(400, "application/json", "{ \"status\": \"invalid image or storage full\" }");
            return;
        }
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/images", HTTP_DELETE, [](AsyncWebServerRequest *request) {
        String id = request->hasParam("id") ? request->getParam("id")->value() : "";
        if (ConfigService::EFFECTS.usesImage(id.c_str())) {
            request->send(409, "application/json", "{ \"status\": \"image in use by transition\" }");
            return;
        }
        if (!ImageStore::remove(id)) {
            request->send(404, "application/json", "{ \"status\": \"image does not exist\" }");
            return;
        }
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/transition", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        StaticJsonDocument<64> jsonDoc;
        if (DeserializationError::Ok != deserializeJson(jsonDoc, data, len)) {
            request->send(400, "application/json", "{ \"status\": \"invalid json\" }");
            return;
        }
        int effect = effectIndex(jsonDoc["effect"] | "");
        if (effect < 0) {
            request->send(400, "application/json", "{ \"status\": \"unknown effect\" }");
            return;
        }
        Clock::simulateTransition(effect);
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/timer", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        const char *body = collectBody(request, data, len, index, total);
        if (!body) return;
        StaticJsonDocument<512> jsonDoc;
        if (DeserializationError::Ok != deserializeJson(jsonDoc, body)) {
            request->send(400, "application/json", "{ \"status\": \"invalid json\" }");
            return;
        }
        JsonVariantConst secondsValue = jsonDoc["seconds"];
        if (!secondsValue.is<int>() || !timerlogic::validDuration(secondsValue.as<int>())) {
            request->send(400, "application/json", "{ \"status\": \"invalid duration\" }");
            return;
        }
        HsbColor minuteColor = ConfigService::MINUTE_COLOR;
        HsbColor secondColor = ConfigService::CONFIG.clockConfig.colorWords;
        if ((jsonDoc.containsKey("minuteColor") && !readTimerColor(jsonDoc["minuteColor"], minuteColor)) ||
            (jsonDoc.containsKey("secondColor") && !readTimerColor(jsonDoc["secondColor"], secondColor))) {
            request->send(400, "application/json", "{ \"status\": \"invalid color\" }");
            return;
        }
        Timer::configure(secondsValue.as<int>(), minuteColor, secondColor);
        Mode newMode = Mode::Timer;
        xQueueOverwrite(xChangeAppQueue, &newMode);
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/marquee", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        const char *body = collectBody(request, data, len, index, total);
        if (!body) return;
        StaticJsonDocument<256> jsonDoc;
        if (DeserializationError::Ok != deserializeJson(jsonDoc, body)) {
            request->send(400, "application/json", "{ \"status\": \"invalid json\" }");
            return;
        }
        std::string text;
        if (!marqueefont::normalize(jsonDoc["text"] | "", text)) {
            request->send(400, "application/json", "{ \"status\": \"invalid text\" }");
            return;
        }
        JsonObjectConst color = jsonDoc["color"];
        HsbColor hsb(color[KEY_HUE] | 0.0f, color[KEY_SATURATION] | 1.0f, color[KEY_VALUE] | 0.5f);
        String speed = jsonDoc["speed"] | "slow";

        if (speed == "medium") {
            Marquee::configure(text, hsb, Marquee::MEDIUM_STEP_MS);
        }
        else if (speed == "fast") {
            Marquee::configure(text, hsb, Marquee::FAST_STEP_MS);
        }
        else if (speed == "veryfast") {
            Marquee::configure(text, hsb, Marquee::VERYFAST_STEP_MS);
        }
        else {
            // Default: slow
            Marquee::configure(text, hsb, Marquee::SLOW_STEP_MS);
        }

        ESP_LOGI(LOG_TAG, "Marquee: %s", text.c_str());
        Mode newMode = Mode::Marquee;
        xQueueOverwrite(xChangeAppQueue, &newMode);
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/mode", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        StaticJsonDocument<64> jsonDoc;
        if (DeserializationError::Ok != deserializeJson(jsonDoc, (const char *)data, len)) {
            request->send(400, "application/json", "{ \"status\": \"invalid json\" }");
            return;
        }
        String mode = jsonDoc["mode"] | "";
        Mode newMode;
        if (mode.equals("clock")) {
            newMode = Mode::Clock;
        } else if (mode.equals("swirl")) {
            newMode = Mode::Swirl;
        } else if (mode.equals("matrix")) {
            newMode = Mode::MatrixRain;
        } else if (mode.equals("fireworks")) {
            newMode = Mode::Fireworks;
        } else if (mode.equals("plasma")) {
            newMode = Mode::Plasma;
        } else if (mode.equals("pong")) {
            newMode = Mode::Pong;
        } else if (mode.equals("snake")) {
            newMode = Mode::Snake;
        } else if (mode.equals("ledtest")) {
            newMode = Mode::Ledtest;
        } else if (mode.equals("countdown")) {
            newMode = Mode::Countdown;
        } else {
            request->send(400, "application/json", "{ \"status\": \"unknown mode\" }");
            return;
        }
        ESP_LOGI(LOG_TAG, "Mode set to %s", modeToString(newMode));
        xQueueOverwrite(xChangeAppQueue, &newMode);
        request->send(200, "application/json", "{ \"status\": \"success\" }");
    });

    server.on("/api/reboot", HTTP_POST, [](AsyncWebServerRequest *request) {}, nullptr, [&](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        ESP_LOGI(LOG_TAG, "Rebooting");        
        request->send(200, "application/json", "{ \"status\": \"success\" }");
        delay(1000);
        ESP.restart();
    });

    server.onNotFound([&](AsyncWebServerRequest *request) {
        ESP_LOGI(LOG_TAG, "Not found: %s %s", request->url().c_str(), request->methodToString());
        request->send(404, "text/plain", "Not found");
    });

    server.begin();
}