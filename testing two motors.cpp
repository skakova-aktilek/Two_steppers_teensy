#include <Wire.h>
#include <Tic.h>

TicI2C motor1(14);
TicI2C motor2(15);

constexpr int32_t SPEED = 1000000;

void serviceMotors(uint32_t durationMs)
{
    uint32_t startTime = millis();

    while (millis() - startTime < durationMs)
    {
        motor1.resetCommandTimeout();
        motor2.resetCommandTimeout();
        delay(20);
    }
}

void stopBoth()
{
    motor1.setTargetVelocity(0);
    motor2.setTargetVelocity(0);
}

void setup()
{
    Serial.begin(115200);

    Wire.begin();
    Wire.setClock(100000);

    delay(200);

    motor1.energize();
    motor2.energize();

    motor1.exitSafeStart();
    motor2.exitSafeStart();

    stopBoth();

    Serial.println("Both Tic controllers initialized.");
}

void loop()
{
    Serial.println("Motor 1 forward, motor 2 reverse");

    motor1.setTargetVelocity(SPEED);
    motor2.setTargetVelocity(-SPEED);

    serviceMotors(3000);

    Serial.println("Stop both");

    stopBoth();
    serviceMotors(1000);

    Serial.println("Motor 1 reverse, motor 2 forward");

    motor1.setTargetVelocity(-SPEED);
    motor2.setTargetVelocity(SPEED);

    serviceMotors(3000);

    Serial.println("Stop both");

    stopBoth();
    serviceMotors(1000);
}