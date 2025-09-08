#ifndef WEBPAGE_HPP
#define WEBPAGE_HPP
#pragma once

#include "libraries.hpp"

class WebPage : public QWebEngineView
{
    Q_OBJECT
public:
    explicit WebPage(QWidget *parent = nullptr);
    WebPage(WebPage const&) = delete;
    WebPage(WebPage &&) = delete;
    WebPage & operator=(WebPage const&) = delete;
    WebPage & operator=(WebPage &&) = delete;
    ~WebPage() = default;

private:

};

#endif

