#ifndef ELEMENTCANVAS_HPP
#define ELEMENTCANVAS_HPP
#pragma once

#include "libraries.hpp"

class BorderWidgetWithElementBlock;

class ElementCanvas : public QFrame
{
    Q_OBJECT

public:
    explicit ElementCanvas(QString const&, QWidget *parent = nullptr);
    ElementCanvas(ElementCanvas const&) = delete;
    ElementCanvas(ElementCanvas &&) = delete;
    ElementCanvas & operator=(ElementCanvas const&) = delete;
    ElementCanvas & operator=(ElementCanvas &&) = delete;
    ~ElementCanvas() = default;

    QStringList canvasHtmlCodeWithStyle() const;
    QStringList canvasHtmlCode() const;
    ElementType textToElementType(QString const&) const;

public slots:
    void addElementBlock(QString const&, QString const&, QString const& = "");

    void elementSelected(BorderWidgetWithElementBlock*);
    void changeElementIndex(BorderWidgetWithElementBlock*, bool);
    void removeElement(BorderWidgetWithElementBlock*);

    void changeSelectedElementStyle(QString const&);

signals:
    void changeDescription(QString const&);
    void changeStyle(QString const&);

private:
    uint selectedBorderWidgetWithElementBlockIndex;
    void initMap();

    QVBoxLayout *_layout;

    QString _projectName;

    QMap<QString, ElementType> _textToElementTypeMap;
    QVector<BorderWidgetWithElementBlock*> _borderWidgetWithElementBlockVector;

};

#endif

