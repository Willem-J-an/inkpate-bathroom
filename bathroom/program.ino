#include <WiFi.h>
#include <MQTTClient.h>
#include "secrets.h"
// #include "driver/rtc_io.h"
#include "payload.h"
#include "Inkplate.h"
#include "time.h"

void setup() {
  Serial.begin(115200);
  Serial.println("starting...");
  connectListenAndDraw();
}

void loop() {}
