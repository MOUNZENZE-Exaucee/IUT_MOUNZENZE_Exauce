
/* 
 * File:   main.c
 * Author: E306-PC2
 *
 * Created on September 8, 2026, 1:45 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include <libpic30.h>
#include "ChipConfig.h"
#include "IO.h"
#include "timer.h"
#include "PWM.h"
#include "ADC.h"
#include "Robot.h"
#include "main.h"
#include "UART.h"
#include "CB_RX1.h"
#include "CB_TX1.h"
unsigned char stateRobot;
unsigned char nextStateRobot = 0;
unsigned int captir =0b00000;
unsigned int cpts=60;


int main(void) {
    /***********************************************************************************************///Initialisation oscillateur
    InitOscillator();
    /***********************************************************************************************/// Configuration des input et output (IO)
    InitIO();

    InitTimer23();
    InitTimer1();
    InitTimer4();
    InitPWM();
    InitADC1();
    InitUART();

    LED_BLANCHE_1 = 1;
    LED_BLEUE_1 = 1;
    LED_ORANGE_1 = 1;
    LED_ROUGE_1 = 1;
    LED_VERTE_1 = 1;
    /***********************************************************************************************/
    // Boucle Principale
    /***********************************************************************************************/

    while (1) {
        if(INTER_2==1){
            cpts=0;
        }
        /*LED_BLANCHE_1 = !LED_BLANCHE_1;
        LED_BLEUE_1 = !LED_BLEUE_1;
        LED_ORANGE_1 = ! LED_ORANGE_1 ;
        LED_ROUGE_1 = ! LED_ROUGE_1 ; 
        LED_VERTE_1 = ! LED_VERTE_1;*/
        ADC1StartConversionSequence();
        if (ADCIsConversionFinished() == 1) {
            unsigned int * result = ADCGetResult();
            ADCClearConversionFinishedFlag();
            float volts = ((float) result [0])* 3.3 / 4096;
            robotState.distanceTelemetreExGauche = 34 / volts - 5;
            volts = ((float) result [1])* 3.3 / 4096;
            robotState.distanceTelemetreGauche = 34 / volts - 5;
            volts = ((float) result [2])* 3.3 / 4096;
            robotState.distanceTelemetreCentre = 34 / volts - 5;
            volts = ((float) result [3])* 3.3 / 4096;
            robotState.distanceTelemetreDroit = 34 / volts - 5;
            volts = ((float) result [4])* 3.3 / 4096;
            robotState.distanceTelemetreExDroit = 34 / volts - 5;
            /*unsigned int ADCValue0 = result[0], ADCValue1 = result[1], ADCValue2 = result[2];
            float tensionADC0 = (3.3 * ADCValue0) / 4095;
            float tensionADC1 = (3.3 * ADCValue1) / 4095;
            float tensionADC2 = (3.3 * ADCValue2) / 4095;*/
            captir=0b00000;
            if (robotState.distanceTelemetreExGauche >= 35) {
                LED_BLANCHE_1 = 0;
            } else {
                LED_BLANCHE_1 = 1;
                captir=captir+0b10000;
            }
            if (robotState.distanceTelemetreGauche >= 35) {
                LED_BLEUE_1 = 0;
            } else {
                LED_BLEUE_1 = 1;
                captir=captir+0b01000;
            }
            if (robotState.distanceTelemetreCentre >= 25) {
                LED_ORANGE_1 = 0;
            } else {
                LED_ORANGE_1 = 1;
                captir=captir+0b00100;
            }
            if (robotState.distanceTelemetreDroit >= 35) {
                LED_ROUGE_1 = 0;
            } else {
                LED_ROUGE_1 = 1;
                captir=captir+0b00010;
            }
            if (robotState.distanceTelemetreExDroit >= 35) {
                LED_VERTE_1 = 0;
            } else {
                LED_VERTE_1 = 1;
                captir=captir+0b00001;
            }
 
            ADCClearConversionFinishedFlag();

        }

       // SendMessage((unsigned char*) "Bonjour", 7);
      //  __delay32(40000000);
        int i;
        for(i=0; i< CB_RX1_GetDataSize(); i++)
        {
            unsigned char c = CB_RX1_Get();
            SendMessage(&c,1);
        }
        __delay32(1000);
   
    } // fin main

}

