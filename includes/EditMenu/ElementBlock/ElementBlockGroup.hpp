#ifndef ELEMENTBLOCKGROUP_HPP
#define ELEMENTBLOCKGROUP_HPP
#pragma once

#include "libraries.hpp"

#include "AbstractElementBlock.hpp"

class BorderWidgetWithElementBlock;

class ElementBlockGroup : public AbstractElementBlock
{
    Q_OBJECT

public:
    explicit ElementBlockGroup(QString const&, ElementCanvas*, QWidget* = nullptr);
    ElementBlockGroup(ElementBlockGroup const&) = delete;
    ElementBlockGroup(ElementBlockGroup &&) = delete;
    ElementBlockGroup & operator=(ElementBlockGroup const&) = delete;
    ElementBlockGroup & operator=(ElementBlockGroup &&) = delete;
    ~ElementBlockGroup() = default;

    QStringList generateHTMLCode() const override;

public slots:
    void addElementBlock(QString const&, QString const&, QString const& = "");
    void hideElementBlock();

    void elementSelected(BorderWidgetWithElementBlock*);
    void changeElementIndex(BorderWidgetWithElementBlock*, bool);
    void removeElement(BorderWidgetWithElementBlock*);

    void changeSelectedElementStyle(QString const&);
    void updateStyle(QString const&) override;

private:
    uint selectedBorderWidgetWithElementBlockIndex;

    QVector<BorderWidgetWithElementBlock*> _borderWidgetWithElementBlockVector;

};

#endif
