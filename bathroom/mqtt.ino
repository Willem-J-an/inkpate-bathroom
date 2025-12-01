#define uS_TO_S_FACTOR 1000000
#define TIME_TO_SLEEP 300

WiFiClient net;
MQTTClient client;

const char* ntpServer = "pool.ntp.org";
const char* tz       = "CET-1CEST,M3.5.0,M10.5.0/3";

void sleep(const int s) {
    esp_sleep_enable_timer_wakeup((uint64_t)s * uS_TO_S_FACTOR);
    Serial.printf("sleep %ds!\n", s);
    esp_deep_sleep_start();
}

void connect() {
  Serial.print("wifi: ");
  int ticker = 0;
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
    ticker +=1;
    if (ticker == 30) {
      drawError("could not connect to wifi!");
      sleep(60);
    }
  }
  Serial.println("OK");
  ticker = 0;

  Serial.print("mqtt: ");
  while (!client.connect(MQTT_USER, MQTT_USER, MQTT_PASSWORD)) {
    Serial.print(".");
    delay(1000);
    if (ticker == 30) {
      drawError("could not connect to mqtt!");
      sleep(60);
    }
  }
  Serial.println("OK");
}

Payload *init_payload_from_bytes(const char *bytes, int length) {
  if (length < 4) return NULL;
  int mode_len = length - 4;

  Payload *p = (Payload *)malloc(sizeof(Payload) + mode_len + 1);
  if (!p) return NULL;

  p->humidity = bytes[0];
  p->temp = bytes[1];
  p->current = bytes[2];
  p->target = bytes[3];
  p->power = ((uint16_t)bytes[5] << 8) | bytes[4];
  memcpy(p->mode, bytes + 6, mode_len);
  p->mode[mode_len] = '\0';
  return p;
}

void updateTime(char* buffer) {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    strftime(buffer, 6, "%H:%M", &timeinfo);
  } else {
    strcpy(buffer, "??:??");
  }
}

bool gotMessage = false;
void messageReceivedAdvanced(MQTTClient *client, char topic[], char bytes[], int length) {
  gotMessage = true;
  Payload *payload = init_payload_from_bytes(bytes, length);
  client->disconnect();
  char time[6];
  updateTime(time);
  drawTable(payload, time);
  free(payload);
  sleep(TIME_TO_SLEEP);
}

void connectListenAndDraw() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  client.begin("192.168.1.211", net);
  client.onMessageAdvanced(messageReceivedAdvanced);
  connect();
  client.subscribe("inkplate/bathroom");
  configTzTime(tz, ntpServer);
  while (!gotMessage) {
    client.loop();
    delay(1000);
  }
}
