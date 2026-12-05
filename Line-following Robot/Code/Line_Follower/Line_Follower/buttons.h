#define STATE_LENGTH 3

// set the data direction for button 0
void init_buttons(){
  DDRC |= (1<<PC6);
}

struct Button {
  uint8_t pin; // the pin for the button input

  uint8_t switch_values; // the previous few switch values, amount defined by STATE_LENGTH

  bool prev_button_state; // the previous state of the button
  bool button_state; // the current state of the button

  bool button_pressed; // true if the button is rising edge
  bool button_released; // true if the button is falling edge
};

// create a new button struct with the set button pin and 0 for all over variables
struct Button register_button(uint8_t button_pin){
  struct Button new_button = {
    button_pin, 0, 0, 0, 0, 0
  };
  return new_button;
}

// update the variables and button state
void update_button(struct Button* button){
  button->prev_button_state = button->button_state; //set the previous button state

  button->button_pressed = 0; // reset button_pressed to false
  button->button_released = 0; // reset button_pressed to true

  button->switch_values >>= 1; // move all previous button values back
  button->switch_values |= digitalRead(button->pin) << (STATE_LENGTH - 1); // add new button value to the front 

  button->button_state = button->switch_values == ((1<<STATE_LENGTH)-1); // set button_state true if the last button values are true, amount determined by STATE_LENGTH
  
  button->button_pressed = button->button_state && !button->prev_button_state; // if button_state is true and prev_button_state is false, the button is rising edge
  button->button_released = !button->button_state && button->prev_button_state; // if button_state is false and prev_button_state is true, the button is falling edge
}