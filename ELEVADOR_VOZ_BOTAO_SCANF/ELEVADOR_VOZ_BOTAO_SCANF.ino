#include <Servo.h>  //Include the Servo Library
#include <PushButton.h>
#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"

int dir=0, menu=1, opc=0;
char c='\0';
String words;       
Servo servo1;   

#define ligado HIGH

#define pinBotaoT 2 
#define pinBotao1 3
#define pinBotao2 4
#define pinBotao3 5

PushButton botaoT(pinBotaoT);
PushButton botao1(pinBotao1);
PushButton botao2(pinBotao2);
PushButton botao3(pinBotao3);

#define sensor_mag_Pin1 6    
#define sensor_mag_Pin2 7
#define sensor_mag_Pin3 8
#define sensor_mag_Pin4 9

int sensor_mag_estado1;     
int sensor_mag_estado2;     
int sensor_mag_estado3;     
int sensor_mag_estado4;

int andar_chamado= 0;
int andar_atual;
int sentido;
int botao= 0;

#define VozBotaoT   (0) //voz gravada no 0
#define VozBotao1   (1) //voz gravada no 1
#define VozBotao2   (2) //voz gravada no 2
#define VozBotao3   (3) //voz gravada no 3

VR myVR(10,11);    // Original: 2:RX 3:TX, you can choose your favourite pins.  Modificado: 10:RX 11:TX, you can choose your favourite pins. 
//Na hora de monta encaixe o RX->11 e TX->10

uint8_t records[7]; // save record
uint8_t buf[64];

void printSignature(uint8_t *buf, int len){
    int i;
    for(i=0; i<len; i++){
        if(buf[i]>0x19 && buf[i]<0x7F){
            Serial.write(buf[i]);
        }
        
        else{
            Serial.print("[");
            Serial.print(buf[i], HEX);
            Serial.print("]");
        }
    }
}

void printVR(uint8_t *buf){
    Serial.println("VR Index\tGroup\tRecordNum\tSignature");    
    
    Serial.print(buf[2], DEC);
    Serial.print("\t\t");   

    if(buf[0] == 0xFF){
        Serial.print("NONE");
    }

    else if(buf[0]&0x80){
        Serial.print("UG ");
        Serial.print(buf[0]&(~0x80), DEC);
    }

    else{
        Serial.print("SG ");
        Serial.print(buf[0], DEC);
    }

        Serial.print("\t"); 
        Serial.print(buf[1], DEC);
        Serial.print("\t\t");

    if(buf[3]>0){
        printSignature(buf+4, buf[3]);
    }

    else{
        Serial.print("NONE");
    }
    Serial.println("\r\n");
}

void setup() {

    myVR.begin(9600);

    Serial.begin(115200);
    Serial.println("V3 sendo usado junto com o Elevador");

    if(myVR.clear() == 0){
        Serial.println("Recognizer cleared.");
    }

    else{
        Serial.println("Not find VoiceRecognitionModule.");
        Serial.println("Please check connection and restart Arduino.");
        while(1);
    }

    if(myVR.load((uint8_t)VozBotaoT) >= 0){
        Serial.println("BotaoT pressionado");
    }

    if(myVR.load((uint8_t)VozBotao1) >= 0){
        Serial.println("Botao1 pressionado");
    }   
    if(myVR.load((uint8_t)VozBotao2) >= 0){
        Serial.println("Botao2 pressionado");
    }   
    if(myVR.load((uint8_t)VozBotao3) >= 0){
        Serial.println("Botao3 pressionado");
    }
  
    Serial.println("Elevador por Voz");

    servo1.attach(12);
    servo1.write(90);  
     
    pinMode(sensor_mag_Pin1, INPUT);
    pinMode(sensor_mag_Pin2, INPUT);
    pinMode(sensor_mag_Pin3, INPUT);
    pinMode(sensor_mag_Pin4, INPUT);
}

