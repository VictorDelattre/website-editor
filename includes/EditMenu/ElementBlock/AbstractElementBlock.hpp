#ifndef ABSTRACTELEMENTBLOCK_HPP
#define ABSTRACTELEMENTBLOCK_HPP
#pragma once

#include "libraries.hpp"

class ElementCanvas;

class AbstractElementBlock : public QFrame
{
    Q_OBJECT

public:
    explicit AbstractElementBlock(QString const&, ElementCanvas*, QWidget* = nullptr);
    AbstractElementBlock(AbstractElementBlock const&) = delete;
    AbstractElementBlock(AbstractElementBlock &&) = delete;
    AbstractElementBlock & operator=(AbstractElementBlock const&) = delete;
    AbstractElementBlock & operator=(AbstractElementBlock &&) = delete;
    ~AbstractElementBlock() = default;

    QString elementDescription() const;
    QString elementStyle() const;
    virtual QStringList generateHTMLCode() const = 0;

    void deleteElementID();

    bool eventFilter(QObject*, QEvent*) override;
    void mousePressEvent(QMouseEvent *) override;

public slots:
    virtual void updateStyle(QString const&) = 0;

signals:
    void pressed();

protected:
    ElementCanvas *_elementCanvas;
    QHBoxLayout *_layout;

    QString _elementDescription;
    QString _elementStyle;
    QString _elementID;

};

#endif
