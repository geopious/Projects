#include "buttons.h"
#include "motors.h"
#include "PID.h"
#include "sensor.h"
#include "LED.h"

#define SWITCH0_PIN 5   //button 0 pin
#define SWITCH1_PIN 13  //button 1 pin

#define MAD_PIN 17  // motor A direction pin
#define MBD_PIN 7   // motor B direction pin

#define THRESHOLD 1  //the error threshold at which the motors are tunred

// button structs
struct Button button0;
struct Button button1;

//motor structs
struct Motor motorA;
struct Motor motorB;

bool running;  //controls whether the motors are on

void setup() {
  Serial.begin(9600);

  //initiate motors and buttons
  init_motors();
  init_buttons();
  init_LEDS();

  //register the buttons and motors
  button0 = register_button(SWITCH0_PIN);
  button1 = register_button(SWITCH1_PIN);

  motorA = register_motor(&OCR0A, MAD_PIN);
  motorB = register_motor(&OCR0B, MBD_PIN);

  //turn off the motors
  running = false;
}

void loop() {
  //update the buttons to check for new input
  update_button(&button0);
  update_button(&button1);

  //if button 1 is pressed calibrate the sensors
  if (button1.button_pressed) {
    calibrate_sensor();
  }

  // if button 0 is pressed toggle the motors and reset their values
  if (button0.button_pressed) {
    running = !running;

    // reset the motors
    if (!running) {
      stop_motor(&motorA);
      stop_motor(&motorB);
    } else {
      start_motor(&motorA);
      start_motor(&motorB);
    }

    // reset pid errors
    reset_pid();
  }

  // read the sensors and update the pid errors
  read_sensor();
  update_errors();

  // exit the loop if the motors are off
  if (!running)
    return;

  // calculate the pid and print it to the console for debugging
  float pid = calculate_PID();
  Serial.println(pid);

  Serial.println(motorA.speed);
  Serial.println(motorB.speed);

  // reset the motors to their default speed
  start_motor(&motorA);
  start_motor(&motorB);

  // if the sensor error is greater than the threshold update the motors
  if (abs(sensor_error) > THRESHOLD) {
    motorA.speed += pid;
    motorB.speed -= pid;
  }

  // update the motors to their current speed and direction
  update_motor(&motorA);
  update_motor(&motorB);

  turn_off_left();
  turn_off_right();
  turn_off_forward();

  int dir = motorA.speed - motorB.speed;

  if (dir > 250) {
    turn_on_right();
  } else if(dir < -250){
    turn_on_left();
  } else {
    turn_on_forward();
  }
}
