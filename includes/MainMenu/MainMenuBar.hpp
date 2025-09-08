#ifndef MAINMENUBAR_HPP
#define MAINMENUBAR_HPP
#pragma once

#include "libraries.hpp"

#include "Global/CustomMenuBar.hpp"

class MainWindow;

class MainMenuBar : public CustomMenuBar
{
    Q_OBJECT

public:
    explicit MainMenuBar(MainWindow*);
    MainMenuBar(MainMenuBar const&) = delete;
    MainMenuBar(MainMenuBar &&) = delete;
    MainMenuBar & operator=(MainMenuBar const&) = delete;
    MainMenuBar & operator=(MainMenuBar &&) = delete;
    ~MainMenuBar() = default;

private:
    MainWindow *_mainWindow;

};

#endif