void OperatingSystemLoop(void) {
    /*switch (stateRobot) {
        case STATE_ATTENTE:
            timestamp = 0;
            PWMSetSpeedConsigne(0, MOTEUR_DROIT);
            PWMSetSpeedConsigne(0, MOTEUR_GAUCHE);
            stateRobot = STATE_ATTENTE_EN_COURS;
        case STATE_ATTENTE_EN_COURS:
            if (timestamp > 1000)
                stateRobot = STATE_AVANCE;
            break;
        case STATE_AVANCE:
            PWMSetSpeedConsigne(-30, MOTEUR_DROIT);
            PWMSetSpeedConsigne(30, MOTEUR_GAUCHE);
            stateRobot = STATE_AVANCE_EN_COURS;
            break;
        case STATE_AVANCE_EN_COURS:
            SetNextRobotStateInAutomaticMode();
            break;
        case STATE_TOURNE_GAUCHE:
            PWMSetSpeedConsigne(-20, MOTEUR_DROIT);
            PWMSetSpeedConsigne(0, MOTEUR_GAUCHE);
            stateRobot = STATE_TOURNE_GAUCHE_EN_COURS;
            break;
        case STATE_TOURNE_GAUCHE_EN_COURS:
            SetNextRobotStateInAutomaticMode();
            break;
        case STATE_TOURNE_DROITE:
            PWMSetSpeedConsigne(0, MOTEUR_DROIT);
            PWMSetSpeedConsigne(20, MOTEUR_GAUCHE);
            stateRobot = STATE_TOURNE_DROITE_EN_COURS;
            break;
        case STATE_TOURNE_DROITE_EN_COURS:
            SetNextRobotStateInAutomaticMode();
            break;
        case STATE_TOURNE_SUR_PLACE_GAUCHE:
            PWMSetSpeedConsigne(15, MOTEUR_DROIT);
            PWMSetSpeedConsigne(15, MOTEUR_GAUCHE);
            stateRobot = STATE_TOURNE_SUR_PLACE_GAUCHE_EN_COURS;
            break;
        case STATE_TOURNE_SUR_PLACE_GAUCHE_EN_COURS:
            SetNextRobotStateInAutomaticMode();
            break;
        case STATE_TOURNE_SUR_PLACE_DROITE:
            PWMSetSpeedConsigne(-15, MOTEUR_DROIT);
            PWMSetSpeedConsigne(-15, MOTEUR_GAUCHE);
            stateRobot = STATE_TOURNE_SUR_PLACE_DROITE_EN_COURS;
            break;
        case STATE_TOURNE_SUR_PLACE_DROITE_EN_COURS:
            SetNextRobotStateInAutomaticMode();
            break;
        default:
            stateRobot = STATE_ATTENTE;
            break;
    }*/
    if(cpts<60){
    switch(captir)
    {
        case 0b00000:
            PWMSetSpeedConsigne(-25, MOTEUR_DROIT);
            PWMSetSpeedConsigne(25, MOTEUR_GAUCHE);
            break;
        
        
        
        case 0b10111:
        case 0b11111:
            PWMSetSpeedConsigne(-10, MOTEUR_DROIT);
            PWMSetSpeedConsigne(-10, MOTEUR_GAUCHE);
            break;
        case 0b00100:
        case 0b01110:
        case 0b01010:
        case 0b10101:
            PWMSetSpeedConsigne(0, MOTEUR_DROIT);
            PWMSetSpeedConsigne(10, MOTEUR_GAUCHE);
            break;
        case 0b10001:
        case 0b11001:
        case 0b10011:
        case 0b11011:
            if(robotState.distanceTelemetreCentre>=35){
            if((robotState.distanceTelemetreExGauche<robotState.distanceTelemetreExDroit)&&(robotState.distanceTelemetreExGauche!=robotState.distanceTelemetreExDroit)){
                PWMSetSpeedConsigne(-20, MOTEUR_DROIT);
                PWMSetSpeedConsigne(25, MOTEUR_GAUCHE);
            break;
            }else{if((robotState.distanceTelemetreExGauche>robotState.distanceTelemetreExDroit)&&(robotState.distanceTelemetreExGauche!=robotState.distanceTelemetreExDroit)){
                PWMSetSpeedConsigne(-25, MOTEUR_DROIT);
                PWMSetSpeedConsigne(20, MOTEUR_GAUCHE);
            break;
            }else{
                PWMSetSpeedConsigne(-25, MOTEUR_DROIT);
                PWMSetSpeedConsigne(25, MOTEUR_GAUCHE);
            }
            }
            }else{
            PWMSetSpeedConsigne(-15, MOTEUR_DROIT);
            PWMSetSpeedConsigne(-15, MOTEUR_GAUCHE);
            }
            break;
        case 0b11000:
            PWMSetSpeedConsigne(0, MOTEUR_DROIT);
            PWMSetSpeedConsigne(10, MOTEUR_GAUCHE);
            break;
        case 0b00011:
            PWMSetSpeedConsigne(-10, MOTEUR_DROIT);
            PWMSetSpeedConsigne(0, MOTEUR_GAUCHE);
            break;
        case 0b10000:
            PWMSetSpeedConsigne(-5, MOTEUR_DROIT);
            PWMSetSpeedConsigne(25, MOTEUR_GAUCHE);
            break;
        case 0b00001:
            PWMSetSpeedConsigne(-25, MOTEUR_DROIT);
            PWMSetSpeedConsigne(5, MOTEUR_GAUCHE);
            break;
        case 0b11100:
        case 0b10010:
        case 0b10100:
        case 0b11110:
        case 0b01100:
        case 0b11010:
        case 0b11101:
           PWMSetSpeedConsigne(10, MOTEUR_DROIT);
           PWMSetSpeedConsigne(10, MOTEUR_GAUCHE);
           break;
        case 0b00111:
        case 0b00101:
        case 0b00110:
            PWMSetSpeedConsigne(-10, MOTEUR_DROIT);
            PWMSetSpeedConsigne(-10, MOTEUR_GAUCHE);
           break;
        case 0b01111:
        case 0b01001:
        case 0b01101:
        case 0b01011:
        case 0b10110:
           PWMSetSpeedConsigne(-15, MOTEUR_DROIT);
           PWMSetSpeedConsigne(-15, MOTEUR_GAUCHE);
           break;
        case 0b01000:
            PWMSetSpeedConsigne(0, MOTEUR_DROIT);
            PWMSetSpeedConsigne(10, MOTEUR_GAUCHE);
            break;
        case 0b00010:
            PWMSetSpeedConsigne(-10, MOTEUR_DROIT);
            PWMSetSpeedConsigne(0, MOTEUR_GAUCHE);
            break;
        
        
    }
    }else{
        PWMSetSpeedConsigne(0, MOTEUR_DROIT);
        PWMSetSpeedConsigne(0, MOTEUR_GAUCHE);
    }
}

