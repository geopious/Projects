#define BASE_WEIGHT 10 // the base multiplier for all sensors  

// the sensor pins to get the input
uint8_t sensor_pins[] = {
  A6,A11,A7,A8,18,19,20,21
};

// sensor calibrations to ensure that the error is zero when not on a line
float sensor_calibrations[] = {
  1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f
}; 

// individual multipliers for the sensors, higher multiplier for outside sensors
float sensor_weights[] = {
 3.0f,2.5f,2.0f,1.0f,1.0f,2.0f,2.5f,3.0f
};
 
float sensor_calibration = 0.0f; // sensor factor added to the error to offset it to 0 (DEPRECATED)
float sensor_error = 0.0f; // the measured sensor error

// calibrate sensors by finding the average and ensuring that all sensors equal that average
void calibrate_sensor(){
  float sensor_average = 0.0f; // the sensor average
  uint16_t sensor_values[8]; // the sensor readings measured during calibration

  uint8_t pin; // the current pin that is being read
  uint16_t sensor_value; // the sensor reading
 
  // loop through the sensors and add the sensor reading to the average
  for(uint8_t i = 0; i < 8; i++){
    pin = sensor_pins[i];
    sensor_value = analogRead(pin);
    sensor_values[i] = sensor_value;
    sensor_average += sensor_value;
  }

  // average the sensor readings
  sensor_average /= 8.0f;

  // loop through all the sensor values and caluclate its factor 
  for(uint8_t i = 0; i < 8; i++){
    float sensor_value = sensor_values[i];
    float factor = sensor_average / sensor_value;
    sensor_calibrations[i] = factor;
  }

  // float sensor_total = 0.0f;

  // float calibrated_value;

  // for(uint8_t i = 0; i < 4; i++){
  //   pin = sensor_pins[i];
  //   sensor_value = analogRead(pin);
  //   calibrated_value = (float)sensor_value * sensor_weights[i] * BASE_WEIGHT * sensor_calibrations[i];
  //   sensor_total += calibrated_value;
  // }

  // for(uint8_t i = 4; i < 8; i++){
  //   pin = sensor_pins[i];
  //   sensor_value = analogRead(pin);
  //   calibrated_value = (float)sensor_value * sensor_weights[i] * BASE_WEIGHT * sensor_calibrations[i];
  //   sensor_total -= calibrated_value;
  // }

  // sensor_calibration = -sensor_total;
}

// set the sensor error 
void read_sensor(){
  float sensor_total = sensor_calibration; // set the sensor_total to the sensor calibration offset

  uint8_t pin; // the current pin being read
  uint16_t sensor_value; // the current sensor reading
  float calibrated_value; // the calibrated value

  // loop through the first 4 sensors, these will be added to sensor total after calibration
  for(uint8_t i = 0; i < 4; i++){
    pin = sensor_pins[i];
    sensor_value = analogRead(pin);
    calibrated_value = (float)sensor_value * sensor_weights[i] * BASE_WEIGHT * sensor_calibrations[i];
    sensor_total += calibrated_value;

    Serial.print(calibrated_value); Serial.print(" ");
  }

  // loop through the last 4 sensors, these will be subtracted from the sensor total after calibration
  for(uint8_t i = 4; i < 8; i++){
    pin = sensor_pins[i];
    sensor_value = analogRead(pin);
    calibrated_value = (float)sensor_value * sensor_weights[i] * BASE_WEIGHT * sensor_calibrations[i];
    sensor_total -= calibrated_value;

    Serial.print(calibrated_value); Serial.print(" ");
  }

  // set sensor_error to sensor_total 
  sensor_error = sensor_total;

  Serial.println(sensor_error);
}