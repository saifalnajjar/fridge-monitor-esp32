#include <Wire.h>
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// أرقام التوصيل
#define DHT_PIN 2
#define DS_PIN 25
#define DOOR_PIN 14
#define GREEN_LED 27
#define RED_LED 26
#define BUZZER 33

DHT dht(DHT_PIN, DHT22);

OneWire oneWire(DS_PIN);
DallasTemperature tempSensor(&oneWire);

Adafruit_SSD1306 screen(128, 64, &Wire, -1);

unsigned long doorStart = 0;
bool doorWasOpen = false;

void setup() {
  Serial.begin(115200);

  pinMode(DOOR_PIN, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Wire.begin(21, 22);
  dht.begin();
  tempSensor.begin();

  screen.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  screen.clearDisplay();
  screen.setTextColor(SSD1306_WHITE);
}

void loop() {
  // قراءة حرارة الثلاجة
  tempSensor.requestTemperatures();
  float fridgeTemp = tempSensor.getTempCByIndex(0);

  // قراءة الحرارة والرطوبة من DHT22
  float roomTemp = dht.readTemperature();
  float humidity = dht.readHumidity();

  // LOW يعني أن الباب مفتوح
  bool doorOpen = (digitalRead(DOOR_PIN) == LOW);

  // حساب مدة فتح الباب
  if (doorOpen && !doorWasOpen) {
    doorStart = millis();
  }

  if (!doorOpen) {
    doorStart = 0;
  }

  doorWasOpen = doorOpen;

  bool tempProblem = fridgeTemp < 2 || fridgeTemp > 8;
  bool doorProblem = doorOpen && (millis() - doorStart >= 30000);
  bool alert = tempProblem || doorProblem;

  // تشغيل اللمبات والجرس
  if (alert) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    tone(BUZZER, 1000);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    noTone(BUZZER);
  }

  // عرض المعلومات على الشاشة
  screen.clearDisplay();
  screen.setTextSize(1);
  screen.setCursor(0, 0);

  if (alert) {
    screen.println("STATUS: ALERT");
  } else {
    screen.println("STATUS: NORMAL");
  }

  screen.setCursor(0, 14);
  screen.print("Fridge: ");
  screen.print(fridgeTemp, 1);
  screen.println(" C");

  screen.setCursor(0, 27);
  screen.print("Room: ");
  screen.print(roomTemp, 1);
  screen.println(" C");

  screen.setCursor(0, 40);
  screen.print("Humidity: ");
  screen.print(humidity, 0);
  screen.println("%");

  screen.setCursor(0, 53);
  screen.print("Door: ");
  screen.println(doorOpen ? "OPEN" : "CLOSED");

  screen.display();

  // طباعة القراءات في Serial Monitor
  Serial.print("Fridge: ");
  Serial.print(fridgeTemp);
  Serial.print(" C | Room: ");
  Serial.print(roomTemp);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.print("% | Door: ");
  Serial.println(doorOpen ? "OPEN" : "CLOSED");

  delay(1000);
}
