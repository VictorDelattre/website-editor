#ifndef BORDERWIDGETWITHELEMENTBLOCK_HPP
#define BORDERWIDGETWITHELEMENTBLOCK_HPP
#pragma once

#include "libraries.hpp"

class BorderWidget;
class AbstractElementBlock;
class ElementCanvas;

class BorderWidgetWithElementBlock : public QWidget
{
    Q_OBJECT

public:
    explicit BorderWidgetWithElementBlock(QString const&, QString const&, QString const&, ElementCanvas*, bool = false, QWidget* = nullptr);
    BorderWidgetWithElementBlock(BorderWidgetWithElementBlock const&) = delete;
    BorderWidgetWithElementBlock(BorderWidgetWithElementBlock &&) = delete;
    BorderWidgetWithElementBlock & operator=(BorderWidgetWithElementBlock const&) = delete;
    BorderWidgetWithElementBlock & operator=(BorderWidgetWithElementBlock &&) = delete;
    ~BorderWidgetWithElementBlock() = default;

    BorderWidget* borderWidget() const;
    AbstractElementBlock* abstractElementBlock() const;

private:
    AbstractElementBlock* addElementBlock(QString const&, QString const&, QString const&, ElementCanvas*);

    BorderWidget *_borderWidget;
    AbstractElementBlock *_abstractElementBlock;
    ElementCanvas *_elementCanvas;

};

#endif
