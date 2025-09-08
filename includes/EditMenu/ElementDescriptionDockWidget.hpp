#ifndef ELEMENTDESCRIPTIONDOCKWIDGET_HPP
#define ELEMENTDESCRIPTIONDOCKWIDGET_HPP
#pragma once

#include "libraries.hpp"

class ElementDescriptionDockWidget : public QDockWidget
{
    Q_OBJECT

public:
    explicit ElementDescriptionDockWidget(QString const&, QWidget* = nullptr);
    ElementDescriptionDockWidget(ElementDescriptionDockWidget const&) = delete;
    ElementDescriptionDockWidget(ElementDescriptionDockWidget &&) = delete;
    ElementDescriptionDockWidget & operator=(ElementDescriptionDockWidget const&) = delete;
    ElementDescriptionDockWidget & operator=(ElementDescriptionDockWidget &&) = delete;
    ~ElementDescriptionDockWidget() = default;

public slots:
    void updateText(QString const&);

private:
    QLabel *_label;

};

#endif

