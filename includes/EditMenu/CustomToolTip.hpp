#ifndef CUSTOMTOOLTIP_HPP
#define CUSTOMTOOLTIP_HPP
#pragma once

#include "libraries.hpp"

class CustomToolTip : public QLabel
{
    Q_OBJECT

public:
    explicit CustomToolTip(QString const&, QWidget* = nullptr);
    CustomToolTip(CustomToolTip const&) = delete;
    CustomToolTip(CustomToolTip &&) = delete;
    CustomToolTip & operator=(CustomToolTip const&) = delete;
    CustomToolTip & operator=(CustomToolTip &&) = delete;
    ~CustomToolTip() = default;

};

#endif
