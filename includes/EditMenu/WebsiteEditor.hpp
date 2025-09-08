#ifndef WEBSITEEDITOR_HPP
#define WEBSITEEDITOR_HPP
#pragma once

#include "libraries.hpp"

class MainWindow;
class CustomToolTip;
class ElementCanvas;
class WebPage;

class WebsiteEditor : public QWidget
{
    Q_OBJECT

public:
    explicit WebsiteEditor(QString const&, MainWindow*);
    WebsiteEditor(WebsiteEditor const&) = delete;
    WebsiteEditor(WebsiteEditor &&) = delete;
    WebsiteEditor & operator=(WebsiteEditor const&) = delete;
    WebsiteEditor & operator=(WebsiteEditor &&) = delete;
    ~WebsiteEditor() = default;

    ElementCanvas* elementCanvas() const;
    MainWindow* mainWindow() const;

    void seeWebPage();
    void newWebPage();
    void loadWebPage();

    void clearElementCanvas(QLayout *layout);

public slots:
    void toggleView();

    void displayToolTip(QString const&);
    void hideToolTip();

    void saveWebPage(QString const& = "");

private:
    QStackedLayout *_stackedLayout;
    CustomToolTip *_customToolTip;
    ElementCanvas *_elementCanvas;
    WebPage *_webPage;
    MainWindow *_mainWindow;

    QString _projectPath;

};

#endif
