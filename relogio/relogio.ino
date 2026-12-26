/*marrom = QA = e = 1
laranja = QB = d = 1
amarelo = QC = c = 1
branco = QD = dp = 1
verde = QE = g = 1
azul = QF = f = 1
roxo = QG = a = 1
cinza = QH = b = 1

datapin_QH = 9 = verde = datapin do 165
load_SHLD = 10 = roxo = SHLD do 165
SER = 13 = amarelo = datapin do 595
RCLK = 12 = laranja = latchpin  do 595
SRCLK = 11 = verde = clockPin 595 e do 165
*/

char teclado[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

#define datapin_QH  9
#define load_SHLD  10
# define datapin 13
# define latchpin 12
# define clockpin 11

const byte digitos[10] = {
  0b11100111, // 0 (a, b, c, d, e, f ligados)
  0b10000100, // 1 (b, c ligados)
  0b11010011, // 2 (a, b, g, e, d ligados)
  0b11010110, // 3 (a, b, g, c, d ligados)
  0b10110100, // 4 (f, g, b, c ligados)
  0b01110110, // 5 (a, f, g, c, d ligados)
  0b01110111, // 6 (a, f, g, e, d, c ligados)
  0b11000100, // 7 (a, b, c ligados)
  0b11110111, // 8 (todos acesos exceto dp)
  0b11110110  // 9 (a, b, c, d, f, g ligados)
};

byte dadosentradas = 0b00000000;
byte saidas = 0b11111111;

unsigned long intervalo = 0;
byte displayleds1 = 0b00000000;
byte displayleds2 = 0b00000000;
byte displayleds3 = 0b00000000;
byte displayleds4 = 0b00000000;
byte displayleds5 = 0b00000000;
byte displayleds6 = 0b00000000;
int y = 0;
int z = 0;
int c = 0;
int v = 0;
int b = 0;
int n = 1;
void updateShiftRegister();

int relogsim = 0;

void setup() {
  // put your setup code here, to run once:
pinMode(load_SHLD, OUTPUT);
pinMode(datapin_QH, INPUT);
pinMode(datapin, OUTPUT);
pinMode(latchpin, OUTPUT);
pinMode(clockpin, OUTPUT);

displayleds1 = digitos[y];
displayleds2 = digitos[z];
displayleds3 = digitos[c] | 0b00001000; // Ponto no minuto
displayleds4 = digitos[v];
displayleds5 = digitos[b] | 0b00001000; // Ponto no minuto
displayleds6 = digitos[n];
updateShiftRegister();
}

void loop() {
  // put your main code here, to run repeatedly:
if (millis() - intervalo >= 1000){

for(int linhas = 0; linhas < 4; linhas++){
byte saidas = 0b11111111;
bitWrite(saidas, linhas, LOW);

updateShiftRegister();
  digitalWrite(load_SHLD, LOW);
  digitalWrite(load_SHLD, HIGH);


  for(int a = 7; a >= 0; a--){
  bitWrite(dadosentradas, a, digitalRead(datapin_QH));
  digitalWrite(clockpin, HIGH);
  digitalWrite(clockpin, LOW);
  }

  for(int colunas = 0; colunas < 4; colunas++){
  if(bitRead(dadosentradas, colunas) == LOW){
  Serial.println(teclado[linhas][colunas]);
  if(linhas == 3 && colunas == 3){
  relogsim = 1;

  }
  if(linhas == 0 && colunas == 0){
  relogsim = 0;

  }

  }
  }

}

if (relogsim == 0){

displayleds1 = digitos[y];
displayleds2 = digitos[z];
displayleds3 = digitos[c] | 0b00001000;
displayleds4 = digitos[v];
displayleds5 = digitos[b] | 0b00001000;
displayleds6 = digitos[n];
updateShiftRegister();
y++;
intervalo = millis();
}
if (y >= 10){
y = 0;
z++;
}
if (z >= 6){
c++;
z = 0;
}
if(c >= 10){
  v++;
  c = 0;
  }
  if(v >= 6){
  b++;
  v = 0;  
  }
  if(b >= 10){
    b = 0;
    n++;
  }
if(b >= 4 && n >= 2){
  b =0;
  n = 0;
}
}
}






void updateShiftRegister() {
  digitalWrite(latchpin, LOW);
  shiftOut(datapin, clockpin, MSBFIRST, saidas);
  shiftOut(datapin, clockpin, MSBFIRST, displayleds6);
  shiftOut(datapin, clockpin, MSBFIRST, displayleds5);
  shiftOut(datapin, clockpin, MSBFIRST, displayleds4);
  shiftOut(datapin, clockpin, MSBFIRST, displayleds3);
  shiftOut(datapin, clockpin, MSBFIRST, displayleds2);
  shiftOut(datapin, clockpin, MSBFIRST, displayleds1);
  digitalWrite(latchpin, HIGH);
}