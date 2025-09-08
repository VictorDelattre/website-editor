#ifndef TEMPLATEPANEL_HPP
#define TEMPLATEPANEL_HPP
#pragma once

#include "libraries.hpp"

class NewProjectWidget;
class ElementPreview;

class TemplatePanel : public QWidget
{
    Q_OBJECT

public:
    explicit TemplatePanel(QString const&, uint, NewProjectWidget*);
    TemplatePanel(TemplatePanel const&) = delete;
    TemplatePanel(TemplatePanel &&) = delete;
    TemplatePanel & operator=(TemplatePanel const&) = delete;
    TemplatePanel & operator=(TemplatePanel &&) = delete;
    ~TemplatePanel() = default;

    QString templateName() const;

private slots:
    void selectTemplate(QString const&);

private:
    void addElementPreview(QString const&, QString const&, QString const&);
    void addTemplates();

    NewProjectWidget *_newProjectWidget;
    QGridLayout *_mainLayout;
    QString _customTemplatesPath;
    QString _selected;
    uint _maxCol;

};

#endif
