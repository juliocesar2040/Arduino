//CONFIGURACAO DO DISPLAY
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <SPI.h>

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

Adafruit_ILI9341 lcd(TFT_CS, TFT_DC, TFT_RST);

//CONFIGURACAO E ACAO DOS BOTOES
#define bEnter 32
#define bCursor 33

bool enterAnterior = HIGH;
bool cursorAnterior = HIGH;
int opcao;


//outras funcoes(protitipos)
void atualizarTamagotchi(); //criado - IMPORTANTE
void desenharTela(); //criado - temporario
void lerBotoes(); //criado - IMPORTANTE
void limparTela();


CRIACAO DO TAMAGOSHI
struct{
    int alimentado;
    int limpo;
    int feliz;

    void alimentar(){
        alimentado += 20;
        if(alimentado > 100) alimentado = 100;
        limparTela();
        lcd.println("Obrigado pela comida! :)");
        delay(2000);
        limparTela();
    }

    void limpar(){
        limpo += 20;
        if(limpo > 100) limpo = 100;
        limparTela();
        lcd.println("Obrigado! adoro tomar banho! :)");
        delay(2000);
        limparTela();        
    }

    void brincar(){
        feliz += 20;
        if(feliz > 100) feliz = 100;
        limparTela();
        lcd.println("Ebaa! amo brincar com voce! :)");
        delay(2000);
        limparTela();  
    }

    void morrer(){
        limparTela();
        lcd.println("Vc foi irresponsável!\ncuide melhor do seu \nbichinho!\n\nreinicie para um novo\ncomeço");
        while(true){}
    }
} Tamagoshi;


void mudaCursor(){
    opcao++;
    if(opcao > 3) opcao = 0;
    limparTela();
}

void enter(){
    if(opcao == 1){
        Tamagoshi.alimentar();
    }else if(opcao == 2){
        Tamagoshi.limpar();
    }else if(opcao == 3){
        Tamagoshi.brincar();
    }
    limparTela();
}

unsigned long ultimoUpdate = 0;
const unsigned long intervalo = 8000; //intervalo de 8 seg

void setup() {
    opcao = 0;
    randomSeed(esp_random());
    pinMode(bEnter, INPUT_PULLUP);
    pinMode(bCursor, INPUT_PULLUP);

    //configuracao inicial do display
    lcd.begin();
    lcd.setRotation(1);
    lcd.fillScreen(ILI9341_WHITE);
    lcd.setTextColor(ILI9341_BLACK);
    lcd.setTextSize(2);
    lcd.setCursor(0, 0);

    //configuracao inicial do tamagoshi
    Tamagoshi.alimentado = 100;
    Tamagoshi.limpo = 100;
    Tamagoshi.feliz = 100;
}

void loop() {
    lerBotoes();
    
    //atualiza o tamagoshi de tempos em tempos...
    if(millis() - ultimoUpdate >= intervalo){
        ultimoUpdate = millis();
        atualizarTamagotchi();
        limparTela();
    }

    desenharTela();
}

//criacao das outras funcoes
void atualizarTamagotchi(){
    int carac = random(1, 4);
    switch(carac){
        case 1: //alimentado
            Tamagoshi.alimentado -= random(1, 10);
            if(Tamagoshi.alimentado < 0) Tamagoshi.alimentado = 0;
            break;
        case 2: //limpo
            Tamagoshi.limpo -= random(1, 10);
            if(Tamagoshi.limpo < 0) Tamagoshi.limpo = 0;
            break;
        case 3: //feliz
            Tamagoshi.feliz -= random(1, 10);
            if(Tamagoshi.feliz < 0) Tamagoshi.feliz = 0;
            break;
        default:
            break;
    }
}

void lerBotoes(){
    bool enterAtual = digitalRead(bEnter);
    bool cursorAtual = digitalRead(bCursor);

    if(enterAnterior == HIGH && enterAtual == LOW){
        enter();
    }
    if(cursorAnterior == HIGH && cursorAtual == LOW){
        mudaCursor();
    }
    enterAnterior = enterAtual;
    cursorAnterior = cursorAtual;
}

void desenharTela(){
    lcd.setCursor(0, 0);
    lcd.print("Fome: ");
    lcd.println(Tamagoshi.alimentado);
    lcd.print("Limpo: ");
    lcd.println(Tamagoshi.limpo);
    lcd.print("Feliz: ");
    lcd.println(Tamagoshi.feliz);

    lcd.println("\n");
    lcd.println("(1) para alimentar");
    lcd.println("(2) para dar banho");
    lcd.println("(3) para brincar");
    lcd.println("(0) Não fazer nada");

    lcd.println("");
    
    //MENSAGENS DE AVISO
    if(Tamagoshi.alimentado <= 30){
        lcd.println("Estou com fome!");
    }
    if(Tamagoshi.limpo <= 30){
        lcd.println("Estou muito sujo!");
    }
    if(Tamagoshi.feliz <= 30){
        lcd.println("Estou muito triste!");
    }
    if((Tamagoshi.alimentado == 0) || (Tamagoshi.limpo == 0) || (Tamagoshi.feliz == 0)){
        Tamagoshi.morrer();
    }

    lcd.setCursor(0, lcd.height() - 8 * 2);
    lcd.print("Escolha: ");
    switch(opcao){
        case 0:
            lcd.print("Nada");
            break;
        case 1:
            lcd.print("Alimentar");
            break;
        case 2:
            lcd.print("Dar banho");
            break;
        case 3:
            lcd.print("Brincar");
            break;
    }
}

void limparTela(){
  lcd.fillScreen(ILI9341_WHITE);
  lcd.setTextColor(ILI9341_BLACK);
  lcd.setTextSize(2);
  lcd.setCursor(0, 0);
}
