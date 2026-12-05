#define MOTOR_SPEED 100 // base motor speed
#define MAX_SPEED 255  // max motor speed
#define MAX_TURN 10000 // the maximum the robot can turn (DEPECRATED)

// init motors
void init_motors(){
  TCCR0A = (1<<COM0A1) | (1<<COM0B1) | (1<<WGM01) | (1<<WGM00);
  TCCR0B = (1<<CS02);

  DDRB |= (1<<PB7);
  DDRD |= (1<<PD0);
}

struct Motor {
  uint8_t* speed_pin; // a pointer to the variable that controls the speed of the motor (OCR0A/OCR0B)
  uint8_t dir_pin; // the pin that controls the direction of the motor

  short speed; // the speed of the motor, positive for forward, negative for backwards
};

// create a motor struct with the speed_pin, dir_pin and default motor speed
struct Motor register_motor(uint8_t* speed_pin, uint8_t dir_pin){
  struct Motor new_motor = {
    speed_pin, dir_pin, MOTOR_SPEED
  };
  digitalWrite(dir_pin, LOW);
  return new_motor;
}

// udpate the motor
void update_motor(struct Motor* motor){
  if (motor->speed < 0){
    digitalWrite(motor->dir_pin, HIGH); // set the direction backwards (HIGH) if the speed is negative
    
    // clamp the speed to the max speed 
    if (motor->speed < -MAX_SPEED)
      motor->speed = -MAX_SPEED;
    
    // set the motors speed
    *motor->speed_pin = -motor->speed; 
  } else {
    digitalWrite(motor->dir_pin, LOW); // set the direction forwards (HIGH) if the speed is positive or 0
    
    // clamp the speed to the max speed 
    if (motor->speed > MAX_SPEED)
      motor->speed = MAX_SPEED;
    
    // set the motors speed
    *motor->speed_pin = motor->speed;
  }
}

// void turn_motor(struct Motor* motor, float delta){
//   float new_speed = motor->speed + delta;
  
//   if (new_speed > (MOTOR_SPEED + MAX_TURN))
//     new_speed = MOTOR_SPEED + MAX_TURN;
  
//   if (new_speed < MOTOR_SPEED - MAX_TURN)
//     new_speed = MOTOR_SPEED - MAX_TURN;

//   motor->speed = new_speed;
// }

// set the motors speed to 0
void stop_motor(struct Motor* motor){
  motor->speed = 0; 
  update_motor(motor);
}

// set the motors speed to the base speed
void start_motor(struct Motor* motor){
  motor->speed = MOTOR_SPEED;  
  update_motor(motor);
}