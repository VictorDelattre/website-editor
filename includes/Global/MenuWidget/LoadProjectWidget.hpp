#ifndef LOADPROJECTWIDGET_HPP
#define LOADPROJECTWIDGET_HPP
#pragma once

#include "libraries.hpp"

#include "Global/MenuWidget/MenuWidget.hpp"

class LoadProjectWidget : public MenuWidget
{
    Q_OBJECT

public:
    explicit LoadProjectWidget(MainWindow*, QWidget* = nullptr);
    LoadProjectWidget(LoadProjectWidget const&) = delete;
    LoadProjectWidget(LoadProjectWidget &&) = delete;
    LoadProjectWidget & operator=(LoadProjectWidget const&) = delete;
    LoadProjectWidget & operator=(LoadProjectWidget &&) = delete;
    ~LoadProjectWidget() = default;

private slots:
    void loadProject(QString const&);

private:
    QString selectedDirectory;

};

#endif
