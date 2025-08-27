#include <Arduino.h>
#include <DHT.h>
#include <ESP8266WiFi.h>

#define DHTPIN D4        // ESP8266 上的 D4 = GPIO2；按你的接线改
#define DHTTYPE DHT11    // 使用 DHT11

DHT dht(DHTPIN, DHTTYPE);

// 采用非阻塞的定时方式，避免 delay 堵塞其它逻辑
const unsigned long READ_INTERVAL_MS = 10UL * 1000UL;  // 10 秒
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  // 某些板子需等一下串口稳定
  delay(200);

  // 关闭 WiFi（如不需要）以降低功耗与串口干扰
  WiFi.mode(WIFI_OFF);
  WiFi.forceSleepBegin();

  dht.begin();

  Serial.println(F("ESP8266 + DHT11 reader started"));
  Serial.print(F("DHT pin: ")); Serial.println(DHTPIN);
  Serial.print(F("Interval: ")); Serial.print(READ_INTERVAL_MS/1000); Serial.println(F("s"));
}

void readAndPrintDHT() {
  // DHT11 采样速率较低，官方建议 1Hz 以下；我们 10s 一次很安全
  float h = dht.readHumidity();
  float t = dht.readTemperature();      // 摄氏
  // float f = dht.readTemperature(true); // 华氏，若需要可打印

  if (isnan(h) || isnan(t)) {
    Serial.println(F("[DHT] Failed to read from DHT11 (NaN). Will retry next interval."));
    return;
  }

  // 可选：计算热指数（摄氏）
  float hic = dht.computeHeatIndex(t, h, false);

  // 打印
  Serial.print(F("[DHT] T="));
  Serial.print(t, 1);
  Serial.print(F(" °C, H="));
  Serial.print(h, 1);
  Serial.print(F(" %, HI="));
  Serial.print(hic, 1);
  Serial.print(F(" °C  | uptime="));
  Serial.print(millis() / 1000);
  Serial.println(F(" s"));
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead >= READ_INTERVAL_MS) {
    lastRead = now;
    readAndPrintDHT();
  }

  // 轻微休眠，降低空转功耗
  delay(5);
}
