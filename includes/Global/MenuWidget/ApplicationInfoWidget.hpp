#ifndef APPLICATIONINFOWIDGET_HPP
#define APPLICATIONINFOWIDGET_HPP
#pragma once

#include "libraries.hpp"

class ApplicationInfoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ApplicationInfoWidget(QWidget* = nullptr);
    ApplicationInfoWidget(ApplicationInfoWidget const&) = delete;
    ApplicationInfoWidget(ApplicationInfoWidget &&) = delete;
    ApplicationInfoWidget & operator=(ApplicationInfoWidget const&) = delete;
    ApplicationInfoWidget & operator=(ApplicationInfoWidget &&) = delete;
    ~ApplicationInfoWidget() = default;

private:

};

#endif
