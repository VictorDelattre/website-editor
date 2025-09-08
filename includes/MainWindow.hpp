#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include "Global/ElementPreview.hpp"
#pragma once

#include "libraries.hpp"

class CustomMenuBar;
class WebsiteEditor;
class CustomStyle;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(CustomStyle*, QWidget* = nullptr);
    MainWindow(MainWindow const&) = delete;
    MainWindow(MainWindow &&) = delete;
    MainWindow & operator=(MainWindow const&) = delete;
    MainWindow & operator=(MainWindow &&) = delete;
    ~MainWindow() = default;

    QString applicationPath() const;
    void setApplicationPath(QString const&);

    Theme applicationTheme() const;
    void setApplicationTheme(Theme);

    void criticalError(QString const&);

public slots:
    void newProject();
    void loadProject();
    void saveProject();
    void exportProject();
    void settings();

    void setupMainMenu();
    void setupEditMenu(QString const&);

signals:
    void applicationStyleChanged();

private:
    void setupDockWidgets();
    void setupApplicationStyle();
    void clearAll();

    CustomStyle *_customStyle;
    WebsiteEditor *_websiteEditor;
    CustomMenuBar *_menuBar;
    QToolBar *_toolBar;
    ElementPreview * _elementpreview;

    QVector<QDockWidget*> _dockWidgets;
    static QString _applicationPath;
    static Theme _applicationTheme;

};

#endif
