#ifndef NEWPROJECTWIDGET_HPP
#define NEWPROJECTWIDGET_HPP
#pragma once

#include "libraries.hpp"

#include "Global/MenuWidget/MenuWidget.hpp"

class NewProjectWidget : public MenuWidget
{
    Q_OBJECT

public:
    explicit NewProjectWidget(MainWindow*, QWidget* = nullptr);
    NewProjectWidget(NewProjectWidget const&) = delete;
    NewProjectWidget(NewProjectWidget &&) = delete;
    NewProjectWidget & operator=(NewProjectWidget const&) = delete;
    NewProjectWidget & operator=(NewProjectWidget &&) = delete;
    ~NewProjectWidget() = default;

public slots:
    void loadTemplate(QString const&);

private slots:
    void createNewProject(QString const&, QString const&);

private:
    QString findTemplatePath(QString const&);

    QWebEngineView *_templateOverview;

};

#endif
