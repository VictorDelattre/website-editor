#ifndef MAINMENUCENTRALWIDGET_HPP
#define MAINMENUCENTRALWIDGET_HPP
#pragma once

#include "libraries.hpp"

class MainWindow;

class MainMenuCentralWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainMenuCentralWidget(MainWindow*);
    MainMenuCentralWidget(MainMenuCentralWidget const&) = delete;
    MainMenuCentralWidget(MainMenuCentralWidget &&) = delete;
    MainMenuCentralWidget & operator=(MainMenuCentralWidget const&) = delete;
    MainMenuCentralWidget & operator=(MainMenuCentralWidget &&) = delete;
    ~MainMenuCentralWidget() = default;

public slots:
    void info();
    void newProject();
    void loadProject();
    void settings();

private:
    QStackedLayout *_stackedLayout;

};

#endif
