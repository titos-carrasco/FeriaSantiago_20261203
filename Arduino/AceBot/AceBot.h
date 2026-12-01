#ifndef _RCR_ACEBOT_H
#define _RCR_ACEBOT_H

#include <Arduino.h>

class AceBot {
private:

public:
  AceBot();
  void begin();
  void stop();
  void forward(uint8_t steps);
  void backward(uint8_t steps);
  void leftward(uint8_t steps);
  void rightward(uint8_t steps);
  void leftTilt();
  void rightTilt();
};

#endif  // _RCR_ACEBOT_H
