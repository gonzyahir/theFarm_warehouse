#include <Arduino.h>
#include <P1AM.h>
#include <motorEncoder.h>

// Inputs
int modInput = 1;
int vertMotorPulse = 7;
int vertMotorSW = 4;
int horzMotorPulse = 5;
int horzMotorSW = 1;
int switchArmFront = 9;
int switchArmRear = 10;
int pickupStationSignal = 11;
int lightBarrierIn = 2;
int lightBarrierOut = 3;

// Outputs
int modOutput = 2;
int horzMotorToRack = 3;
int horzMotorToConv = 4;
int vertMotorDown = 5;
int vertMotorUp = 6;
int probeArmForw = 7;
int probeArmBack = 8;
int conveyorForw = 1;
int conveyorBack = 2;
int pickupStationOutputSignal = 13;

// Variables
int trayNumber = 0;
int liftAmount = 20;

//  Positions
// | 0  3  6 |
// | 1  4  7 |
// | 2  5  8 |
//                         960
int horzTrayPositions[] = {960, 960, 960, 660, 660, 660, 370, 370, 370};
int vertTrayPositions[] = {35,  210, 405, 35,  210, 405, 35,  210, 405};

int conveyorPosition[] = {7, 340};

// motorEncoder(int mInput, int mOutput, int pCCW, int pCW, int pEncoder, int sw)
motorEncoder vertMotor(modInput, modOutput, vertMotorDown, vertMotorUp, vertMotorPulse, vertMotorSW);
motorEncoder horzMotor(modInput, modOutput, horzMotorToRack, horzMotorToConv, horzMotorPulse, horzMotorSW);

enum machineStates {
  home,
  getEmptyTray,
  goToConveyor,
  placeTrayOnConveyor,
  storeFullTray
};

// Get signal form robot
// pick up an empty tray and go to conveyor


machineStates currentState = home;

void probeArmBackward () {
  while (!P1.readDiscrete(modInput, switchArmRear)) {
    P1.writeDiscrete(true, modOutput, probeArmBack);
  }
  P1.writeDiscrete(false, modOutput, probeArmBack);
}

void probeArmForward () {
  while (!P1.readDiscrete(modInput, switchArmFront)) {
    P1.writeDiscrete(true, modOutput, probeArmForw);
  }
  P1.writeDiscrete(false, modOutput, probeArmForw);
}

void setup() {
  Serial.begin(9600);
  Serial.println("Serial begin");

  while (!P1.init()) {
    delay(1);
  }

}

void loop() {
  switch (currentState) {
    case home:
      P1.writeDiscrete(false, modOutput, pickupStationOutputSignal);
      probeArmBackward();
      vertMotor.Home();
      horzMotor.Home();
      if (P1.readDiscrete(modInput, pickupStationSignal)) {
        currentState = getEmptyTray;
      }
    break;
    case getEmptyTray:
      while (!horzMotor.moveTo(horzTrayPositions[trayNumber])) {
      }
      while (!vertMotor.moveTo(vertTrayPositions[trayNumber])) {
      }
      probeArmForward();
      while (!vertMotor.moveTo(vertTrayPositions[trayNumber] - liftAmount)) {
      }
      probeArmBackward();
      currentState = goToConveyor;
    break;
    case goToConveyor:
      while (!horzMotor.moveTo(conveyorPosition[0])) {
      }
      Serial.println("moving to lift position");
      while (!vertMotor.moveTo(conveyorPosition[1] - liftAmount)) {
        //delay(1);
      }
      currentState = placeTrayOnConveyor;
      Serial.print(currentState);
    break;
    case placeTrayOnConveyor:
      probeArmForward();
      while (!vertMotor.moveTo(conveyorPosition[1])) {
      }
      while (P1.readDiscrete(modInput, lightBarrierOut)) {
        P1.writeDiscrete(true, modOutput, conveyorForw);
      }
      P1.writeDiscrete(false, modOutput, conveyorForw);
      P1.writeDiscrete(true, modOutput, pickupStationOutputSignal);
      delay(6000);
      while (P1.readDiscrete(modInput, lightBarrierIn)) {
        P1.writeDiscrete(true, modOutput, conveyorBack);
      }
      P1.writeDiscrete(false, modOutput, conveyorBack);
      while (!vertMotor.moveTo(conveyorPosition[1] - liftAmount)) {
      }
      probeArmBackward();
      currentState = storeFullTray;
    break;
    case storeFullTray:
      while (!horzMotor.moveTo(horzTrayPositions[trayNumber])) {
      }
      while (!vertMotor.moveTo(vertTrayPositions[trayNumber] - liftAmount)) {
      }
      probeArmForward();
      while (!vertMotor.moveTo(vertTrayPositions[trayNumber])) {
      }
      probeArmBackward();
      trayNumber++; // do at the very end
      currentState = home;
    break;
  }

}