#ifndef BORDERWIDGET_HPP
#define BORDERWIDGET_HPP
#pragma once

#include "libraries.hpp"

class BorderWidget : public QFrame
{
    Q_OBJECT

public:
    explicit BorderWidget(bool = false, QWidget* = nullptr);
    BorderWidget(BorderWidget const&) = delete;
    BorderWidget(BorderWidget &&) = delete;
    BorderWidget & operator=(BorderWidget const&) = delete;
    BorderWidget & operator=(BorderWidget &&) = delete;
    ~BorderWidget() = default;

    void setVisible(bool);

signals:
    void notVisible();

    void boldPressed();
    void italicPressed();
    void underlinePressed();
    void hyperlinkPressed();
    void upArrowPressed();
    void downArrowPressed();
    void binPressed();

private:

};

#endif
