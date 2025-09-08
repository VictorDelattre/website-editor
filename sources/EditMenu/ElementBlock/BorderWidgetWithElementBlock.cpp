#include "EditMenu/ElementBlock/BorderWidgetWithElementBlock.hpp"

#include "EditMenu/ElementBlock/BorderWidget.hpp"
#include "EditMenu/ElementBlock/ElementBlock.hpp"
#include "EditMenu/ElementBlock/ElementBlockGroup.hpp"
#include "EditMenu/ElementCanvas.hpp"

BorderWidgetWithElementBlock::BorderWidgetWithElementBlock(QString const& elementName, QString const& elementDescription, QString const& elementText, ElementCanvas *elementCanvas, bool isHorizontal, QWidget *parent)
    : QWidget(parent)
    , _borderWidget(new BorderWidget(isHorizontal, this))
    , _abstractElementBlock(addElementBlock(elementName, elementDescription, elementText, elementCanvas))
    , _elementCanvas(elementCanvas)
{
    QVBoxLayout *blockLayout(new QVBoxLayout());

    _borderWidget->hide();
    connect(_borderWidget, &BorderWidget::upArrowPressed, [this, parent]() {
        ElementBlockGroup *elementBlockGroup(qobject_cast<ElementBlockGroup*>(parent));
        if (elementBlockGroup != nullptr) {
            elementBlockGroup->changeElementIndex(this, true);
            elementBlockGroup->elementSelected(this);
        }
        else {
            _elementCanvas->changeElementIndex(this, true);
            _elementCanvas->elementSelected(this);
        }
    });
    connect(_borderWidget, &BorderWidget::downArrowPressed, [this, parent]() {
        ElementBlockGroup *elementBlockGroup(qobject_cast<ElementBlockGroup*>(parent));
        if (elementBlockGroup != nullptr) {
            elementBlockGroup->changeElementIndex(this, false);
            elementBlockGroup->elementSelected(this);
        }
        else {
            _elementCanvas->changeElementIndex(this, false);
            _elementCanvas->elementSelected(this);
        }
    });
    connect(_borderWidget, &BorderWidget::binPressed, [this, parent]() {
        ElementBlockGroup *elementBlockGroup(qobject_cast<ElementBlockGroup*>(parent));
        if (elementBlockGroup != nullptr) {
            elementBlockGroup->removeElement(this);
        }
        else {
            _elementCanvas->removeElement(this);
        }
    });
    blockLayout->addWidget(_borderWidget);

    connect(_abstractElementBlock, &AbstractElementBlock::pressed, [this, parent]() {
        ElementBlockGroup *elementBlockGroup(qobject_cast<ElementBlockGroup*>(parent));
        if (elementBlockGroup != nullptr) {
            elementBlockGroup->elementSelected(this);
        }
        else {
            _elementCanvas->elementSelected(this);
        }
        emit _elementCanvas->changeDescription(_abstractElementBlock->elementDescription());
        emit _elementCanvas->changeStyle(_abstractElementBlock->elementStyle());
    });
    blockLayout->addWidget(_abstractElementBlock);

    setLayout(blockLayout);
}

BorderWidget* BorderWidgetWithElementBlock::borderWidget() const
{
    return _borderWidget;
}

AbstractElementBlock* BorderWidgetWithElementBlock::abstractElementBlock() const
{
    return _abstractElementBlock;
}

AbstractElementBlock* BorderWidgetWithElementBlock::addElementBlock(QString const& elementName, QString const& elementDescription, QString const& elementText, ElementCanvas *elementCanvas)
{
    if (elementName == "div" || elementName == "Group") {
        // voir comment récup les différents éléments du groupe
        ElementBlockGroup *elementBlockGroup(new ElementBlockGroup(elementDescription, elementCanvas, this));
        connect(_borderWidget, &BorderWidget::notVisible, elementBlockGroup, &ElementBlockGroup::hideElementBlock);
        return elementBlockGroup;
    }

    return new ElementBlock(elementName, elementDescription, elementText, elementCanvas, this);
}
