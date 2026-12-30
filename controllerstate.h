#ifndef CONTROLLERSTATE_H
#define CONTROLLERSTATE_H

struct ControllerState
{
    bool connected = false;

    //Joystick inputs
    float leftX {0.0};
    float leftY {0.0};
    float rightX {0.0};
    float rightY {0.0};

    //Trigger inputs
    float leftTrigger {0.0};
    float rightTrigger {0.0};

    //Button inputs
    bool a {false};
    bool b {false};
    bool x {false};
    bool y {false};

    bool lb {false};
    bool rb {false};
    bool ls {false};
    bool rs {false};

    bool start = false;
    bool back = false;

    //D-pad
    bool dpadUp {false};
    bool dpadDown {false};
    bool dpadLeft {false};
    bool dpadRight {false};
};
#endif // CONTROLLERSTATE_H
