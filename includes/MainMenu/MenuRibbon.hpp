#ifndef MENURIBBON_HPP
#define MENURIBBON_HPP
#pragma once

#include "libraries.hpp"

class MainMenuCentralWidget;
class MainWindow;

class MenuRibbon : public QFrame
{
    Q_OBJECT

public:
    explicit MenuRibbon(MainMenuCentralWidget*, MainWindow*, QWidget* = nullptr);
    MenuRibbon(MenuRibbon const&) = delete;
    MenuRibbon(MenuRibbon &&) = delete;
    MenuRibbon & operator=(MenuRibbon const&) = delete;
    MenuRibbon & operator=(MenuRibbon &&) = delete;
    ~MenuRibbon() = default;

private:
    MainMenuCentralWidget *_mainMenuCentralWidget;
    MainWindow *_mainWindow;

};

#endif
