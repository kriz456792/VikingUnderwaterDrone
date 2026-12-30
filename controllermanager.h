#ifndef CONTROLLERMANAGER_H
#define CONTROLLERMANAGER_H

#include <QObject>
#include <SDL3/SDL_gamepad.h>
#include <QTimer>
#include "controllerstate.h"

class ControllerManager : public QObject
{
    Q_OBJECT
public:
    explicit ControllerManager(QObject *parent = nullptr);
    ~ControllerManager() override;

private:
    bool sdInitialized_ = false;
    SDL_Gamepad *gamepad_ = nullptr;
    static constexpr int KJoystickDeadZone = 1000;
    ControllerState state_{};

    QTimer pollTimer_;

    void detectController();
    void pollController();
    void readJoysticks();
    float normalizeJoystickAxis(Sint16 value) const;
    float normalizeAxis(Sint16 value) const;
    void readTriggers();
    void readButtons();

signals:
    void controllerStateUpdate(const ControllerState &state);
};

#endif // CONTROLLERMANAGER_H