void SetNextRobotStateInAutomaticMode() {
    unsigned char positionObstacle = PAS_D_OBSTACLE;
    // Dtermination de la position des obstacles en fonction des    tlmtres
    if (robotState.distanceTelemetreDroit < 30 &&
            robotState.distanceTelemetreCentre > 20 &&
            robotState.distanceTelemetreGauche > 30) //Obstacle  droite
        positionObstacle = OBSTACLE_A_DROITE;
    else if (robotState.distanceTelemetreDroit > 30 &&
            robotState.distanceTelemetreCentre > 20 &&
            robotState.distanceTelemetreGauche < 30) //Obstacle  gauche
        positionObstacle = OBSTACLE_A_GAUCHE;
    else if (robotState.distanceTelemetreCentre < 20) //Obstacle en face
        positionObstacle = OBSTACLE_EN_FACE;
    else if (robotState.distanceTelemetreDroit > 30 &&
            robotState.distanceTelemetreCentre > 20 &&
            robotState.distanceTelemetreGauche > 30) //pas d?obstacle
        positionObstacle = PAS_D_OBSTACLE;
    // Dtermination de l ?tat  venir du robot
    if (positionObstacle == PAS_D_OBSTACLE)
        nextStateRobot = STATE_AVANCE;
    else if (positionObstacle == OBSTACLE_A_DROITE)
        nextStateRobot = STATE_TOURNE_GAUCHE;
    else if (positionObstacle == OBSTACLE_A_GAUCHE)
        nextStateRobot = STATE_TOURNE_DROITE;
    else if (positionObstacle == OBSTACLE_EN_FACE)
        nextStateRobot = STATE_TOURNE_SUR_PLACE_GAUCHE;
    //Si l?on n?est pas dans la transition de l ?tape en cours
    if (nextStateRobot != stateRobot - 1)
        stateRobot = nextStateRobot;
}
void incrcpts(void){
    cpts=cpts+1;
}

int readcpts(void){
    return cpts;
}

