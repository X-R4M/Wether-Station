#include <DHT.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 2
#define DHTTYPE DHT22
#define LED_RED 8
#define LED_GREEN 7
const float TEMP_LIMIT = 30.0;

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  Serial.println("time_s,temp_c,hum_pct");
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  lcd.clear();
  if (isnan(t) || isnan(h)) {              // датчик неисправен
    lcd.print("Sensor error!");
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, !digitalRead(LED_RED));  // мигание
  } else {
    lcd.setCursor(0, 0);
    lcd.print("T: "); lcd.print(t, 1); lcd.print(" C");
    lcd.setCursor(0, 1);
    lcd.print("H: "); lcd.print(h, 1); lcd.print(" %");

    bool alarm = t > TEMP_LIMIT;
    digitalWrite(LED_RED, alarm);
    digitalWrite(LED_GREEN, !alarm);

    Serial.print(millis() / 1000); Serial.print(",");
    Serial.print(t); Serial.print(",");
    Serial.println(h);
  }
  delay(2000);
}
