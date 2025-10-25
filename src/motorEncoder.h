#ifndef MOTOR_ENCODER_H
#define MOTOR_ENCODER_H
#endif

#include <Arduino.h>
#include <P1AM.h>

class motorEncoder {
    private:
        int modInput;
        int modOutput;
        int pinCW;
        int pinCCW;
        int pinEncoder;
        int pulseCount;
        bool prevState;
        int direction;
        int pinLimitSwitch;
    
    public:
        motorEncoder(int mInput, int mOutput, int pCW, int pCCW, int pEncoder, int sw): modInput(mInput), modOutput(mOutput), pinCW(pCW), pinCCW(pCCW), pinEncoder(pEncoder), pulseCount(0), prevState(false), direction(1), pinLimitSwitch(sw) {}

        void begin() {
            //instance = this;
        }

        void moveCW() {
            P1.writeDiscrete(true, modOutput, pinCW);
            P1.writeDiscrete(false, modOutput, pinCCW);
            direction = 1;
        }

        void moveCCW() {
            P1.writeDiscrete(true, modOutput, pinCCW);
            P1.writeDiscrete(false, modOutput, pinCW);
            direction = -1;
        }

        void Stop() {
            P1.writeDiscrete(false, modOutput, pinCW);
            P1.writeDiscrete(false, modOutput, pinCCW);
        }

        void updatePulse() {
            bool currentState = P1.readDiscrete(modInput, pinEncoder);
            if (currentState && !prevState) {
                pulseCount += direction;
            }

            prevState = currentState;
        }

        void zeroPulse() {
            pulseCount = 0;
        }

        int getPulseCount() {
            return pulseCount;
        }

        void Home() {
            while (!P1.readDiscrete(modInput, pinLimitSwitch)) {
                moveCCW();
            }
            Stop();
            zeroPulse();
        }

        bool moveTo(int targetPosiotion) {
            updatePulse();
            if (pulseCount < targetPosiotion - 1) {
                // move CW
                moveCW();
            } else if (pulseCount > targetPosiotion + 1) {
                // move ccw
                 moveCCW();
            } else {
                // stop and return to true
                Stop();
                return true;
            }
            return false;
        }
};