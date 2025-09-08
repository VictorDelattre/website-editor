#ifndef SETTINGSWIDGET_HPP
#define SETTINGSWIDGET_HPP
#pragma once

#include "libraries.hpp"

#include "Global/MenuWidget/MenuWidget.hpp"

class SettingsWidget : public MenuWidget
{
    Q_OBJECT

public:
    explicit SettingsWidget(MainWindow*, QWidget* = nullptr);
    SettingsWidget(SettingsWidget const&) = delete;
    SettingsWidget(SettingsWidget &&) = delete;
    SettingsWidget & operator=(SettingsWidget const&) = delete;
    SettingsWidget & operator=(SettingsWidget &&) = delete;
    ~SettingsWidget() = default;

private slots:
    void updateDirectory(QString const&);
    void chooseDirectory();

signals:
    void pathChanged(QString const&);

private:

};

#endif
