#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <SPI.h>
#include <MFRC522.h>
#define SS_PIN     5
#define RST_PIN    22
#define SERVO_PIN  21
#define IR_PIN     34
#define BUTTON_PIN 4
#define BUZZER_PIN 15
#define SDA_PIN    16
#define SCL_PIN    17
gateServo.attach(SERVO_PIN);
Wire.begin(SDA_PIN, SCL_PIN);
lcd.begin(16, 2);
setup_wifi();
client.setServer(mqtt_server, 1883);
bool isAuthorized(String uid) {
String allowedUIDs[] = {"31f8a57b", "26869b94400", "27ba0b984400"};
for (int i = 0; i < sizeof(allowedUIDs)/sizeof(allowedUIDs[0]); i++) {
if (uid == allowedUIDs[i]) {
return true; }}
return false; }
void bukaPalang() {
  gateServo.write(90);  // posisi buka
  lcd.clear();
  lcd.print("Akses Diterima"); }
void tutupPalang() {
  gateServo.write(0);   // posisi tutup
  lcd.clear();
  lcd.print("Palang Ditutup"); }
client.publish("/uid", uid.c_str());
client.publish("/akses", "Akses Diterima");
let count = context.get('count') || 0;

if (msg.payload === "Akses Diterima") {
    count++;
    if (count > 4) {
        count = 4;
    }
    context.set('count', count);
    msg.payload = count;
    return msg;
} else {
    return null;
}
let now = new Date();
msg.payload = now.toLocaleString();
return msg;