void loop() {

    botaoT.button_loop();
    botao1.button_loop();
    botao2.button_loop();
    botao3.button_loop();

    int ret;
    ret = myVR.recognize(buf, 50);
    
    if(ret>0){
        switch(buf[1]){ 
            case VozBotaoT: // andar 1
                botao= 6;
                andar_chamado = 1;
                break;

            case VozBotao1: // andar 2
                botao= 7;
                andar_chamado = 2;
                break;

            case VozBotao2: // andar 3
                botao= 8;
                andar_chamado= 3;
                break;

            case VozBotao3: // andar 4
                botao= 9;
                andar_chamado = 4;
                break;

            default:
              Serial.println("Comando nao reconhecido");
              break;
        }
        /** voice recognized */
        printVR(buf);
    }

    if (botaoT.pressed()) {
        botao= 6;
        andar_chamado = 1;
    }
    
    if (botao1.pressed()) {
        botao= 7;
        andar_chamado = 2;
    }
    
    if (botao2.pressed()) {
       botao= 8;
       andar_chamado= 3;
    }
    
    if (botao3.pressed()) {
       botao= 9;
       andar_chamado = 4;
    }
 
    if(menu==1){
        Serial.println(" ");
        Serial.println("------------  DIGITE UMA OPÇÃO   -------------");
        Serial.println("1)  ANDAR 1");
        Serial.println("2)  ANDAR 2");
        Serial.println("3)  ANDAR 3");
        Serial.println("4)  ANDAR 4");
        Serial.println("5)  Parar servo");
        Serial.println("6)  Subir");
        Serial.println("7)  Descer");
        menu=0;
    }
 
    while (Serial.available()) {    // Read the value sent by the Serial Port
        delay(5);
        c  = Serial.read();     // Read the characters
        words += c;              // Convert Characters to character string
    }
    
    opc=words.toInt();  
  
    if (opc!=0){     
        if(opc>=1 && opc<=7){
            servo1.write(90); 
            switch(opc){
                case 1:
                    Serial.println(">>>>> Chamou: ANDAR 1 <<<<<<");
                    botao= 6;
                    andar_chamado = 1;
                    break;

                case 2:
                    Serial.println(">>>>> Chamou: ANDAR 2 <<<<<<");
                    botao= 7;
                    andar_chamado = 2;
                    break;

                case 3:
                    Serial.println(">>>>> Chamou: ANDAR 3 <<<<<<");
                    botao= 8;
                    andar_chamado= 3;
                    break;

                case 4:
                    Serial.println(">>>>> Chamou: ANDAR 4 <<<<<<");
                    botao= 9;
                    andar_chamado = 4;
                    break;

                case 5:
                    Serial.println(">>>>> Parar Motor <<<<<<");
                    servo1.write(90);
                    botao= 10;
                    break;

                case 6:
                    Serial.println(">>>>> Sentido Horario <<<<<<");
                    servo1.write(0);
                    botao= 11;
                    break;

                case 7:
                    Serial.println(">>>>> Sentido Ante Horario <<<<<<");
                    servo1.write(180);
                    botao= 12;
                    break;
            } 
        } 
        
        else{
            Serial.println("   OPÇÃO INVÁLIDA!!!   ");
        }
        
        menu=1; 
        opc=0;
    }  
    
    words = "";   // Initialize the string of characters received 

    sensor_mag_estado1 = digitalRead(sensor_mag_Pin1);

    Serial.println("/----------");
    Serial.println(andar_atual);
    Serial.println(andar_chamado);
    Serial.println("/----------");


    if(andar_atual < andar_chamado){
        sentido= 0;

        Serial.println("//----------");
        Serial.println(andar_atual);
        Serial.println(andar_chamado);
        Serial.println("//----------");
    }

    else if(andar_atual > andar_chamado){
        sentido= 1;

        Serial.println("///----------");
        Serial.println(andar_atual);
        Serial.println(andar_chamado);
        Serial.println("///----------");
    }

    else{
        sentido= 2;
    }

    if(botao < 10){ 
        if(sentido == 0){
            if(sensor_mag_estado1 == ligado && (sensor_mag_Pin1 == botao)){
                servo1.write(90);
                andar_atual= 1;
            }

            else{
                sensor_mag_estado2 = digitalRead(sensor_mag_Pin2);
                if(sensor_mag_estado2 == ligado && (sensor_mag_Pin2 == botao)){
                    servo1.write(90);
                    andar_atual= 2;
                }

                else{                
                    sensor_mag_estado3 = digitalRead(sensor_mag_Pin3);
                    if(sensor_mag_estado3 == ligado && (sensor_mag_Pin3 == botao)){
                        servo1.write(90);
                        andar_atual= 3;
                    }

                    else{                   
                        sensor_mag_estado4 = digitalRead(sensor_mag_Pin4);
                        if(sensor_mag_estado4 == ligado && (sensor_mag_Pin4 == botao)){
                            servo1.write(90);
                            andar_atual= 4;
                        }

                       else{
                            servo1.write(0);
                       }
                    }
                }
            }
        }

        else if(sentido == 1){
            if(sensor_mag_estado1 == ligado && (sensor_mag_Pin1 == botao)){
                servo1.write(90);
                andar_atual= 1;
            }

            else{
                sensor_mag_estado2 = digitalRead(sensor_mag_Pin2);
                if(sensor_mag_estado2 == ligado && (sensor_mag_Pin2 == botao)){
                    servo1.write(90);
                    andar_atual= 2;
                }

                else{
                    sensor_mag_estado3 = digitalRead(sensor_mag_Pin3);
                    if(sensor_mag_estado3 == ligado && (sensor_mag_Pin3 == botao)){
                        servo1.write(90);
                        andar_atual= 3;
                    }

                    else{
                        sensor_mag_estado4 = digitalRead(sensor_mag_Pin4);
                        if(sensor_mag_estado4 == ligado && (sensor_mag_Pin4 == botao)){
                            servo1.write(90);
                            andar_atual= 4;
                        }
                        else{
                            servo1.write(180);                       
                        }
                    }
                }
            }
        }

        else{
            servo1.write(90);
        } 
    }
}   
