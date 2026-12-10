#include "wled.h"

class RaceWebhookUsermod : public Usermod {
  private:
    bool endpointsRegistered = false;

  public:
    void setup() override {}

    void loop() override {}

    void connected() override {
      if (!endpointsRegistered) {

        server.on("/Lap", HTTP_POST, [](AsyncWebServerRequest *request) {
          applyPreset(1);
          request->send(200, "text/plain", "OK: Preset 1 (Lap)");
        });

        server.on("/RaceStart", HTTP_POST, [](AsyncWebServerRequest *request) {
          applyPreset(2);
          request->send(200, "text/plain", "OK: Preset 2 (RaceStart)");
        });

        server.on("/RaceStop", HTTP_POST, [](AsyncWebServerRequest *request) {
          applyPreset(3);
          request->send(200, "text/plain", "OK: Preset 3 (RaceStop)");
        });

        server.on("/GhostLap", HTTP_POST, [](AsyncWebServerRequest *request) {
          applyPreset(4);
          request->send(200, "text/plain", "OK: Preset 4 (GhostLap)");
        });

        server.on("/off", HTTP_POST, [](AsyncWebServerRequest *request) {
          applyPreset(5);
          request->send(200, "text/plain", "OK: Preset 5 (off)");
        });

        server.on("/flash", HTTP_POST, [](AsyncWebServerRequest *request) {
          applyPreset(6);
          request->send(200, "text/plain", "OK: Preset 6 (flash)");
        });

        endpointsRegistered = true;
      }
    }

    uint16_t getId() override {
      return USERMOD_ID_UNSPECIFIED;
    }
};

static RaceWebhookUsermod raceWebhookUsermod;
REGISTER_USERMOD(raceWebhookUsermod);
