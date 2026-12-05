#define MAX_I_TERM 300.0f  // Prevent integral windup
#define MIN_ERROR_FOR_I 0.1f // Minimum error to accumulate integral

extern float sensor_error;

float last_error, error; // the previous and current errors, respectively
float error_P, error_I, error_D; // the Proportional, Integral and Derivative errors

// Configurable PID constants
const float Kp = 1.85f; // error_P constant
const float Ki = 0.00f;// error_I constant
const float Kd = 2.0f;// error_D constant

// reset the errors to zero 
void reset_pid() {
  error_P = 0.0f;
  error_I = 0.0f;
  error_D = 0.0f;
  last_error = 0.0f;
  error = 0.0f;
}

// update the errors
void update_errors() {
  last_error = error; // set the previous error to the current error
  error = sensor_error; // get the latest error from the sensor

  error_P = error; // set P error to the current error
  
  // if the error is greater than the minimum error, update the integral error
  if (abs(error) > MIN_ERROR_FOR_I) {
    error_I = error_I + error;
  }
  
  // clamp the integral error between MAX_I_TERM and -MAX_I_TERM
  if (error_I > MAX_I_TERM) error_I = MAX_I_TERM;
  if (error_I < -MAX_I_TERM) error_I = -MAX_I_TERM;
  
  error_D = error - last_error; // set D error to the difference between the last and current error
}

// calculate the PID error 
float calculate_PID() {
  return Kp * error_P + Ki * error_I + Kd * error_D;
}