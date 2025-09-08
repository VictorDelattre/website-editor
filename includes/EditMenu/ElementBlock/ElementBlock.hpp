#ifndef ELEMENTBLOCK_HPP
#define ELEMENTBLOCK_HPP
#pragma once

#include "libraries.hpp"

#include "AbstractElementBlock.hpp"

class ElementCanvas;

class ElementBlock : public AbstractElementBlock
{
    Q_OBJECT

public:
    explicit ElementBlock(QString const&, QString const&, QString const&, ElementCanvas*, QWidget* = nullptr);
    explicit ElementBlock(uint, ElementCanvas*, QWidget* = nullptr);
    ElementBlock(ElementBlock const&) = delete;
    ElementBlock(ElementBlock &&) = delete;
    ElementBlock & operator=(ElementBlock const&) = delete;
    ElementBlock & operator=(ElementBlock &&) = delete;
    ~ElementBlock() = default;

    QString elementName() const;
    QStringList generateHTMLCode() const override;

//    bool eventFilter(QObject*, QEvent*) override;

public slots:
    void updateStyle(QString const&) override;

private:
    void createElement(QString const& elementName, QString const& = "");

    QWidget *_widget;

    QString _elementName;
    QString _elementText;

};

#endif
