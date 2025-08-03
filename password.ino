#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo motor;
const byte Rows = 4;
const byte Cols = 4;
char keypressed;

char keys[Rows][Cols] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

byte rowPins[Rows] = { 3, 2, 1, 0 };
byte colPins[Cols] = { 7, 6, 5, 4 };

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, Rows, Cols);

String password = "0000";
String input = "";
int buzzerPin = 11;


void setup() {
  pinMode(buzzerPin,OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.print(password);

  motor.attach(10);
  motor.write(0);

  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
     tone(buzzerPin, 1000, 100);  // يصدر صوت عند كل ضغط زر (تردد 1000Hz لمدة 100 مللي ثانية)
    if (key == '#') {
      if (input == password) {
        lcd.clear();
        lcd.print("Access OK");
        motor.write(90);
        delay(3000);
        motor.write(0);
        lcd.clear();
        lcd.print("Enter Password:");

      } else {
        lcd.clear();
        lcd.print("Wrong Password");
        tone(buzzerPin, 1000, 600); // صوت خطأ مختلف
        delay(2000);
        lcd.clear();
        lcd.print("Enter Password");
      }
      input = "";
    } else if (key == '*') {
      // حذف الإدخال
      input = "";
      lcd.clear();
      lcd.print("Enter Password:");
    } else {
      // إضافة الرقم المدخل
      input += key;
      lcd.setCursor(0, 1);
      lcd.print(input);
    }
  }
}