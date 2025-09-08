#ifndef CUSTOMMENUBAR_HPP
#define CUSTOMMENUBAR_HPP
#pragma once

#include "libraries.hpp"

class CustomMenuBar : public QMenuBar
{
    Q_OBJECT

public:
    explicit CustomMenuBar(QWidget* = nullptr);
    CustomMenuBar(CustomMenuBar const&) = delete;
    CustomMenuBar(CustomMenuBar &&) = delete;
    CustomMenuBar & operator=(CustomMenuBar const&) = delete;
    CustomMenuBar & operator=(CustomMenuBar &&) = delete;
    ~CustomMenuBar() = default;

    virtual void reset();

protected:

};

#endif
