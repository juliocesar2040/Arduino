/*
porta A4 - SDA
porta A5 - SDC
ENDERECO: 0x27
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//instanciando o objeto
LiquidCrystal_I2C lcd(0x27,16,2); //endereco, linha e coluna

void setup() {
  lcd.init();       //iniciar comunicação com display
  lcd.backlight();  //liga a iluminação (obrigatório) 
  //lcd.clear();      //lmpa o display
}

void loop() {
  //setCursor(coluna, linha);
  lcd.clear();
  lcd.setCursor(0, 0);  //cursor para o inicio de tudo
  lcd.print("   Ola, Mundo!  "); // espaços limpam sobra
  delay(2000);          //espere 2 segundos...
  lcd.setCursor(0,1);   //cursor para a linha de baixo
  lcd.print("Eu sou o Arduino");
  delay(3000);
  lcd.clear();
}
/*
  AUTOR: Julio César Lima Senciati
  GIT: https://github.com/juliocesar2040/Arduino.git
  DATA: 05/05/2026
  EMAIL: julioaprendiz391@outlook.com
*/
