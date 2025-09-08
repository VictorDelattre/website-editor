#ifndef ELEMENTSTYLEDOCKWIDGET_HPP
#define ELEMENTSTYLEDOCKWIDGET_HPP
#pragma once

#include "libraries.hpp"

class ElementStyleDockWidget : public QDockWidget
{
    Q_OBJECT

public:
    explicit ElementStyleDockWidget(QWidget* = nullptr);
    ElementStyleDockWidget(ElementStyleDockWidget const&) = delete;
    ElementStyleDockWidget(ElementStyleDockWidget &&) = delete;
    ElementStyleDockWidget & operator=(ElementStyleDockWidget const&) = delete;
    ElementStyleDockWidget & operator=(ElementStyleDockWidget &&) = delete;
    ~ElementStyleDockWidget() = default;

private slots:
    void showAdvancedOptions();

signals:
    void changeStyle(QString const&);

private:
    void setupAdvancedForm();
    void setupMainForm();

    QFrame *_frame;
    QWidget *_advancedOptionsWidget;
    QString _style;

};

#endif
