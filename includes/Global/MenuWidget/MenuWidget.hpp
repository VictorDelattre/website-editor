#ifndef MENUWIDGET_HPP
#define MENUWIDGET_HPP
#pragma once

#include "libraries.hpp"

class MainWindow;

class MenuWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MenuWidget(QString const&, MainWindow*, QWidget* = nullptr);
    MenuWidget(MenuWidget const&) = delete;
    MenuWidget(MenuWidget &&) = delete;
    MenuWidget & operator=(MenuWidget const&) = delete;
    MenuWidget & operator=(MenuWidget &&) = delete;
    ~MenuWidget() = default;

    MainWindow* mainWindow() const;
    QFormLayout* formLayout() const;

signals:
    void close();

protected:
    MainWindow *_mainWindow;
    QFormLayout *_formLayout;

};

#endif
