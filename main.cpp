#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// 1. تعريف المنافذ (الأسلاك)
#define SS_PIN 10
#define RST_PIN 9
#define BUZZER_PIN 8
#define SERVO_PIN 6

MFRC522 rfid(SS_PIN, RST_PIN);
Servo lockServo;


byte myCardUID[] = {0x33, 0x71, 0xFF, 0x00}; 

void setup() {
  Serial.begin(9600);
  SPI.begin();           // تشغيل بروتوكول الاتصال
  rfid.PCD_Init();      // تشغيل القارئ
  
  lockServo.attach(SERVO_PIN);
  lockServo.write(0);    // وضعية الإغلاق (الزاوية 0)
  
  pinMode(BUZZER_PIN, OUTPUT);
  
  Serial.println("--- النظام جاهز.. قرب بطاقتك ---");
}

void loop() {
  // التأكد من وجود بطاقة
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  // طباعة رقم البطاقة في الـ Serial Monitor (عشان تعرفين الكود لو نسيتيه)
  Serial.print("Card UID:");
  bool isMaster = true;
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(rfid.uid.uidByte[i], HEX);
    
    // مقارنة البطاقة الحالية بالبطاقة المسجلة
    if (rfid.uid.uidByte[i] != myCardUID[i]) {
      isMaster = false;
    }
  }
  Serial.println();

  // 2. تنفيذ الأوامر بناءً على النتيجة
  if (isMaster) {
    Serial.println(">> تم القبول: فتح القفل");
    
    // نغمة نجاح (نغمتين سريعة)
    tone(BUZZER_PIN, 2000); delay(100); noTone(BUZZER_PIN);
    delay(50);
    tone(BUZZER_PIN, 2500); delay(100); noTone(BUZZER_PIN);

    lockServo.write(90); // فتح القفل
    delay(3000);         // انتظر 3 ثواني
    lockServo.write(0);  // إغلاق تلقائي
  } 
  else {
    Serial.println(">> مرفوض: بطاقة غير مسجلة");
    
    // نغمة خطأ (صوت طويل ومنخفض)
    tone(BUZZER_PIN, 300); delay(500); noTone(BUZZER_PIN);
  }

  // إيقاف القراءة مؤقتاً لتجنب التكرار
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}