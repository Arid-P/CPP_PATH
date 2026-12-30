// EM-01 Wokwi Project: https://wokwi.com/projects/484870765921809409
// Circuit: Arduino Uno Pin 8 -> 220 Ohm resistor -> LED Anode (+), Cathode (-) -> GND

void setup() {
  // put your setup code here, to run once:
  pinMode(8, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  delay(500);
  digitalWrite(8, HIGH);

  delay(500);
  digitalWrite(8, LOW);
}
