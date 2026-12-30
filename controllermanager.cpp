#define SDL_MAIN_NOIMPL
#define SDL_MAIN_HANDLE

#include "controllermanager.h"
#include <QDebug>

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_main.h>

ControllerManager::ControllerManager(QObject *parent)
    : QObject{parent}
{
    SDL_SetMainReady();

    sdInitialized_ = SDL_Init(SDL_INIT_GAMEPAD);

    if (!sdInitialized_)
    {
        qWarning() << "SDL3 initialization failed" << SDL_GetError();
        return;
    }

    qDebug() << "SDL3 initialized successfully";

    detectController();

    pollTimer_.setInterval(100);
    pollTimer_.setTimerType(Qt::PreciseTimer);

    connect(&pollTimer_, &QTimer::timeout, this, &ControllerManager::pollController);

    pollTimer_.start();
}

ControllerManager::~ControllerManager()
{
    pollTimer_.stop();

    if (gamepad_ != nullptr)
    {
        SDL_CloseGamepad(gamepad_);
    }

    SDL_Quit();
}

void ControllerManager::detectController()
{
    if (!sdInitialized_ || gamepad_ != nullptr)
    {
        return;
    }

    int count = 0;

    SDL_JoystickID *gamepadIds = SDL_GetGamepads(&count);

    if (gamepadIds == nullptr)
    {
        qWarning() << SDL_GetError();
        return;
    }

    if (count > 0)
    {
        gamepad_ = SDL_OpenGamepad(gamepadIds[0]);

        if (gamepad_ != nullptr)
        {
            qDebug() << "Controller Detected:" << SDL_GetGamepadName(gamepad_);
        }
        else
        {
            qWarning() << SDL_GetError();
        }
    }

    SDL_free(gamepadIds);
}

void ControllerManager::pollController()
{
    SDL_Event event;

    while(SDL_PollEvent(&event))
    {
        // Process and drain SDL event
    }

    if (gamepad_ != nullptr && !SDL_GamepadConnected(gamepad_))
    {
        SDL_CloseGamepad(gamepad_);
        gamepad_ = nullptr;

        state_ = ControllerState{};

        qDebug() << "Controller disconnected";
    }

    if (gamepad_ == nullptr)
    {
        detectController();
    }

    if (gamepad_ != nullptr)
    {
        readJoysticks();
        readTriggers();
        readButtons();

        state_.connected = true;
    }

    emit controllerStateUpdate(state_);
    return;
}

void ControllerManager::readJoysticks()
{
    Sint16 leftX = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTX);
    Sint16 leftY = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTY);

    state_.leftX = normalizeJoystickAxis(leftX);
    state_.leftY = normalizeJoystickAxis(leftY);

    Sint16 rightX = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_RIGHTX);
    Sint16 rightY = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_RIGHTY);

    state_.rightX = normalizeJoystickAxis(rightX);
    state_.rightY = normalizeJoystickAxis(rightY);

    qDebug() << "Left:" << state_.leftX << " " << state_.leftY
             << " Right:" << state_.rightX << state_.rightY;
}

float ControllerManager::normalizeJoystickAxis(Sint16 value) const
{
    if (value >= -KJoystickDeadZone && value <= KJoystickDeadZone)
    {
        return 0.0f;
    }

    if (value < 0)
    {
        return static_cast<float>(value + KJoystickDeadZone) / (32768.0f - KJoystickDeadZone);
    }

    return static_cast<float>(value - KJoystickDeadZone) / (32767.0f - KJoystickDeadZone);
}

float ControllerManager::normalizeAxis(Sint16 value) const
{
    if (value < 0)
    {
        return static_cast<float>(value) / 32768.0f;
    }

    return static_cast<float>(value) / 32767.0f;
}

void ControllerManager::readTriggers()
{
    Sint16 leftTrigger = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);

    Sint16 rightTrigger = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);

    state_.leftTrigger = normalizeAxis(leftTrigger);
    state_.rightTrigger = normalizeAxis(rightTrigger);

    qDebug() << "Triggers:" << state_.leftTrigger << state_.rightTrigger;
}

void ControllerManager::readButtons()
{
    state_.a = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_SOUTH);
    state_.b = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_EAST);
    state_.x = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_WEST);
    state_.y = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_NORTH);

    qDebug() << "A:" << state_.a << "B:" << state_.b << "X:" << state_.x << "Y:" << state_.y;

    state_.lb = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    state_.rb = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);

    state_.ls = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_LEFT_STICK);
    state_.rs = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_RIGHT_STICK);

    state_.start = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_START);
    state_.back = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_BACK);

    state_.dpadUp = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_UP);
    state_.dpadDown = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    state_.dpadLeft = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    state_.dpadRight = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_RIGHT);

    qDebug() << "LB:" << state_.lb << "RB:" << state_.rb
             << "LS:" << state_.ls << "RS:" << state_.rs
             << "Start:" << state_.start << "Back:" << state_.back;

    qDebug() << "D-pad:" << state_.dpadUp << state_.dpadDown << state_.dpadLeft << state_.dpadRight;
}


































