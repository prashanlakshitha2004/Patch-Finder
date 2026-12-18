// මයික්‍රොෆෝන් සංවේදක සඳහා ඇනලොග් පින් 5
const int micPins[5] = {A0, A1, A2, A3, A4};

// එක් එක් සංවේදකයට අදාළ LED සඳහා ඩිජිටල් පින් (Pin 2 සිට 6 දක්වා)
const int ledPins[5] = {2, 3, 4, 5, 6};

const int buzzerPin = 8;   

void setup() {
  Serial.begin(9600);
  
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  // LED පින් සියල්ලම Output ලෙස සකස් කර නිවා තැබීම
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  Serial.println("මයික්‍රොෆෝන් 5 සහ LED 5 පද්ධතිය සූදානම්...");
  Serial.println("----------------------------------------");
}

void loop() {
  bool triggerAlert = false;

  // සංවේදක 5 එකින් එක පරීක්ෂා කිරීම
  for (int i = 0; i < 5; i++) {
    int soundValue = analogRead(micPins[i]);

    // Serial Monitor එකේ අගයන් පෙන්වීම
    Serial.print("M");
    Serial.print(i + 1);
    Serial.print(": ");
    if(soundValue < 100) Serial.print(" ");
    if(soundValue < 10) Serial.print(" ");
    Serial.print(soundValue);
    Serial.print(" | ");

    // අදාළ සංවේදකයේ ශබ්දය 500 ත් 600 ත් අතර පවතී නම්
    if (soundValue >= 500 && soundValue <= 600) {
      digitalWrite(ledPins[i], HIGH); // අදාළ LED එක മാത്രം දල්වන්න
      triggerAlert = true;           // Buzzer එක ක්‍රියාත්මක කිරීමට සලකුණු කරන්න
    } else {
      digitalWrite(ledPins[i], LOW);  // පරාසයෙන් ው නම් LED එක නිවන්න
    }
  }

  // ඕනෑම සංවේදකයකින් නියමිත ශබ්දය ලැබී ඇත්නම් Buzzer එක ක්‍රියාත්මක කරන්න
  if (triggerAlert) {
    digitalWrite(buzzerPin, HIGH);
    Serial.println(" -> ALARM ON");
  } else {
    digitalWrite(buzzerPin, LOW);
    Serial.println(" -> Normal");
  }

  delay(30); // ඉක්මන් ප්‍රතිචාරය (Quick Response) සඳහා කුඩා ප්‍රමාදයක්
}