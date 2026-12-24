#define BLYNK_TEMPLATE_ID   "TMPL3wJpvHn-L"
#define BLYNK_TEMPLATE_NAME "Gas Detection System"
#define BLYNK_AUTH_TOKEN    "TOKEN"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "WIFI NAME";
char pass[] = "WIFI PASSWORD";

#define GAS_PIN A0
#define LED_PIN 5
#define BUZZER_PIN 4

int gasThreshold = 150;
bool previousAlert = false;

BlynkTimer timer;
unsigned long lastWiFiCheck = 0;
unsigned long lastBlynkAttempt = 0;

BLYNK_WRITE(V2) {
  gasThreshold = param.asInt();
}

BLYNK_CONNECTED() {
  Serial.println("Blynk connected!");
  Blynk.syncVirtual(V2);
}

void checkGas() {
  int gasValue = analogRead(GAS_PIN);
  bool alert = (gasValue >= gasThreshold);

  // Local LED and buzzer
  digitalWrite(LED_PIN, alert ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, alert ? HIGH : LOW);

  Serial.print("Gas: ");
  Serial.print(gasValue);
  Serial.print(" | Status: ");
  Serial.println(alert ? "DANGER" : "SAFE");

  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, gasValue);
    Blynk.virtualWrite(V1, alert ? 255 : 0);

    // Send notification only when alert first activates
    if (alert && !previousAlert) {
      Blynk.logEvent(
        "gas_alert",
        "WARNING: Gas level exceeded the set threshold!"
      );
      Serial.println("Gas alert event sent to Blynk.");
    }
  }

  previousAlert = alert;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, pass);

  Blynk.config(BLYNK_AUTH_TOKEN);

  timer.setInterval(1000L, checkGas);

  Serial.println("Gas Detection System Starting...");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWiFiCheck >= 10000UL) {
      lastWiFiCheck = millis();
      Serial.println("Reconnecting to WiFi...");
      WiFi.reconnect();
    }
  } else if (!Blynk.connected()) {
    if (millis() - lastBlynkAttempt >= 5000UL) {
      lastBlynkAttempt = millis();
      Blynk.connect(1000);
    }
  }

  if (Blynk.connected()) {
    Blynk.run();
  }

  timer.run();
}
