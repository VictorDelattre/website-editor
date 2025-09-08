#ifndef EXPANDERPANEL_HPP
#define EXPANDERPANEL_HPP
#pragma once

#include "libraries.hpp"

class ElementPreview;
class WebsiteEditor;
class Expander;

class ExpanderPanel : public QTreeWidget
{
    Q_OBJECT

public:
    explicit ExpanderPanel(WebsiteEditor*, QWidget* = nullptr);
    ExpanderPanel(ExpanderPanel const&) = delete;
    ExpanderPanel(ExpanderPanel &&) = delete;
    ExpanderPanel & operator=(ExpanderPanel const&) = delete;
    ExpanderPanel & operator=(ExpanderPanel &&) = delete;
    ~ExpanderPanel() = default;

private:
    QPixmap iconPixmap(QString const&) const;

    void addElementPreview(Expander*, QString const&, QString const&, QString const&, QPixmap const&);
//    void populateExpander(Expander*, QVector<QVector<QString>>);
    void addExpanders();

    WebsiteEditor *_websiteEditor;

};

#endif
