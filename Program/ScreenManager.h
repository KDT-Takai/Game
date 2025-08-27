#pragma once
#include <iostream>
#include "ScreenBase.h"

class ScreenManager
{
protected:
    ScreenManager();
    virtual ~ScreenManager() = default;
public:
    ScreenManager(const ScreenManager&) = delete;
    ScreenManager& operator=(const ScreenManager&) = delete;
    static ScreenManager& Instance() {
        static ScreenManager instance;
        return instance;
    }

protected:

    std::unique_ptr<ScreenBase> screen;
    std::unique_ptr<ScreenBase> next;
    bool changeFlag = false;

public:

    void Update();
    void Draw();

    template <typename T>
    void ChangeScreen()
    {
        // screen = std::make_unique<T>();
        next = std::make_unique<T>();
        changeFlag = true;
    }

};